#include "GZDrawSoftRender.h"

#pragma code_seg(".text$00831940")
void FUN_00831940_00831940(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo t)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned short *d = (unsigned short *)(ds.stride * y + ds.bits) + x;
        unsigned short *s = (unsigned short *)(((t.dv * y + t.v) >> 16) * ss.stride + ss.bits);
        unsigned u = t.du * x + t.u;
        for (int c = b - a; c; --c) {
            unsigned w = s[u >> 16];
            unsigned q = ((((w & 0xf00) * 2 + (w & 0xf0)) * 2 + (w & 0xf)) * 2) + (w & 0x8000);
            *d++ = ((q >> 4) & 0x421) + q;
            u += t.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
