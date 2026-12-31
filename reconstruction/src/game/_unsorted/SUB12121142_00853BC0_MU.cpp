#include "GZDrawSoftRender.h"

inline unsigned Cv_00853BC0_00853BC0(unsigned c) { cPixelChannels p; p.a = (c & 0xf0) << 8; p.r = 0xf00; p.g = 0xf0; p.b = 0xf; return (p.a & 0xf000) + (p.r & 0xf00) + (p.g & 0xf0) + (p.b & 0xf) | 0xffff0000; }
#pragma code_seg(".text$00853BC0")
void FUN_00853bc0_00853BC0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, unsigned uo, unsigned vo)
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
        unsigned char *row = (unsigned char *)(v * ss.stride + ss.bits);
        unsigned char *s = row + u;
        for (int c = b - a; c; --c) {
            *d = (unsigned short)Cv_00853BC0_00853BC0((*s));
            ++d; ++s;
            if (++u >= ss.width) { u = 0; s = row; }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora
