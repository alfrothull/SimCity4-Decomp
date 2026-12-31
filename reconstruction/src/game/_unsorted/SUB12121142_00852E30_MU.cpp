#include "GZDrawSoftRender.h"

inline unsigned Conv_00852E30_00852E30(unsigned c) { cPixelChannels p; p.r = (c >> 12) & 0xf00; p.g = (c >> 8) & 0xf0; p.b = (c >> 4) & 0xf; return (p.r & 0xf00) + (p.g & 0xf0) + (p.b & 0xf) - 0x1000; }
#pragma code_seg(".text$00852E30")
#define BODY if ((*sp & 0xffffff) != p.colorKey) *d = (unsigned short)Conv_00852E30_00852E30(*sp);
void __cdecl FUN_00852E30_00852E30(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned y = s >> 16; unsigned x = s & 0xffff;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned sx = (x + p.u) % src.width; unsigned* row = (unsigned*)(src.bits + (y + p.v) % src.height * src.stride); unsigned* sp = row + sx;
        for (unsigned len = e - s; len; --len) {
            BODY
            d++;
            sp++; if (++sx >= src.width) { sx = 0; sp = row; }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora
