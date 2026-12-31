// @place 00839350 ?Blit_00839350@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

inline unsigned Blend_00839350(unsigned d, unsigned s, int a)
{
    return ((((s & 0x3e0) - (d & 0x3e0)) * a + ((d & 0xffffffe0) + 0x10) * 0x20 & 0x7c00) +
            (((s & 0x7c1f) - (d & 0x7c1f)) * a + 0x4010 + (d & 0xfffffc1f) * 0x20 & 0xf83e0)) >> 5 | 0x8000;
}
inline unsigned Conv_00839350(unsigned c) { cPixelChannels p; p.a = (c >> 16) & 0x8000; p.r = (c >> 9) & 0x7c00; p.g = (c >> 6) & 0x3e0; p.b = (c >> 3) & 0x1f; return (p.g & 0x3e0) + (p.b & 0x1f) + (p.a & 0xffff8000) + (p.r & 0x7c00) | 0xffff0000; }
inline unsigned BlendR_00839350(unsigned s, unsigned d, int a)
{
    return ((((s & 0x3e0) - (d & 0x3e0)) * a + ((d & 0xffffffe0) + 0x10) * 0x20 & 0x7c00) +
            (((s & 0x7c1f) - (d & 0x7c1f)) * a + 0x4010 + (d & 0xfffffc1f) * 0x20 & 0xf83e0)) >> 5 | 0x8000;
}
void __cdecl Blit_00839350(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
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
        unsigned* row = (unsigned*)(src.bits + (y + p.v) % src.height * src.stride);
        unsigned* sp = row + sx;
        for (unsigned len = e - s; len; --len) {
            unsigned dv = *d;
 unsigned sv = Conv_00839350(*sp);
 *d = (unsigned short)Blend_00839350(dv, sv, a);
            d++;
            sp++;
            if (++sx >= src.width) { sp = row; sx = 0; }
        }
    } while (--n);
}
// submitted: g2-b; model opus
