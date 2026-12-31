#include "GZDrawSoftRender.h"

__forceinline void Unpack4444_0085F2D0(cPixelChannels &p, unsigned c)
{
    cPixelChannels q;
    q.a = (c >> 8) & 0xf0; q.r = (c >> 4) & 0xf0; q.g = c & 0xf0; q.b = (c << 4) & 0xf0;
    p.a = (q.a >> 4) + q.a; p.r = (q.r >> 4) + q.r; p.g = (q.g >> 4) + q.g; p.b = (q.b >> 4) + q.b;
}
#define LOOP for (int c = b - a; c; --c)
#pragma code_seg(".text$0085F2D0")
void FUN_0085f2d0_0085F2D0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo t)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned char *d = (unsigned char *)(ds.stride * y + ds.bits) + x;
        unsigned short *s = (unsigned short *)(((t.dv * y + t.v) >> 16) * ss.stride + ss.bits);
        r += 2;
        unsigned u = t.du * x + t.u;
        LOOP {
            unsigned v = s[u >> 16];
            if ((v & 0xfff) != t.colorKey) {
                cPixelChannels p; Unpack4444_0085F2D0(p, v);
                *d = (unsigned char)p.a;
            }
            ++d;
            u += t.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
