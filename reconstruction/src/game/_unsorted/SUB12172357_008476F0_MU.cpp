#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"

#pragma code_seg(".text$008476F0")
void FUN_008476F0_008476F0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned y = a >> 16;
        unsigned x = a & 0xffff;
        unsigned short *d = (unsigned short *)(ds.stride * y + ds.bits) + x;
        unsigned u = (x + fl.u) % ss.width;
        unsigned v = (y + fl.v) % ss.height;
        unsigned short *row = (unsigned short *)(v * ss.stride + ss.bits);
        unsigned short *s = row + u;
        for (int c = b - a; c; --c) {
            unsigned w = *s;
            if ((w & 0xfff) != fl.colorKey) {
                unsigned t = ((((w & 0xf00) + 0xff000) * 16 + (w & 0xf0)) * 16 + (w & 0xf)) * 16;
                unsigned e = ((t >> 4) & 0xf0f0f) + t;
                unsigned m = MulColor(e, fl.color);
                *d = (unsigned short)(((m & 0xf800f8) * 0x21 + (m & 0xfc00) * 8) >> 8);
            }
            ++d; ++s;
            if (++u >= ss.width) { u = 0; s = row; }
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
