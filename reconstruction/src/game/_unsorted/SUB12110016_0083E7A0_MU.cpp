#include "GZDrawSoftRender.h"

inline unsigned Blend565_0083E7A0_0083E7A0(unsigned d, unsigned s, int a)
{
    return ((((s & 0x7e0) - (d & 0x7e0)) * a + ((d & 0xffffffe0) + 0x10) * 0x20 & 0xfc00) +
            (((s & 0xf81f) - (d & 0xf81f)) * a + 0x8010 + (d & 0xfffff81f) * 0x20 & 0x1f03e0)) >> 5;
}

#define CONV_0083E7A0(c) ((((c) & 0xffffffe0) + (((c) >> 4) & 0x20) + (c)) & 0xffff)
#pragma code_seg(".text$0083E7A0")
void __cdecl BlitKey565_0083E7A0_0083E7A0(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    int a = p.color >> 27;
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned y = s >> 16;
        unsigned x = s & 0xffff;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned sx = (x + p.u) % src.width;
        unsigned short* row = (unsigned short*)(src.bits + (y + p.v) % src.height * src.stride);
        unsigned short* sp = row + sx;
        for (unsigned len = e - s; len; --len) {
            unsigned c = *sp;
            if ((c & 0x7fff) != p.colorKey) {
                unsigned dv = *d;
                unsigned t = CONV_0083E7A0(c);
                *d = (unsigned short)Blend565_0083E7A0_0083E7A0(dv, t, a);
            }
            d++;
            sp++;
            if (++sx >= src.width) {
                sx = 0;
                sp = row;
            }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: g1-b; model opus
