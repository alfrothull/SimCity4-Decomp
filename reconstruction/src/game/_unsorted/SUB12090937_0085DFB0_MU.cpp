#include "GZDrawSoftRender.h"

#pragma code_seg(".text$0085DFB0")
void FUN_0085DFB0_0085DFB0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo t)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned char *s = (unsigned char *)(((t.dv * y + t.v) >> 16) * ss.stride + ss.bits);
        r += 2;
        unsigned u = t.du * x + t.u;
        int c = b - a;
        if (c) for (int i = c; i; --i) {
            if (t.colorKey) *d = (s[u >> 16] << 24) + 0xffffff;
            ++d;
            u += t.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
