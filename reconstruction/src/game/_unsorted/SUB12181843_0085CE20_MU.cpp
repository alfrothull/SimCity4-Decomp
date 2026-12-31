#include "GZDrawSoftRender.h"

unsigned Blend_8576b0_0085CE20(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$0085CE20")
void FUN_0085ce20_0085CE20(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo t)
{
    unsigned al = t.color >> 24;
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        r += 2;
        unsigned *s = (unsigned *)(((t.dv * y + t.v) >> 16) * ss.stride + ss.bits);
        unsigned u = t.du * x + t.u;
        for (int c = b - a; c; --c) {
            unsigned w = s[u >> 16];
            w &= 0xffffff;
            if (w != t.colorKey)
                *d = Blend_8576b0_0085CE20(*d, w + 0xff000000, al);
            ++d;
            u += t.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.5
