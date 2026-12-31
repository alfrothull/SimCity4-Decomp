#include "GZDrawSoftRender.h"

unsigned Blend_84bd40_008540F0(unsigned d, unsigned s, unsigned a);
inline unsigned Cv_008540F0_008540F0(unsigned c) { cPixelChannels p; p.a = (c & 0xf0) << 8; p.r = 0xf00; p.g = 0xf0; p.b = 0xf; return (p.a & 0xf000) + (p.r & 0xf00) + (p.g & 0xf0) + (p.b & 0xf) | 0xffff0000; }
#pragma code_seg(".text$008540F0")
void FUN_008540F0_008540F0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    unsigned al = fl.color >> 28;
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned short *d = (unsigned short *)(ds.stride * y + ds.bits);
        d += x;
        unsigned char *s = (unsigned char *)(ss.stride * y + ss.bits);
        r += 2;
        s += x;
        for (int c = b - a; c; --c) {
            if (fl.colorKey) {
                unsigned dp = *d;
                *d = (unsigned short)Blend_84bd40_008540F0(dp, Cv_008540F0_008540F0(*s), al);
            }
            ++d; ++s;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora
