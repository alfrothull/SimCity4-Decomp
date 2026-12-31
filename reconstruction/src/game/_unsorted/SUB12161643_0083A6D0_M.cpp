// @place 0083A6D0 ?Blit_0083A6D0@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

struct Fmt_0083A6D0 { unsigned m[6]; };
inline unsigned CV_0083A6D0(unsigned c, const Fmt_0083A6D0& f) { cPixelChannels p; p.r = (c >> 9) & 0x7c00; p.g = (c >> 6) & 0x3e0; p.b = (c >> 3) & 0x1f; return (p.r & f.m[3]) + (p.g & f.m[4]) + (p.b & 0x1f) + 0x8000; }
inline unsigned Conv_0083A6D0(unsigned c) { Fmt_0083A6D0 f; f.m[0] = 0x7c00; f.m[1] = 0x3e0; f.m[2] = 0x1f; f.m[3] = 0x7c00; f.m[4] = 0x3e0; f.m[5] = 0x1f; return CV_0083A6D0(c, f); }
void __cdecl Blit_0083A6D0(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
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
            *d = (unsigned short)Conv_0083A6D0(*sp);
            d++;
            sp++;
        }
    } while (--n);
}

// submitted: ploppable-llama; model claude-opus-5-5
