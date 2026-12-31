#include "GZDrawSoftRender.h"

#pragma code_seg(".text$008601E0")
void FUN_008601e0_008601E0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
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
            unsigned v = *s;
            if ((v & 0x7fff) != fl.colorKey) *d = -(unsigned char)((v >> 15) & 1);
            ++d; ++s;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
