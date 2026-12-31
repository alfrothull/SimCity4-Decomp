#include "GZDrawSoftRender.h"

inline unsigned Cv_0085E370_0085E370(unsigned c) { cPixelChannels p; p.a = c << 24; p.r = 0xff0000; p.g = 0xff00; p.b = 0xff; return (p.a & 0xff000000) + (p.r & 0xff0000) + (p.g & 0xff00) + (p.b & 0xff); }
unsigned Blend_8576b0_0085E370_0085E370(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$0085E370")
void FUN_0085E370_0085E370_0085E370(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    unsigned al = fl.color >> 24;
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned y = a >> 16;
        unsigned x = a & 0xffff;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned u = (x + fl.u) % ss.width;
        unsigned v = (y + fl.v) % ss.height;
        unsigned char *row = (unsigned char *)(v * ss.stride + ss.bits);
        unsigned char *s = row + u;
        for (int c = b - a; c; --c) {
            if (fl.colorKey) {
                
                *d = Blend_8576b0_0085E370_0085E370(*d, Cv_0085E370_0085E370(*s), al);
            }
            ++d; ++s;
            if (++u >= ss.width) { u = 0; s = row; }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora
