#include "GZDrawSoftRender.h"

inline unsigned Blend4444_0084DFC0_0084DFC0(unsigned d, unsigned s, int a)
{
    unsigned g = ((s & 0xf0) - (d & 0xf0)) * a + (((d & 0xfffffff0) + 8) << 4);
    unsigned rb = ((s & 0xf0f) - (d & 0xf0f)) * a + ((d & 0xffffff0f) << 4) + 0x808;
    return (((g & 0xf00) + (rb & 0xf0f0)) >> 4) | 0xf000;
}
__forceinline void Unpack_0084DFC0_0084DFC0(cPixelChannels& p, unsigned c) { p.r = (c >> 4) & 0xf00; p.g = (c >> 3) & 0xf0; p.b = (c >> 1) & 0xf; }
__forceinline unsigned Pack_0084DFC0_0084DFC0(cPixelChannels& p) { p.r = (p.r & 0xf00) + (p.b & 0xf); p.r += (p.g & 0xf0) - 0x1000; return p.r | 0xffff0000; }
inline unsigned Conv_0084DFC0_0084DFC0(unsigned c) { cPixelChannels p; Unpack_0084DFC0_0084DFC0(p, c); return Pack_0084DFC0_0084DFC0(p); }
#pragma code_seg(".text$0084DFC0")
#define BODY *d = (unsigned short)Blend4444_0084DFC0_0084DFC0(*d, Conv_0084DFC0_0084DFC0(row[sx >> 16]), a);
void __cdecl FUN_0084DFC0_0084DFC0(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    int a = p.color >> 28;
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned short* row = (unsigned short*)(src.bits + ((y * p.dv + p.v) >> 16) * src.stride);
        unsigned sx = x * p.du + p.u;
        for (unsigned len = e - s; len; --len) {
            BODY
            d++;
            sx += p.du;
        }
    } while (--n);
}
#pragma code_seg()

// submitted: ploppable-llama; model claude-opus-5-5
