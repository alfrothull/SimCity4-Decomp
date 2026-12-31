#include "GZDrawSoftRender.h"

unsigned Blend_8576b0_00855320(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$00855320")
void FUN_00855320_00855320(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, unsigned al, int, int, int, int, unsigned col)
{
    al = col >> 24;
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits);
        unsigned short *s = (unsigned short *)(ss.stride * y + ss.bits);
        r += 2;
        d += x; s += x;
        int c = b - a;
        if (c) do {
            unsigned dp = *d;
            unsigned v = *s;
            unsigned t = (((((((v >> 12) << 12) << 4) + (v & 0xf00)) << 4) + (v & 0xf0)) << 4) + (v & 0xf);
            t <<= 4;
            *d = Blend_8576b0_00855320(dp, ((t >> 4) & 0xf0f0f0f) + t, al);
            ++d; ++s;
        } while (--c);
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
