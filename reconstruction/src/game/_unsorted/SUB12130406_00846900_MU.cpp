// span loop: 16-bit 565 destination blended (alpha = result >> 27) with 8-bit alpha texture (gated) * colour (MMX kernel MulColor, sc4_mmx.h)
#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"

__forceinline unsigned Pack565_00846900_00846900(unsigned c)
{
    return ((c & 0xf800f8) * 0x21 + (c & 0xfc00) * 8) >> 8;
}
__forceinline unsigned Blend565_00846900_00846900(unsigned d, unsigned s, unsigned a)
{
    return (((s & 0x7e0) - (d & 0x7e0)) * a + ((d & 0xffffffe0) + 0x10) * 0x20 & 0xfc00) +
           (((s & 0xf81f) - (d & 0xf81f)) * a + (d & 0xfffff81f) * 0x20 + 0x8010 & 0x1f03e0) >> 5;
}

#pragma code_seg(".text$00846900")
extern "C" void __cdecl FUN_00846900_00846900(unsigned *spans, int count, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src,
                                     cSpanImageInfo fl)
{
    do {
        unsigned a = spans[0];
        unsigned b = spans[1];
        spans += 2;
        unsigned x = a & 0xffff, y = a >> 16;
        unsigned short *d = (unsigned short *)(dst.bits + dst.stride * y) + x;
        unsigned char *row = (unsigned char *)(((fl.dv * y + fl.v) >> 16) * src.stride + src.bits);
        unsigned u = fl.du * x + fl.u;
        for (int n = b - a; n != 0; --n) {
            if (fl.colorKey) {
                unsigned c = MulColor((row[u >> 16] << 24) + 0xffffff, fl.color);
                unsigned al = c >> 27;
                unsigned pk = Pack565_00846900_00846900(c);
                *d = (unsigned short)Blend565_00846900_00846900(*d, pk, al);
            }
            ++d;
            u += fl.du;
        }
    } while (--count);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
