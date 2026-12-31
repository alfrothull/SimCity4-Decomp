#include "GZDrawSoftRender.h"

unsigned Blend_8576b0_0085A460(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$0085A460")
void FUN_0085a460_0085A460(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    unsigned al = fl.color >> 24;
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits);
        unsigned short *s = (unsigned short *)(ss.stride * y + ss.bits);
        r += 2;
        d += x; s += x;
        for (int c = b - a; c; --c) {
            unsigned w = *s;
            if ((w & 0xffff) != fl.colorKey) {
                unsigned dp = *d;
                unsigned g = (w & 0x7e0) << 5;
                unsigned rb = (((w & 0xf800) + 0xff0000) << 5) + (w & 0x1f);
                unsigned t = (((g >> 6) + g) & 0xff00) + rb * 8;
                *d = Blend_8576b0_0085A460(dp, ((t >> 5) & 0x70007) + t, al);
            }
            ++d; ++s;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
