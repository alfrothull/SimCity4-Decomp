// @place 008456E0 ?Blit_008456E0@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

inline unsigned Conv_008456E0(unsigned c) { cPixelChannels p; p.r = (c >> 8) & 0xf800; p.g = (c >> 5) & 0x7e0; p.b = (c >> 3) & 0x1f; return (p.r & 0xfffff800) + (p.g & 0x7e0) + (p.b & 0x1f); }
void __cdecl Blit_008456E0(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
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
            *d = (unsigned short)Conv_008456E0(v);
            d++;
            sx += p.du;
        }
    } while (--n);
}
// submitted: g2-a; model opus
