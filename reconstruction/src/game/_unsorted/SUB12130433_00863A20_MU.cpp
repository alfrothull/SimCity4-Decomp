#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"
// 8888 component struct: the alpha-only destination unpacks the coloured texel and keeps its a
__forceinline void Unpack8888_00863A20_00863A20(cPixelChannels &p, unsigned c) { p.a = c >> 24; p.r = (c >> 16) & 0xff; p.g = (c >> 8) & 0xff; p.b = c & 0xff; }

#pragma code_seg(".text$00863A20")
void FUN_00863A20_00863A20(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned char *d = (unsigned char *)(ds.stride * y + ds.bits) + x;
        unsigned *row = (unsigned *)(((fl.dv * y + fl.v) >> 16) * ss.stride + ss.bits);
        unsigned u = fl.du * x + fl.u;
        for (int k = b - a; k; --k) {
            unsigned w = row[u >> 16] & 0xffffff;
            if (w != fl.colorKey) {
                cPixelChannels p;
            Unpack8888_00863A20_00863A20(p, MulColor(w + 0xff000000, fl.color));
            *d = (unsigned char)p.a;
            }
            ++d;
            u += fl.du;
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
