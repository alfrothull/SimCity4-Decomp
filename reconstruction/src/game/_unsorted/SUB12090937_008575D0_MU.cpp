#include "GZDrawSoftRender.h"

unsigned Blend_8576b0_008575D0(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$008575D0")
void FUN_008575d0_008575D0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    unsigned al = fl.color >> 24;
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits);
        unsigned short *s = (unsigned short *)(ss.stride * y + ss.bits);
        r += 2;
        d += x; s += x;
        for (int c = b - a; c; --c) {
            unsigned w = *s;
            if ((w & 0x7fff) != fl.colorKey) {
                unsigned dp = *d;
                unsigned t = (-(int)((w >> 15) & 1) & 0xff000000) + ((((w & 0x7c00) * 8 + (w & 0x3e0)) * 8 + (w & 0x1f)) * 8);
                *d = Blend_8576b0_008575D0(dp, ((t >> 5) & 0x70707) + t, al);
            }
            ++d; ++s;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
