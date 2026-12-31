#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"
unsigned BlendPixel8888_0085DEF0(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$0085DEF0")
void FUN_0085DEF0_0085DEF0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff, y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned char *s = (unsigned char *)(ss.stride * y + ss.bits) + x;
        for (int k = b - a; k != 0; --k) {
            if (fl.colorKey) {
                unsigned c = MulColor((*s << 24) + 0xffffff, fl.color);
                *d = BlendPixel8888_0085DEF0(*d, c, c >> 24);
            }
            ++d; ++s;
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
