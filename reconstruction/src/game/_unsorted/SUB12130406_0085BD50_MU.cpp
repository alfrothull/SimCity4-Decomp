#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"
unsigned BlendPixel8888_0085BD50(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$0085BD50")
void FUN_0085BD50_0085BD50(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned *row = (unsigned *)(((fl.dv * y + fl.v) >> 16) * ss.stride + ss.bits);
        unsigned u = fl.du * x + fl.u;
        for (int k = b - a; k; --k) {
            if ((row[u >> 16] & 0xffffff) != fl.colorKey) {
                unsigned c = MulColor(row[u >> 16], fl.color);
                *d = BlendPixel8888_0085BD50(*d, c, c >> 24);
            }
            ++d;
            u += fl.du;
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
