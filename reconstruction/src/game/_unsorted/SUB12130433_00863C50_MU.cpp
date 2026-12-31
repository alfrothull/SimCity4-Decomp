#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"
// 8888 component struct: the alpha-only destination unpacks the coloured texel and keeps its a
__forceinline void Unpack8888_00863C50_00863C50(cPixelChannels &p, unsigned c) { p.a = c >> 24; p.r = (c >> 16) & 0xff; p.g = (c >> 8) & 0xff; p.b = c & 0xff; }

#pragma code_seg(".text$00863C50")
void FUN_00863C50_00863C50(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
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
        for (int c = b - a; c; --c) {
            unsigned w = *s & 0xffffff;
            if (w != fl.colorKey) {
                cPixelChannels p;
            Unpack8888_00863C50_00863C50(p, MulColor(w + 0xff000000, fl.color));
            *d = (unsigned char)p.a;
            }
            ++d; ++s;
            if (++u >= ss.width) { u = 0; s = row; }
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// submitted: ploppable-llama; model claude-opus-5-5
