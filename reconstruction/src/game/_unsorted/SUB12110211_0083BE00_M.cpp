// @place 0083BE00 ?Blit_0083BE00@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

inline unsigned B555b_0083BE00(unsigned d, unsigned s, int a)
{
    return ((((s & 0x3e0) - (d & 0x3e0)) * a + ((d & 0xffffffe0) + 0x10) * 0x20 & 0x7c00) +
            (((s & 0x7c1f) - (d & 0x7c1f)) * a + 0x4010 + (d & 0xfffffc1f) * 0x20 & 0xf83e0)) >> 5 | 0x8000;
}
inline unsigned B555_0083BE00(unsigned d, unsigned s, int a)
{
    return ((((s & 0x3e0) - (d & 0x3e0)) * a + ((d & 0xffffffe0) + 0x10) * 0x20 & 0x7c00) +
            (((s & 0x7c1f) - (d & 0x7c1f)) * a + 0x4010 + (d & 0xfffffc1f) * 0x20 & 0xf83e0) | 0x100000) >> 5;
}
inline unsigned B565_0083BE00(unsigned d, unsigned s, int a)
{
    return (((s & 0x7e0) - (d & 0x7e0)) * a + ((d & 0xffffffe0) + 0x10) * 0x20 & 0xfc00) +
           (((s & 0xf81f) - (d & 0xf81f)) * a + (d & 0xfffff81f) * 0x20 + 0x8010 & 0x1f03e0) >> 5;
}
inline unsigned B4444_0083BE00(unsigned d, unsigned s, int a)
{
    return (((s & 0xf0) - (d & 0xf0)) * a + ((d & 0xfffffff0) + 8) * 0x10 & 0xf00) +
           (((s & 0xf0f) - (d & 0xf0f)) * a + (d & 0xffffff0f) * 0x10 + 0x808 & 0xf0f0) >> 4 | 0xf000;
}
struct Fmt_0083BE00 { unsigned m[3]; };
inline unsigned CV_0083BE00(unsigned c, const Fmt_0083BE00& f) { cPixelChannels p; p.r = (c >> 9) & f.m[0]; p.g = (c >> 6) & f.m[1]; p.b = (c >> 3) & f.m[2]; return (p.r & f.m[0]) + (p.g & f.m[1]) + (p.b & f.m[2]) + 0xffff8000; }
inline unsigned Conv_0083BE00(unsigned c) { Fmt_0083BE00 f; f.m[0] = 0x7c00; f.m[1] = 0x3e0; f.m[2] = 0x1f; return CV_0083BE00(c, f); }
void __cdecl Blit_0083BE00(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned sx = (x + p.u) % src.width;
        unsigned* row = (unsigned*)(src.bits + (y + p.v) % src.height * src.stride);
        unsigned* sp = row + sx;
        for (unsigned len = e - s; len; --len) {
            unsigned c = *sp;
            if ((c & 0xffffff) != p.colorKey) {
                *d = (unsigned short)Conv_0083BE00(c);
            }
            d++;
            sp++;
            if (++sx >= src.width) { sx = 0; sp = row; }
        }
    } while (--n);
}

// submitted: g4-a; model opus
