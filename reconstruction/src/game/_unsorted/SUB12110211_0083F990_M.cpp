// @place 0083F990 ?Blit_0083F990@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

inline unsigned Blend_0083F990(unsigned d, unsigned s, int a)
{
    return (((s & 0x7e0) - (d & 0x7e0)) * a + ((d & 0xffffffe0) + 0x10) * 0x20 & 0xfc00) +
           (((s & 0xf81f) - (d & 0xf81f)) * a + (d & 0xfffff81f) * 0x20 + 0x8010 & 0x1f03e0) >> 5;
}
inline unsigned Conv_0083F990(unsigned c) { unsigned g = (c & 0xf0) << 3; unsigned t = ((c & 0xf00) << 4) + ((g + (g >> 4)) & 0x7e0) + ((c & 0xf) << 1); return t + ((t >> 4) & 0x801) | 0xffff0000; }
void __cdecl Blit_0083F990(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    int a = p.color >> 27;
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
            *d = (unsigned short)Blend_0083F990(*d, Conv_0083F990(v), a);
            d++;
            sx += p.du;
        }
    } while (--n);
}
// submitted: g3-a; model opus
