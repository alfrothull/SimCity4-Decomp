#include "GZDrawSoftRender.h"

unsigned Blend_8576b0_00856200(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$00856200")
void FUN_00856200_00856200(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo t)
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
            if ((w & 0xfff) != t.colorKey) {
                unsigned q = (((((((w >> 12) << 12) << 4) + (w & 0xf00)) << 4) + (w & 0xf0)) << 4) + (w & 0xf);
                q <<= 4;
                *d = Blend_8576b0_00856200(*d, ((q >> 4) & 0xf0f0f0f) + q, al);
            }
            ++d;
            u += t.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
