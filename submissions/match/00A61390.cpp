// flags: icl

// An alpha block of up to 16 values in [0, 1]; 00A629A0 fills count, value and the two flags, 00A61390 the rest.
struct AlphaBlock {
    int count;
    float value[16];        // 0x04
    int exactZero;          // 0x44: nonzero: 0.0 must be kept exactly: as the fixed index 6 of the 6-level mode or as an end point
    int exactOne;           // 0x48: nonzero: meant to do the same for 1.0 (fixed index 7); see the end point test below
    int levels;             // 0x4c: 8 or 6
    int ends[2];            // 0x50
    int index[16];          // 0x58
};

extern "C" double lib_A61830(int levels, int count, double *values, int *ends, int *index);

#pragma code_seg(".text$00A61390")
// Tries all five encodings of the block that apply and writes the one with the smallest error to levels, ends and index.
extern "C" void EncodeAlphaBlock(AlphaBlock *block)
{
    // the five ways to encode the block: 8 levels; 6 levels with all values, without the zeros, without the ones, without both
    static double values[5][16];
    static double error[5];
    int levels[5] = { 8, 6, 6, 6, 6 };
    int skipsZero[5] = { 0, 0, 1, 0, 1 };
    int skipsOne[5] = { 0, 0, 0, 1, 1 };
    int num[5];
    int valid[5];
    int ends[5][2];
    int index[5][16];
    int i, m, next, best;

    for (m = 0; m < 5; m++)
        num[m] = 0;
    for (i = 0; i < block->count; i++) {
        values[0][num[0]] = block->value[i];
        num[0]++;
        values[1][num[1]] = block->value[i];
        num[1]++;
        if (block->value[i] != 0.0) {
            values[2][num[2]] = block->value[i];
            num[2]++;
        }
        if (block->value[i] != 1.0) {
            values[3][num[3]] = block->value[i];
            num[3]++;
        }
        if (block->value[i] != 0.0 && block->value[i] != 1.0) {
            values[4][num[4]] = block->value[i];
            num[4]++;
        }
    }

    bool hasZeros;
    if (block->exactZero && num[2] != num[0])
        hasZeros = true;
    else
        hasZeros = false;
    bool hasOnes;
    if (block->exactOne && num[3] != num[0])
        hasOnes = true;
    else
        hasOnes = false;
    valid[0] = 1;
    valid[1] = 1;
    valid[2] = num[2] != num[1];
    valid[3] = num[3] != num[1];
    valid[4] = num[4] != num[1];

    for (m = 0; m < 5; m++) {
        if (valid[m]) {
            error[m] = lib_A61830(levels[m], num[m], values[m], ends[m], index[m]);
            // With the flag set, an encoding that does not skip the zeros needs an end point 0. For the ones the original compares
            // with 1, although the end points are 0..255 and 1.0 is 255.
            valid[m] = 1;
            if (hasZeros && !skipsZero[m])
                valid[m] &= ends[m][0] == 0 || ends[m][1] == 0;
            if (hasOnes && !skipsOne[m])
                valid[m] &= ends[m][0] == 1 || ends[m][1] == 1;
        }
    }

    for (best = 0; best < 5; best++)
        if (valid[best])
            break;
    for (m = best + 1; m < 5; m++)
        if (valid[m] && error[m] < error[best])
            best = m;

    block->levels = levels[best];
    block->ends[0] = ends[best][0];
    block->ends[1] = ends[best][1];
    next = 0;
    for (i = 0; i < block->count; i++) {
        if (block->value[i] == 0.0 && skipsZero[best])
            block->index[i] = 6;
        else if (block->value[i] == 1.0 && skipsOne[best])
            block->index[i] = 7;
        else
            block->index[i] = index[best][next++];
    }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
