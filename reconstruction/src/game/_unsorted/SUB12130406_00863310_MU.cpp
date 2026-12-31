#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"
// 8888 component struct: the alpha-only destination unpacks the coloured texel and keeps its a
__forceinline void Unpack8888_00863310_00863310(cPixelChannels &p, unsigned c) { p.a = c >> 24; p.r = (c >> 16) & 0xff; p.g = (c >> 8) & 0xff; p.b = c & 0xff; }

#pragma code_seg(".text$00863310")
void FUN_00863310_00863310(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff, y = a >> 16;
        unsigned char *d = (unsigned char *)(ds.stride * y + ds.bits) + x;
        unsigned *s = (unsigned *)(ss.stride * y + ss.bits) + x;
        for (int k = b - a; k != 0; --k) {
            cPixelChannels p;
            Unpack8888_00863310_00863310(p, MulColor((*s & 0xffffff) + 0xff000000, fl.color));
            *d = (unsigned char)p.a;
            ++d; ++s;
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
