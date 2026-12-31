#include "GZDrawSoftRender.h"

__forceinline void Unpack_0083A140_0083A140(cPixelChannels &p, unsigned c) { p.a = (c >> 16) & 0x8000; p.r = (c >> 9) & 0x7c00; p.g = (c >> 6) & 0x3e0; p.b = (c >> 3) & 0x1f; }
inline unsigned Conv_0083A140_0083A140(unsigned c) { cPixelChannels p; Unpack_0083A140_0083A140(p, c); p.g &= 0x3e0; p.g += p.b & 0x1f; p.g += p.a & 0x8000; p.g += p.r & 0x7c00; return p.g; }

#pragma code_seg(".text$0083A140")
#define BODY if ((*sp & 0xffffff) != p.colorKey) *d = (unsigned short)Conv_0083A140_0083A140(*sp);
void __cdecl FUN_0083A140_0083A140(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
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

// submitted: ploppable-llama; model claude-opus-5-5
