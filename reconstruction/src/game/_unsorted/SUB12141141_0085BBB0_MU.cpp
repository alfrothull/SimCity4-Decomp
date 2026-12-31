#include "GZDrawSoftRender.h"

unsigned Blend_8576b0_0085BBB0(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$0085BBB0")
void FUN_0085bbb0_0085BBB0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo t)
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
            if ((w & 0xffffff) != t.colorKey)
                *d = Blend_8576b0_0085BBB0(*d, w, al);
            ++d;
            u += t.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
