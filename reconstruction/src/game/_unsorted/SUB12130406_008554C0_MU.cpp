#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"
unsigned BlendPixel8888_008554C0(unsigned d, unsigned s, unsigned a);
__forceinline unsigned Expand_008554C0(unsigned v) { unsigned e = ((((((v & 0xfffff000) << 4) + (v & 0xf00)) << 4) + (v & 0xf0)) << 4) + (v & 0xf); e <<= 4; return ((e >> 4) & 0xf0f0f0f) + e; }

#pragma code_seg(".text$008554C0")
void FUN_008554C0_008554C0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff, y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned short *s = (unsigned short *)(ss.stride * y + ss.bits) + x;
        for (int k = b - a; k != 0; --k) {
            unsigned c = MulColor(Expand_008554C0(*s), fl.color);
            *d = BlendPixel8888_008554C0(*d, c, c >> 24);
            ++d; ++s;
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
