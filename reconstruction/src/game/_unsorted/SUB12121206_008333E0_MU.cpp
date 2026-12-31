#include "GZDrawSoftRender.h"

unsigned short Blend_83c490_008333E0(unsigned d, unsigned s, unsigned a);
inline unsigned Conv_008333E0_008333E0(unsigned c) { return c | 0xffff0000; }
#pragma code_seg(".text$008333E0")
void __cdecl FUN_008333E0_008333E0(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    unsigned a = p.color >> 27;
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
            unsigned dv = *d;
            *d = Blend_83c490_008333E0(dv, Conv_008333E0_008333E0(v), a);
            d++;
            sp++;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude
