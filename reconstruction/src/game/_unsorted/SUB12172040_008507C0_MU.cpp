#include "GZDrawSoftRender.h"

__forceinline void Unpack4444_008507C0_008507C0(cPixelChannels& p, unsigned c) { p.a = (c >> 16) & 0xf000; p.r = (c >> 12) & 0xf00; p.g = (c >> 8) & 0xf0; p.b = (c >> 4) & 0xf; }
__forceinline unsigned short Pack4444_008507C0_008507C0(cPixelChannels& p) { p.r = (p.r & 0xf00) + (p.g & 0xf0); p.r += p.b & 0xf; p.a &= 0xf000; p.r += p.a; return (unsigned short)p.r; }
__forceinline unsigned short Conv_008507C0_008507C0(unsigned c) { cPixelChannels p; Unpack4444_008507C0_008507C0(p, c); return Pack4444_008507C0_008507C0(p); }
#pragma code_seg(".text$008507C0")
#define BODY if ((*sp & 0xffffff) != p.colorKey) *d = (unsigned short)Conv_008507C0_008507C0(*sp);
void __cdecl FUN_008507C0_008507C0(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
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
