#include "GZDrawSoftRender.h"

inline unsigned Blend_0083EC90_0083EC90(unsigned d, unsigned s, int a)
{
    unsigned g = ((s & 0x7e0) - (d & 0x7e0)) * a + (((d & 0xffffffe0) + 0x10) << 5);
    unsigned rb = ((s & 0xf81f) - (d & 0xf81f)) * a + ((d & 0xfffff81f) << 5) + 0x8010;
    return ((g & 0xfc00) + (rb & 0x1f03e0)) >> 5;
}
inline unsigned Conv_0083EC90_0083EC90(unsigned c) { unsigned m = c & 0xf800f8; m *= 0x21; c &= 0xfc00; return (m + c * 8) >> 8; }
#pragma code_seg(".text$0083EC90")
#define BODY { unsigned v = row[sx >> 16]; if ((v & 0xffffff) != p.colorKey) { unsigned t = Conv_0083EC90_0083EC90(row[sx >> 16]); unsigned dv = *d; *d = (unsigned short)Blend_0083EC90_0083EC90(dv, t, a); } }
void __cdecl FUN_0083EC90_0083EC90(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    int a = p.color >> 27;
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
// submitted: ploppable-llama; model claude-opus-5-5
