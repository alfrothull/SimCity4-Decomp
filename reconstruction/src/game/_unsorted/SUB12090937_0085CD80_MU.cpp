#include "GZDrawSoftRender.h"

#pragma code_seg(".text$0085CD80")
void FUN_0085CD80_0085CD80(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo t)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned *s = (unsigned *)(((t.dv * y + t.v) >> 16) * ss.stride + ss.bits);
        r += 2;
        unsigned u = t.du * x + t.u;
        int c = b - a;
        if (c) for (int i = c; i; --i) {
            unsigned v = s[u >> 16] & 0xffffff;
            if (v != t.colorKey) *d = v + 0xff000000;
            ++d;
            u += t.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
