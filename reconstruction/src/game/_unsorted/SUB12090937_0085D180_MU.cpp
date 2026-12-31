#include "GZDrawSoftRender.h"

unsigned Blend_8576b0_0085D180(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$0085D180")
void FUN_0085D180_0085D180(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    unsigned al = fl.color >> 24;
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned y = a >> 16;
        unsigned x = a & 0xffff;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned u = (x + fl.u) % ss.width;
        unsigned v = (y + fl.v) % ss.height;
        unsigned *row = (unsigned *)(v * ss.stride + ss.bits);
        unsigned *s = row + u;
        for (int c = b - a; c; --c) {
            unsigned w = *s & 0xffffff;
            if (w != fl.colorKey)
                *d = Blend_8576b0_0085D180(*d, w + 0xff000000, al);
            ++d; ++s;
            if (++u >= ss.width) { u = 0; s = row; }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
