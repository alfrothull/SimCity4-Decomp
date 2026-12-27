// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
// State of the time-stretching sample converter.
struct SndConverter
{
    char pad_0x00[0x1c];
    const unsigned char *pattern;  // 0x1c
    int pad_0x20;
    float ratio;            // 0x24
    float error;            // 0x28
    int block;              // 0x2c  samples in one block
    int buffered;           // 0x30  input samples left
    int pending;            // 0x34  samples waiting in the buffer at 0x40
    int ready;              // 0x38  output samples left
};
int __cdecl FUN_0086fe70(int block, float ratio, const unsigned char **pattern, float *error);
#pragma code_seg(".text$0086FDC0")
// How many more input samples are needed to produce n output samples,
// limited to the input that is left.
int __cdecl FUN_0086fdc0(SndConverter *conv, int n)
{
    if (n <= conv->ready)
        return 0;
    int left = n - conv->ready;
    const unsigned char *pattern = conv->pattern;
    int shift = 0;
    int total = 0;
    float error = conv->error;
    int avail = conv->buffered;
    while (left > 0)
    {
        if (avail < conv->block)
            break;
        if (avail < conv->block * 2)
            shift = 0;
        else
            shift = FUN_0086fe70(conv->block, conv->ratio, &pattern, &error);
        int consumed;
        if (shift >= 0)
            consumed = conv->block;
        else
            consumed = conv->block * 2;
        int produced = consumed + shift;
        total += consumed;
        avail -= consumed;
        if (left <= produced)
        {
            left = 0;
            break;
        }
        left -= produced;
    }
    if (shift > 0)
        total += conv->block;
    if (left > 0)
    {
        if (left > avail)
            total += avail;
        else
            total += left;
    }
    if (total <= conv->pending)
        return 0;
    return total - conv->pending;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 0086FDC0
