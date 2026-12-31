#include "GZDrawSoftRender.h"

#pragma code_seg(".text$008604E0")
void FUN_008604e0_008604E0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo t)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned char *d = (unsigned char *)(ds.stride * y + ds.bits) + x;
        unsigned short *s = (unsigned short *)(((t.dv * y + t.v) >> 16) * ss.stride + ss.bits);
        r += 2;
        unsigned u = t.du * x + t.u;
        int c = b - a;
        if (c) for (int i = c; i; --i) {
            unsigned v = s[u >> 16];
            if ((v & 0x7fff) != t.colorKey) *d = -(unsigned char)((v >> 15) & 1);
            ++d;
            u += t.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
