// @place 0084E990 ?Blit_0084E990@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

inline unsigned Conv_0084E990(unsigned c) { cPixelChannels p; p.r = (c >> 4) & 0xf00; p.g = (c >> 3) & 0xf0; p.b = (c >> 1) & 0xf; return (p.r & 0xf00) + (p.g & 0xf0) + (p.b & 0xf) - 0x1000 | 0xffff0000; }
void __cdecl Blit_0084E990(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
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
            if ((v & 0xffff) != p.colorKey)
            *d = (unsigned short)Conv_0084E990(v);
            d++;
            sp++;
        }
    } while (--n);
}
// submitted: g2-a; model opus
