// @place 00836B80 ?Blit_00836B80@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

unsigned __cdecl Blend555_0083C490(unsigned d, unsigned s, int a);
inline unsigned CV_00836B80(unsigned c, const cPixelChannels& f) { cPixelChannels p; unsigned t = c >> 1; p.r = t & f.r; p.g = t & f.g; p.b = c; return (p.r & f.r) + (p.g & f.g) + (p.b & f.b) + 0xffff8000 | 0xffff0000; }
inline unsigned Conv_00836B80(unsigned c) { cPixelChannels f; f.r = 0x7c00; f.g = 0x3e0; f.b = 0x1f; return CV_00836B80(c, f); }
void __cdecl Blit_00836B80(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    int a = p.color >> 27;
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned short* sp = (unsigned short*)(src.bits + y * src.stride) + x;
        for (unsigned len = e - s; len; --len) {
            unsigned dv = *d;
            *d = (unsigned short)Blend555_0083C490(dv, Conv_00836B80(*sp), a);
            d++;
            sp++;
        }
    } while (--n);
}
// submitted: g4-a; model opus
