// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
#include <string.h>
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
    int pending;            // 0x34  samples waiting in saved[]
    int ready;              // 0x38  output samples left
    int readPos;            // 0x3c
    float saved[0x1fe];     // 0x40
};
int __cdecl FUN_0086fe70(int block, float ratio, const unsigned char **pattern, float *error);
void __cdecl FUN_00870070(SndConverter *conv, float **src, int shift);
int __cdecl FUN_00870250(SndConverter *conv, int *count, float **dst);
#pragma code_seg(".text$0086FF80")
// Converts up to n samples from src into dst and returns how many were written.
int __cdecl FUN_0086ff80(SndConverter *conv, int n, float *src, float *dst)
{
    int total = FUN_00870250(conv, &n, &dst);
    if (n == 0)
        return total;
    int shift = 0;
    while (n > 0)
    {
        if (conv->buffered < conv->block)
            break;
        if (conv->buffered < conv->block * 2)
            shift = 0;
        else
            shift = FUN_0086fe70(conv->block, conv->ratio, &conv->pattern, &conv->error);
        FUN_00870070(conv, &src, shift);
        total += FUN_00870250(conv, &n, &dst);
    }
    if (shift > 0)
    {
        memcpy(conv->saved, src, conv->block * 4);
        conv->pending = conv->block;
        src += conv->block;
    }
    if (n > 0)
    {
        int count = n > conv->buffered ? conv->buffered : n;
        memcpy(dst, src, count * 4);
        conv->buffered -= count;
        total += count;
    }
    return total;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 0086FF80
