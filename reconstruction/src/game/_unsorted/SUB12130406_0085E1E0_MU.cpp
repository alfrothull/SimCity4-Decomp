#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"
unsigned BlendPixel8888_0085E1E0(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$0085E1E0")
void FUN_0085E1E0_0085E1E0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned char *row = (unsigned char *)(((fl.dv * y + fl.v) >> 16) * ss.stride + ss.bits);
        unsigned u = fl.du * x + fl.u;
        for (int k = b - a; k; --k) {
            if (fl.colorKey) {
                unsigned c = MulColor((row[u >> 16] << 24) + 0xffffff, fl.color);
                *d = BlendPixel8888_0085E1E0(*d, c, c >> 24);
            }
            ++d;
            u += fl.du;
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
