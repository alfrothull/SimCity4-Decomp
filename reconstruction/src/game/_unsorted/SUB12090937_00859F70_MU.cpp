#include "GZDrawSoftRender.h"

#pragma code_seg(".text$00859F70")
void FUN_00859F70_00859F70(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, unsigned uo, unsigned vo)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned y = a >> 16;
        unsigned x = a & 0xffff;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned u = (x + uo) % ss.width;
        unsigned v = (y + vo) % ss.height;
        unsigned short *row = (unsigned short *)(v * ss.stride + ss.bits);
        unsigned short *s = row + u;
        for (int c = b - a; c; --c) {
            unsigned w = *s;
            unsigned g = (w & 0x7e0) << 5;
            unsigned rb = (((w & 0xf800) + 0xff0000) << 5) + (w & 0x1f);
            unsigned t = (((g >> 6) + g) & 0xff00) + rb * 8;
            *d = ((t >> 5) & 0x70007) + t;
            ++d; ++s;
            if (++u >= ss.width) { u = 0; s = row; }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
