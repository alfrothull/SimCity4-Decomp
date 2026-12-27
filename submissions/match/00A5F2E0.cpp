// flags: icl

// 00A5D570: rounds two end points to 5:6:5, returns the squared error of the best rounding
extern "C" double QuantizeEndPoints_A5D570(int levels, int count, double (*points)[3], double *weights, double *scale,
                                           double (*ends)[3], int (*rgbEnds)[3], int *indexes);

#pragma code_seg(".text$00A5F2E0")
// Turns a pair of end points into a colour block. *levels is the number of levels the end points were fitted for (2, 3 or 4)
// and receives the number the block uses (3 or 4). The end points are first rounded as they are; then the pairs that put the
// same levels on other positions of a 3 or 4 level ramp are tried as well, for the ramps of up to maxLevels levels. Returns the error.
extern "C" double EncodeEndPoints(int *levels, int maxLevels, int count, double (*points)[3], double *weights, double *scale,
                                  double (*ends)[3], int *rgbEnds, int *indexes)
{
    static double error[2];
    static double tryEnds[2][3];
    // [ramp - 3][levels - 2][variant][end point][share of ends[0], share of ends[1]]
    static double remap[2][2][6][2][2] = {
        { { { { 2, -1 }, { 0, 1 } }, { { 1, 0 }, { -1, 2 } } } },
        { { { { 1, 0 }, { 0, 1 } }, { { 1, 0 }, { -2, 3 } }, { { 3, -2 }, { 0, 1 } },
            { { 2, -1 }, { -1, 2 } }, { { 1.5, -0.5 }, { 0, 1 } }, { { 1, 0 }, { -0.5, 1.5 } } },
          { { { 1.5, -0.5 }, { 0, 1 } }, { { 1, 0 }, { -0.5, 1.5 } } } }
    };
    static int variants[2][3] = { { 2, 0, 0 }, { 6, 2, 0 } };
    int ramp[2];
    int tryIndexes[2][16];
    int tryRgb[2][2][3];
    int cur, best, mode, v, i, j;

    ramp[0] = *levels == 4 ? 1 : 0;
    error[0] = QuantizeEndPoints_A5D570(ramp[0] + 3, count, points, weights, scale, ends, tryRgb[0], tryIndexes[0]);
    cur = 1;
    maxLevels -= 2;
    *levels -= 2;
    for (mode = 0; mode < maxLevels; mode++) {
        for (v = 0; v < variants[mode][*levels]; v++) {
            for (i = 0; i < 2; i++)
                for (j = 0; j < 3; j++)
                    tryEnds[i][j] = remap[mode][*levels][v][i][0] * ends[0][j] + remap[mode][*levels][v][i][1] * ends[1][j];
            ramp[cur] = mode;
            error[cur] = QuantizeEndPoints_A5D570(mode + 3, count, points, weights, scale, tryEnds, tryRgb[cur], tryIndexes[cur]);
            if (error[cur] < error[1 - cur])
                cur = 1 - cur;
        }
    }
    best = 1 - cur;
    for (i = 0; i < count; i++)
        indexes[i] = tryIndexes[best][i];
    for (i = 0; i < 2; i++)
        for (j = 0; j < 3; j++)
            rgbEnds[i * 3 + j] = tryRgb[best][i][j];
    *levels = ramp[best] + 3;
    return error[best];
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
