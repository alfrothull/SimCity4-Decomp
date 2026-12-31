// @place 00849270 ?Blit_00849270@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

inline unsigned Blend_00849270(unsigned d, unsigned s, int a)
{
    return (((s & 0xf0) - (d & 0xf0)) * a + ((d & 0xfffffff0) + 8) * 0x10 & 0xf00) +
           (((s & 0xf0f) - (d & 0xf0f)) * a + (d & 0xffffff0f) * 0x10 + 0x808 & 0xf0f0) >> 4 | 0xf000;
}
inline unsigned Conv_00849270(unsigned c) { return c | 0xffff0000; }
void __cdecl Blit_00849270(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    int a = p.color >> 28;
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned short* row = (unsigned short*)(src.bits + ((y * p.dv + p.v) >> 16) * src.stride);
        unsigned sx = x * p.du + p.u;
        for (unsigned len = e - s; len; --len) {
            unsigned v = row[sx >> 16];
            if ((v & 0xfff) != p.colorKey)
            *d = (unsigned short)Blend_00849270(*d, Conv_00849270(v), a);
            d++;
            sx += p.du;
        }
    } while (--n);
}
// submitted: g2-a; model opus
