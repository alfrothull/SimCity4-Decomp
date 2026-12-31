#include "GZDrawSoftRender.h"

inline unsigned Cv_00854900_00854900(unsigned c) { cPixelChannels p; p.a = (c & 0xf0) << 8; p.r = 0xf00; p.g = 0xf0; p.b = 0xf; return (p.a & 0xf000) + (p.r & 0xf00) + (p.g & 0xf0) + (p.b & 0xf) | 0xffff0000; }
#pragma code_seg(".text$00854900")
void FUN_00854900_00854900(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, unsigned ox, unsigned oy, int, int, int, int, int flag)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned y = a >> 16;
        unsigned short *d = (unsigned short *)(ds.stride * y + ds.bits);
        r += 2;
        unsigned x = a & 0xffff;
        d += x;
        unsigned u = (x + ox) % ss.width;
        unsigned char *row = (unsigned char *)(ss.bits + (y + oy) % ss.height * ss.stride);
        unsigned char *s = row + u;
        for (int c = b - a; c; --c) {
            if (flag) *d = (unsigned short)Cv_00854900_00854900((*s));
            ++d; ++s;
            if (++u >= ss.width) { u = 0; s = row; }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora
