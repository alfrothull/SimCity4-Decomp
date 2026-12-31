#include "GZDrawSoftRender.h"

#pragma code_seg(".text$00863E10")
void FUN_00863e10_00863E10(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        r += 2;
        unsigned char *d = (unsigned char *)(ds.stride * y + ds.bits) + x;
        int c = b - a;
        if (c) {
            unsigned char *s = (unsigned char *)(ss.stride * y + ss.bits) + x;
            do {
                *d++ = *s++;
            } while (--c);
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
