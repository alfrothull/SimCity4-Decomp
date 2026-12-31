#include "GZDrawSoftRender.h"

inline unsigned Cv_0085D4F0_0085D4F0(unsigned c) { cPixelChannels p; p.a = c << 24; p.r = 0xff0000; p.g = 0xff00; p.b = 0xff; return (p.a & 0xff000000) + (p.r & 0xff0000) + (p.g & 0xff00) + (p.b & 0xff); }
unsigned Blend_8576b0_0085D4F0(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$0085D4F0")
void FUN_0085d4f0_0085D4F0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, unsigned al, int, int, int, int, unsigned col)
{
    al = col >> 24;
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned char *s = (unsigned char *)(ss.stride * y + ss.bits);
        r += 2;
        s += x;
        int c = b - a;
        if (c) do {
            unsigned dp = *d;
            *d = Blend_8576b0_0085D4F0(dp, Cv_0085D4F0_0085D4F0(*s), al);
            ++d; ++s;
        } while (--c);
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora
