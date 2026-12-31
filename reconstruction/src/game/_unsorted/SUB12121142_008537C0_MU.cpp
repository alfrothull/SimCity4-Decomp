#include "GZDrawSoftRender.h"

inline unsigned Blend_008537C0_008537C0(unsigned d, unsigned s, int a)
{
    unsigned g = ((s & 0xf0) - (d & 0xf0)) * a + (((d & 0xfffffff0) + 8) << 4);
    unsigned rb = ((s & 0xf0f) - (d & 0xf0f)) * a + ((d & 0xffffff0f) << 4) + 0x808;
    return (((g & 0xf00) + (rb & 0xf0f0)) >> 4) | 0xf000;
}
inline unsigned Conv_008537C0_008537C0(unsigned c) { cPixelChannels p; p.a = (c & 0xf0) << 8; p.r = 0xf00; p.g = 0xf0; p.b = 0xf; return (p.a & 0xf000) + (p.r & 0xf00) + (p.g & 0xf0) + (p.b & 0xf) | 0xffff0000; }
#pragma code_seg(".text$008537C0")
#define BODY *d = (unsigned short)Blend_008537C0_008537C0(*d, Conv_008537C0_008537C0(row[sx >> 16]), a);
void __cdecl FUN_008537C0_008537C0(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    int a = p.color >> 28;
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff; unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned char* row = (unsigned char*)(src.bits + ((y * p.dv + p.v) >> 16) * src.stride); unsigned sx = x * p.du + p.u;
        for (unsigned len = e - s; len; --len) {
            BODY
            d++;
            sx += p.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora
