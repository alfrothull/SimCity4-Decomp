#include "GZDrawSoftRender.h"

#pragma code_seg(".text$0085F9E0")
void FUN_0085f9e0_0085F9E0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned char *d = (unsigned char *)(ds.stride * y + ds.bits);
        unsigned short *s = (unsigned short *)(ss.stride * y + ss.bits);
        r += 2;
        d += x; s += x;
        for (int c = b - a; c; --c) {
            *d++ = -(unsigned char)((*s++ >> 15) & 1);
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
