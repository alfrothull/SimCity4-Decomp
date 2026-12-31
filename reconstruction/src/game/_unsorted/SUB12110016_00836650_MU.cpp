#include "GZDrawSoftRender.h"

inline unsigned Blend_00836650_00836650(unsigned dv, unsigned t, int a)
{
    unsigned g = ((t & 0x3e0) - (dv & 0x3e0)) * a + ((((dv & 0xffffffe0) + 0x10) << 5));
    unsigned rb = ((t & 0x7c1f) - (dv & 0x7c1f)) * a + ((dv & 0xfffffc1f) << 5) + 0x4010;
    return (((g & 0x7c00) + (rb & 0xf83e0)) >> 5) | 0x8000;
}
#define CONV_00836650(c) (((c) + 0xffff8000) | 0xffff0000)
#pragma code_seg(".text$00836650")
void __cdecl Blit_00836650_00836650(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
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
            unsigned c = *sp & 0x7fff;
            if (c != p.colorKey) {
                unsigned dv = *d;
                *d = (unsigned short)Blend_00836650_00836650(dv, CONV_00836650(c), a);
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
