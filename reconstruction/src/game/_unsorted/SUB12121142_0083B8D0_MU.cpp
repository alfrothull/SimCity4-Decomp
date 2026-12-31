#include "GZDrawSoftRender.h"

inline unsigned Conv_0083B8D0_0083B8D0(unsigned c) { cPixelChannels p; p.r = (c >> 9) & 0x7c00; p.g = (c >> 6) & 0x3e0; p.b = (c >> 3) & 0x1f; return (p.r & 0x7c00) + (p.g & 0x3e0) + (p.b & 0x1f) - 0x8000; }
#pragma code_seg(".text$0083B8D0")
#define BODY if ((row[sx >> 16] & 0xffffff) != p.colorKey) *d = (unsigned short)Conv_0083B8D0_0083B8D0(row[sx >> 16]);
void __cdecl FUN_0083B8D0_0083B8D0(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff; unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned* row = (unsigned*)(src.bits + ((y * p.dv + p.v) >> 16) * src.stride); unsigned sx = x * p.du + p.u;
        for (unsigned len = e - s; len; --len) {
            BODY
            d++;
            sx += p.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora
