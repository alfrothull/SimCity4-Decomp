#include "GZDrawSoftRender.h"

unsigned short Blend_84bd40_00849D00(unsigned d, unsigned s, unsigned a);
inline unsigned Conv_00849D00_00849D00(unsigned c) { cPixelChannels p; p.a = -((c >> 15) & 1) & 0xf000; p.r = (c >> 3) & 0xf00; p.g = (c >> 2) & 0xf0; p.b = (c >> 1) & 0xf; return p.a + (p.r & 0xf00) + (p.g & 0xf0) + (p.b & 0xf) | 0xffff0000; }

#pragma code_seg(".text$00849D00")
void __cdecl FUN_00849D00_00849D00(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    unsigned a = p.color >> 28;
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned short* sp = (unsigned short*)(src.bits + y * src.stride) + x;
        for (unsigned len = e - s; len; --len) {
            unsigned v = *sp;
            unsigned cv = Conv_00849D00_00849D00(v);
            unsigned dv = *d;
            *d = Blend_84bd40_00849D00(dv, cv, a);
            d++;
            sp++;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
