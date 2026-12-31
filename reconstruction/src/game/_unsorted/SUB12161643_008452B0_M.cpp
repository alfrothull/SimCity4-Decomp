// @place 008452B0 ?Blit_008452B0@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

struct Fmt_008452B0 { unsigned m[6]; };
inline unsigned CV_008452B0(unsigned c, const Fmt_008452B0& f) { cPixelChannels p; p.r = (c >> 8) & f.m[0]; p.g = (c >> 5) & 0x7e0; p.b = (c >> 3) & 0x1f; return (p.r & f.m[3]) + (p.g & 0x7e0) + (p.b & 0x1f); }
inline unsigned Conv_008452B0(unsigned c) { Fmt_008452B0 f; f.m[0] = 0xf800; f.m[1] = 0x7e0; f.m[2] = 0x1f; f.m[3] = 0xfffff800; f.m[4] = 0x7e0; f.m[5] = 0x1f; return CV_008452B0(c, f); }
void __cdecl Blit_008452B0(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned* sp = (unsigned*)(src.bits + y * src.stride) + x;
        for (unsigned len = e - s; len; --len) {
            unsigned v = *sp;
            if ((v & 0xffffff) != p.colorKey)
            *d = (unsigned short)Conv_008452B0(v);
            d++;
            sp++;
        }
    } while (--n);
}

// submitted: ploppable-llama; model claude-opus-5-5
