#include "GZDrawSoftRender.h"

unsigned Blend_8576b0_00856E00(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$00856E00")
void FUN_00856e00_00856E00(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo t)
{
    unsigned al = t.color >> 24;
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned short *s = (unsigned short *)(((t.dv * y + t.v) >> 16) * ss.stride + ss.bits);
        unsigned u = t.du * x + t.u;
        for (int c = b - a; c; --c) {
            unsigned w = s[u >> 16];
            unsigned q = (-(int)((w >> 15) & 1) & 0xff000000) + ((((w & 0x7c00) * 8 + (w & 0x3e0)) * 8 + (w & 0x1f)) * 8);
            *d = Blend_8576b0_00856E00(*d, ((q >> 5) & 0x70707) + q, al);
            ++d;
            u += t.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
