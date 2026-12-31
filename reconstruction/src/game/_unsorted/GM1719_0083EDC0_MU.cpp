#include "GZDrawSoftRender.h"

inline unsigned Blend555_0083EDC0(unsigned d, unsigned s, int a)
{
    return ((((s & 0x3e0) - (d & 0x3e0)) * a + ((d & 0xffffffe0) + 0x10) * 0x20 & 0x7c00) +
            (((s & 0x7c1f) - (d & 0x7c1f)) * a + 0x4010 + (d & 0xfffffc1f) * 0x20 & 0xf83e0) | 0x100000) >> 5;
}

inline unsigned Blend565_0083EDC0(unsigned d, unsigned s, int a)
{
    return (((s & 0x7e0) - (d & 0x7e0)) * a + ((d & 0xffffffe0) + 0x10) * 0x20 & 0xfc00) +
           (((s & 0xf81f) - (d & 0xf81f)) * a + 0x8010 + (d & 0xfffff81f) * 0x20 & 0x1f03e0) >> 5;
}

inline unsigned Conv_0083EDC0(unsigned c) { return ((c & 0xf800f8) * 0x21 + (c & 0xfc00) * 8) >> 8; }
#pragma code_seg(".text$0083EDC0")
void __cdecl BlitKey8888To565_0083EDC0(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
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
        unsigned* row = (unsigned*)(src.bits + (y + p.v) % src.height * src.stride);
        unsigned* sp = row + sx;
        for (unsigned len = e - s; len; --len) {
            if ((*sp & 0xffffff) != p.colorKey) {
                unsigned dv = *d;
                unsigned t = Conv_0083EDC0(*sp);
                *d = (unsigned short)Blend565_0083EDC0(dv, t, a);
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
