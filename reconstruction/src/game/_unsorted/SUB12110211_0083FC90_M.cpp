// @place 0083FC90 ?Blit_0083FC90@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

inline unsigned B555b_0083FC90(unsigned d, unsigned s, int a)
{
    return ((((s & 0x3e0) - (d & 0x3e0)) * a + ((d & 0xffffffe0) + 0x10) * 0x20 & 0x7c00) +
            (((s & 0x7c1f) - (d & 0x7c1f)) * a + 0x4010 + (d & 0xfffffc1f) * 0x20 & 0xf83e0)) >> 5 | 0x8000;
}
inline unsigned B555_0083FC90(unsigned d, unsigned s, int a)
{
    return ((((s & 0x3e0) - (d & 0x3e0)) * a + ((d & 0xffffffe0) + 0x10) * 0x20 & 0x7c00) +
            (((s & 0x7c1f) - (d & 0x7c1f)) * a + 0x4010 + (d & 0xfffffc1f) * 0x20 & 0xf83e0) | 0x100000) >> 5;
}
inline unsigned B565_0083FC90(unsigned d, unsigned s, int a)
{
    return (((s & 0x7e0) - (d & 0x7e0)) * a + ((d & 0xffffffe0) + 0x10) * 0x20 & 0xfc00) +
           (((s & 0xf81f) - (d & 0xf81f)) * a + (d & 0xfffff81f) * 0x20 + 0x8010 & 0x1f03e0) >> 5;
}
inline unsigned B4444_0083FC90(unsigned d, unsigned s, int a)
{
    return (((s & 0xf0) - (d & 0xf0)) * a + ((d & 0xfffffff0) + 8) * 0x10 & 0xf00) +
           (((s & 0xf0f) - (d & 0xf0f)) * a + (d & 0xffffff0f) * 0x10 + 0x808 & 0xf0f0) >> 4 | 0xf000;
}
inline unsigned Conv_0083FC90(unsigned c) { cPixelChannels p; unsigned g = (c & 0xf0) << 3; unsigned t = ((c & 0xf00) << 4) + ((g + (g >> 4)) & 0x7e0) + ((c & 0xf) << 1); return t + ((t >> 4) & 0x801) | 0xffff0000; }
void __cdecl Blit_0083FC90(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    int a = p.color >> 27;
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned sx = (x + p.u) % src.width;
        unsigned short* row = (unsigned short*)(src.bits + (y + p.v) % src.height * src.stride);
        unsigned short* sp = row + sx;
        for (unsigned len = e - s; len; --len) {
            unsigned c = *sp;
            if ((c & 0xfff) != p.colorKey) {
                unsigned dv = *d;
                *d = (unsigned short)B565_0083FC90(dv, Conv_0083FC90(c), a);
            }
            d++;
            sp++;
            if (++sx >= src.width) { sx = 0; sp = row; }
        }
    } while (--n);
}
// submitted: g5-a; model opus
