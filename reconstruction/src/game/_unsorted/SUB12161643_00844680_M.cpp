// @place 00844680 ?Blit_00844680@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

struct Fmt_00844680 { unsigned m[6]; };
inline unsigned CV_00844680(unsigned c, const Fmt_00844680& f) { cPixelChannels p; p.r = (c >> 8) & 0xf800; p.g = (c >> 5) & f.m[1]; p.b = (c >> 3) & 0x1f; return (p.r & f.m[3]) + (p.g & 0x7e0) + (p.b & 0x1f); }
inline unsigned Conv_00844680(unsigned c) { Fmt_00844680 f; f.m[0] = 0xf800; f.m[1] = 0x7e0; f.m[2] = 0x1f; f.m[3] = 0xfffff800; f.m[4] = 0x7e0; f.m[5] = 0x1f; return CV_00844680(c, f); }
void __cdecl Blit_00844680(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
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
            *d = (unsigned short)Conv_00844680(*sp);
            d++;
            sp++;
        }
    } while (--n);
}

// submitted: ploppable-llama; model claude-opus-5-5
