#include "GZDrawSoftRender.h"

inline unsigned Blend_00844F20_00844F20(unsigned d, unsigned s, int a)
{
    unsigned g = ((s & 0x7e0) - (d & 0x7e0)) * a + (((d & 0xffffffe0) + 0x10) << 5);
    unsigned rb = ((s & 0xf81f) - (d & 0xf81f)) * a + ((d & 0xfffff81f) << 5) + 0x8010;
    return ((g & 0xfc00) + (rb & 0x1f03e0)) >> 5;
}
inline unsigned Conv_00844F20_00844F20(unsigned c) { cPixelChannels p; p.r = (c >> 8) & 0xf800; p.g = (c >> 5) & 0x7e0; p.b = (c >> 3) & 0x1f; return (p.r & 0xfffff800) + (p.g & 0x7e0) + (p.b & 0x1f) | 0xffff0000; }
#pragma code_seg(".text$00844F20")
#define BODY { unsigned v = *sp; unsigned dv = *d; unsigned t = Conv_00844F20_00844F20(v); *d = (unsigned short)Blend_00844F20_00844F20(dv, t, a); }
void __cdecl FUN_00844F20_00844F20(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    int a = p.color >> 27;
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned y = s >> 16; unsigned x = s & 0xffff;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned sx = (x + p.u) % src.width; unsigned* row = (unsigned*)(src.bits + (y + p.v) % src.height * src.stride); unsigned* sp = row + sx;
        for (unsigned len = e - s; len; --len) {
            BODY
            d++;
            sp++; if (++sx >= src.width) { sx = 0; sp = row; }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude
