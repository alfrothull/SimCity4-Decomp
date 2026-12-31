#include "GZDrawSoftRender.h"

__forceinline void Unpack_008389B0_008389B0(cPixelChannels &p, unsigned c) { p.a = (c >> 16) & 0x8000; p.r = (c >> 9) & 0x7c00; p.g = (c >> 6) & 0x3e0; p.b = (c >> 3) & 0x1f; }
__forceinline unsigned short Pack_008389B0_008389B0(cPixelChannels &p) { p.g &= 0x3e0; p.g += p.b & 0x1f; p.g += p.a & 0x8000; p.g += p.r & 0x7c00; return (unsigned short)p.g; }
inline unsigned Conv_008389B0_008389B0(unsigned c) { cPixelChannels p; Unpack_008389B0_008389B0(p, c); return Pack_008389B0_008389B0(p); }
#pragma code_seg(".text$008389B0")
#define BODY *d = (unsigned short)Conv_008389B0_008389B0(*sp);
void __cdecl FUN_008389B0_008389B0(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff; unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned* sp = (unsigned*)(src.bits + y * src.stride) + x;
        for (unsigned len = e - s; len; --len) {
            BODY
            d++;
            sp++;
        }
    } while (--n);
}
#pragma code_seg()

// submitted: ploppable-llama; model claude-opus-5-5
