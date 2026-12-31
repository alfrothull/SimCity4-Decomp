#include "GZDrawSoftRender.h"

inline unsigned Cv_0085E050_0085E050(unsigned c) { cPixelChannels p; p.a = c << 24; p.r = 0xff0000; p.g = 0xff00; p.b = 0xff; return (p.a & 0xff000000) + (p.r & 0xff0000) + (p.g & 0xff00) + (p.b & 0xff); }
unsigned Blend_8576b0_0085E050(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$0085E050")
void FUN_0085e050_0085E050(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo t)
{
    unsigned al = t.color >> 24;
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned char *s = (unsigned char *)(((t.dv * y + t.v) >> 16) * ss.stride + ss.bits);
        unsigned u = t.du * x + t.u;
        for (int c = b - a; c; --c) {
            if (t.colorKey) {
                *d = Blend_8576b0_0085E050(*d, Cv_0085E050_0085E050(s[u >> 16]), al);
            }
            ++d;
            u += t.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora
