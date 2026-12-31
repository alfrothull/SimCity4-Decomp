#include "GZDrawSoftRender.h"

__forceinline void Unpack_00839790_00839790(cPixelChannels &p, unsigned c) { p.a = (c >> 16) & 0x8000; p.r = (c >> 9) & 0x7c00; p.g = (c >> 6) & 0x3e0; p.b = (c >> 3) & 0x1f; }
inline unsigned Conv_00839790_00839790(unsigned c) { cPixelChannels p; Unpack_00839790_00839790(p, c); p.g &= 0x3e0; p.g += p.b & 0x1f; p.g += p.a & 0x8000; p.g += p.r & 0x7c00; return p.g; }

#pragma code_seg(".text$00839790")
#define BODY if ((*sp & 0xffffff) != p.colorKey) *d = (unsigned short)Conv_00839790_00839790(*sp);
void __cdecl FUN_00839790_00839790(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff; unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned* sp = (unsigned*)(src.bits + y * src.stride) + x;
        for (unsigned len = e - s; len; --len) {
            BODY
            d++;
            sp++;
        }
    } while (--n);
}
#pragma code_seg()

// submitted: ploppable-llama; model claude-opus-5-5
