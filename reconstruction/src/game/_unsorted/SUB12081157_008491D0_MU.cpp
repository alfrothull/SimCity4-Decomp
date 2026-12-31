#include "GZDrawSoftRender.h"

struct UV_008491D0 { unsigned u0, v0, du, dv; };
#pragma code_seg(".text$008491D0")
void G311Fill_008491D0_008491D0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, UV_008491D0 t, int, int, unsigned key)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned y = a >> 16;
        unsigned x = a & 0xffff;
        unsigned short *d = (unsigned short *)(ds.stride * y + ds.bits) + x;
        unsigned short *s = (unsigned short *)(((t.dv * y + t.v0) >> 16) * ss.stride + ss.bits);
        r += 2;
        unsigned u = t.du * x + t.u0;
        for (int c = b - a; c; --c) {
            unsigned v = s[u >> 16];
            if ((v & 0xfff) != key) *d = v;
            ++d;
            u += t.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
