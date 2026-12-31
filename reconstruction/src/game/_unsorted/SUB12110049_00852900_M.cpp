// @place 00852900 ?Blit_00852900@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

inline unsigned Conv_00852900(unsigned c) { cPixelChannels p; p.r = (c >> 12) & 0xf00; p.g = (c >> 8) & 0xf0; p.b = (c >> 4) & 0xf; return (p.r & 0xf00) + (p.g & 0xf0) + (p.b & 0xf) - 0x1000 | 0xffff0000; }
void __cdecl Blit_00852900(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned* row = (unsigned*)(src.bits + ((y * p.dv + p.v) >> 16) * src.stride);
        unsigned sx = x * p.du + p.u;
        for (unsigned len = e - s; len; --len) {
            unsigned v = row[sx >> 16];
            if ((v & 0xffffff) != p.colorKey)
            *d = (unsigned short)Conv_00852900(v);
            d++;
            sx += p.du;
        }
    } while (--n);
}
// submitted: g2-a; model opus
