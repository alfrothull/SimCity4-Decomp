// span loop: 16-bit 1555 destination = 8-bit alpha texture (gated by enable) * colour (MMX kernel MulColor, sc4_mmx.h)
#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"

// 8888 -> 1555 through a component struct (unpack, then pack: both mask, as the original does)
__forceinline void Unpack1555_0083D1D0(cPixelChannels &p, unsigned c)
{
    p.a = (c >> 16) & 0x8000;
    p.r = (c >> 9) & 0x7c00;
    p.g = (c >> 6) & 0x3e0;
    p.b = (c >> 3) & 0x1f;
}
__forceinline unsigned short Pack1555_0083D1D0(const cPixelChannels &p)
{
    return (unsigned short)((p.a & 0x8000) + (p.r & 0x7c00) + (p.g & 0x3e0) + (p.b & 0x1f));
}

#pragma code_seg(".text$0083D1D0")
extern "C" void __cdecl FUN_0083D1D0_0083D1D0(unsigned *spans, int count, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src,
                                     int, int, int, int, int, unsigned color, int enable)
{
    do {
        unsigned a = spans[0];
        unsigned b = spans[1];
        spans += 2;
        unsigned x = a & 0xffff, y = a >> 16;
        unsigned short *d = (unsigned short *)(dst.bits + dst.stride * y) + x;
        unsigned char *s = (unsigned char *)(src.bits + src.stride * y) + x;
        for (int n = b - a; n != 0; --n) {
            if (enable) {
                cPixelChannels p;
                Unpack1555_0083D1D0(p, MulColor((*s << 24) + 0xffffff, color));
                *d = Pack1555_0083D1D0(p);
            }
            ++d; ++s;
        }
    } while (--count);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
