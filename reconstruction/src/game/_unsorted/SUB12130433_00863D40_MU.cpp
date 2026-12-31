#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"
#pragma code_seg(".text$00863D40")
void FUN_00863D40_00863D40(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned y = a >> 16;
        unsigned x = a & 0xffff;
        unsigned char *d = (unsigned char *)(ds.stride * y + ds.bits) + x;
        unsigned u = (x + fl.u) % ss.width;
        unsigned v = (y + fl.v) % ss.height;
        unsigned *row = (unsigned *)(v * ss.stride + ss.bits);
        unsigned *s = row + u;
        for (int k = b - a; k; --k) {
            unsigned w = *s & 0xffffff;
            if (w != fl.colorKey) {
                MulColor(w + 0xff000000, fl.color);
                *d = 0xff;
            }
            ++d; ++s;
            if (++u >= ss.width) { u = 0; s = row; }
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
