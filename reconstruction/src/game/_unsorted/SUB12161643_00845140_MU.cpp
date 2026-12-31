// span loop: 16-bit 565 destination blended (alpha = result >> 27) with 24-bit texture (alpha forced to 0xff) * colour (MMX kernel MulColor, sc4_mmx.h)
#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"

__forceinline unsigned Pack565_00845140_00845140(unsigned c)
{
    unsigned m = c & 0xfc00; c &= 0xf800f8; c *= 0x21; return (c + m * 8) >> 8;
}
__forceinline unsigned Blend565_00845140_00845140(unsigned d, unsigned s, unsigned a)
{
    return (((s & 0x7e0) - (d & 0x7e0)) * a + ((d & 0xffffffe0) + 0x10) * 0x20 & 0xfc00) +
           (((s & 0xf81f) - (d & 0xf81f)) * a + (d & 0xfffff81f) * 0x20 + 0x8010 & 0x1f03e0) >> 5;
}

#pragma code_seg(".text$00845140")
extern "C" void __cdecl FUN_00845140_00845140(unsigned *spans, int count, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src,
                                     cSpanImageInfo fl)
{
    do {
        unsigned a = spans[0];
        unsigned b = spans[1];
        spans += 2;
        unsigned x = a & 0xffff, y = a >> 16;
        unsigned short *d = (unsigned short *)(dst.bits + dst.stride * y) + x;
        unsigned u = (x + fl.u) % src.width;
        unsigned vv = (y + fl.v) % src.height;
        unsigned *row = (unsigned *)(vv * src.stride + src.bits);
        unsigned *s = row + u;
        for (int n = b - a; n != 0; --n) {
            unsigned c = MulColor((*s & 0xffffff) + 0xff000000, fl.color);
            unsigned pk = Pack565_00845140_00845140(c);
            *d = (unsigned short)Blend565_00845140_00845140(*d, pk, c >> 27);
            ++d; ++s;
            if (++u >= src.width) { u = 0; s = row; }
        }
    } while (--count);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
