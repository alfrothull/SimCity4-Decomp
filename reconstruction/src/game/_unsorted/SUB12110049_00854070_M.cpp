// @place 00854070 ?Blit_00854070@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

inline unsigned Conv_00854070(unsigned c) { cPixelChannels p; p.a = (c & 0xf0) << 8; p.r = 0xf00; p.g = 0xf0; p.b = 0xf; return (p.a & 0xf000) + p.r + p.g + p.b; }
void __cdecl Blit_00854070(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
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
            if (p.colorKey)
            *d = (unsigned short)Conv_00854070(*sp);
            d++;
            sp++;
        }
    } while (--n);
}
// submitted: g2-a; model opus
