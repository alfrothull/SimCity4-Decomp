// @place 008533A0 ?Blit_008533A0@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

inline unsigned Conv_008533A0(unsigned c) { cPixelChannels p; p.a = (c & 0xf0) << 8; p.r = 0xf00; p.g = 0xf0; p.b = 0xf; return (p.a & 0xf000) + p.r + p.g + p.b; }
void __cdecl Blit_008533A0(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned char* sp = (unsigned char*)(src.bits + y * src.stride) + x;
        for (unsigned len = e - s; len; --len) {
            *d = (unsigned short)Conv_008533A0(*sp);
            d++;
            sp++;
        }
    } while (--n);
}
// submitted: g2-a; model opus
