// @place 00853720 ?Blit_00853720@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

inline unsigned Conv_00853720(unsigned c) { cPixelChannels p; p.a = (c & 0xf0) << 8; p.r = 0xf00; p.g = 0xf0; p.b = 0xf; return (p.a & 0xf000) + p.r + p.g + p.b; }
void __cdecl Blit_00853720(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned char* row = (unsigned char*)(src.bits + ((y * p.dv + p.v) >> 16) * src.stride);
        unsigned sx = x * p.du + p.u;
        for (unsigned len = e - s; len; --len) {
            *d = (unsigned short)Conv_00853720(row[sx >> 16]);
            d++;
            sx += p.du;
        }
    } while (--n);
}
// submitted: g2-a; model opus
