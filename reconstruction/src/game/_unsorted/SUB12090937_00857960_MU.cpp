#include "GZDrawSoftRender.h"

#pragma code_seg(".text$00857960")
void FUN_00857960_00857960(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo t)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned short *s = (unsigned short *)(((t.dv * y + t.v) >> 16) * ss.stride + ss.bits);
        r += 2;
        unsigned u = t.du * x + t.u;
        for (int c = b - a; c; --c) {
            unsigned w = s[u >> 16];
            if ((w & 0x7fff) != t.colorKey)
            {
            unsigned q = (-(int)((w >> 15) & 1) & 0xff000000) + ((((w & 0x7c00) * 8 + (w & 0x3e0)) * 8 + (w & 0x1f)) * 8);
            *d = ((q >> 5) & 0x70707) + q;
            }
            ++d;
            u += t.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
