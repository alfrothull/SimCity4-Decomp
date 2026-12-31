// span loop: 16-bit 1555 destination = 16-bit 1-5-5-5 texture expanded to 8888 * colour (MMX kernel MulColor, sc4_mmx.h)
#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"

// 8888 -> 1555 through a component struct (unpack, then pack: both mask, as the original does)
__forceinline void Unpack1555_00834170(cPixelChannels &p, unsigned c)
{
    p.a = (c >> 16) & 0x8000;
    p.r = (c >> 9) & 0x7c00;
    p.g = (c >> 6) & 0x3e0;
    p.b = (c >> 3) & 0x1f;
}
__forceinline unsigned short Pack1555_00834170(const cPixelChannels &p)
{
    return (unsigned short)((p.a & 0x8000) + (p.r & 0x7c00) + (p.g & 0x3e0) + (p.b & 0x1f));
}

__forceinline unsigned Expand_00834170(unsigned v) { unsigned t = (-(int)((v >> 15) & 1) & 0xff000000) + (((v & 0x1f) + ((v & 0x3e0) + (v & 0x7c00) * 8) * 8) * 8); return t + ((t >> 5) & 0x70707); }

#pragma code_seg(".text$00834170")
extern "C" void __cdecl FUN_00834170_00834170(unsigned *spans, int count, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src,
                                     int, int, int, int, int, unsigned color, unsigned key)
{
    do {
        unsigned a = spans[0];
        unsigned b = spans[1];
        spans += 2;
        unsigned x = a & 0xffff, y = a >> 16;
        unsigned short *d = (unsigned short *)(dst.bits + dst.stride * y) + x;
        unsigned short *s = (unsigned short *)(src.bits + src.stride * y) + x;
        for (int n = b - a; n != 0; --n) {
            unsigned v = *s;
            if ((v & 0x7fff) != key) {
                {
                    cPixelChannels p;
                    Unpack1555_00834170(p, MulColor(Expand_00834170(v), color));
                    *d = Pack1555_00834170(p);
                }
            }
            ++d; ++s;
        }
    } while (--count);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// improves: 00834170
// submitted: ploppable-llama; model claude-opus-5-5
