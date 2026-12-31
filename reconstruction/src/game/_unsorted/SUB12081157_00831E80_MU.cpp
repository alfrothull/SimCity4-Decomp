#include "GZDrawSoftRender.h"

#pragma code_seg(".text$00831E80")
void FUN_00831e80_00831E80(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, unsigned uo, unsigned vo)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned y = a >> 16;
        unsigned x = a & 0xffff;
        unsigned short *d = (unsigned short *)(ds.stride * y + ds.bits) + x;
        unsigned u = (x + uo) % ss.width;
        unsigned v = (y + vo) % ss.height;
        unsigned short *row = (unsigned short *)(v * ss.stride + ss.bits);
        unsigned short *s = row + u;
        for (int c = b - a; c; --c) {
            unsigned w = *s;
            unsigned q = ((((w & 0xf00) * 2 + (w & 0xf0)) * 2 + (w & 0xf)) * 2) + (w & 0x8000);
            *d = (unsigned short)(((q >> 4) & 0x421) + q);
            ++d; ++s;
            if (++u >= ss.width) { u = 0; s = row; }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
