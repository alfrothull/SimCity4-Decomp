// @place 0083C370 ?Blit_0083C370@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

inline unsigned Conv_0083C370(unsigned c) { cPixelChannels p; p.a = (c & 0x80) << 8; p.r = 0x7c00; p.g = 0x3e0; p.b = 0x1f; return (p.a & 0x8000) + p.r + p.g + p.b; }
void __cdecl Blit_0083C370(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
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
            *d = (unsigned short)Conv_0083C370(*sp);
            d++;
            sp++;
        }
    } while (--n);
}
// submitted: g2-a; model opus
