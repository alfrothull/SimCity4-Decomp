// @place 00832870 ?Blit_00832870@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

inline unsigned Conv_00832870(unsigned c) { unsigned t = ((c & 0xf00) << 3) + ((c & 0xf0) << 2) + ((c & 0xf) << 1) + (c & 0x8000); return t + ((t >> 4) & 0x421); }
void __cdecl Blit_00832870(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned short* row = (unsigned short*)(src.bits + ((y * p.dv + p.v) >> 16) * src.stride);
        unsigned sx = x * p.du + p.u;
        for (unsigned len = e - s; len; --len) {
            unsigned v = row[sx >> 16];
            if ((v & 0xfff) != p.colorKey)
            *d = (unsigned short)Conv_00832870(v);
            d++;
            sx += p.du;
        }
    } while (--n);
}
// submitted: g3-a; model opus
