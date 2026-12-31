#include "GZDrawSoftRender.h"

#pragma code_seg(".text$00836590")
void FUN_00836590_00836590(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, unsigned uo, unsigned vo, int, int, int, int, unsigned key)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned y = a >> 16;
        unsigned x = a & 0xffff;
        unsigned short *d = (unsigned short *)(ds.stride * y + ds.bits) + x;
        unsigned u = (x + uo) % ss.width;
        unsigned v = (y + vo) % ss.height;
        r += 2;
        unsigned short *row = (unsigned short *)(v * ss.stride + ss.bits);
        unsigned short *s = row + u;
        for (int c = b - a; c; --c) {
            unsigned w = *s;
            if ((w & 0x7fff) != key) *d = (unsigned short)((w & 0x7fff) + 0x8000);
            ++d; ++s;
            if (++u >= ss.width) { u = 0; s = row; }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
