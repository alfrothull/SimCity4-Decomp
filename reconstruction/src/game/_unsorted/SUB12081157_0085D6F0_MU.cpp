#include "GZDrawSoftRender.h"

#pragma code_seg(".text$0085D6F0")
void G311Fill_0085D6F0_0085D6F0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo t)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned y = a >> 16;
        unsigned x = a & 0xffff;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned char *s = (unsigned char *)(((t.dv * y + t.v) >> 16) * ss.stride + ss.bits);
        r += 2;
        unsigned u = t.du * x + t.u;
        for (int c = b - a; c; --c) {
            *d++ = (s[u >> 16] << 24) + 0xffffff;
            u += t.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
