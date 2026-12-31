#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"
unsigned BlendPixel8888_0085AA50(unsigned d, unsigned s, unsigned a);
__forceinline unsigned Expand_0085AA50(unsigned v) { unsigned g = (v & 0x7e0) << 5; unsigned t = ((g + (g >> 6)) & 0xff00) + (((((v & 0xf800) + 0xff0000) << 5) + (v & 0x1f)) * 8); return t + ((t >> 5) & 0x70007); }

#pragma code_seg(".text$0085AA50")
void FUN_0085AA50_0085AA50(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned short *row = (unsigned short *)(((fl.dv * y + fl.v) >> 16) * ss.stride + ss.bits);
        unsigned u = fl.du * x + fl.u;
        for (int k = b - a; k; --k) {
            unsigned v = row[u >> 16];
            if ((v & 0xffff) != fl.colorKey) {
                unsigned c = MulColor(Expand_0085AA50(v), fl.color);
                *d = BlendPixel8888_0085AA50(*d, c, c >> 24);
            }
            ++d;
            u += fl.du;
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
