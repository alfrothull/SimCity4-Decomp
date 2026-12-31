#include "GZDrawSoftRender.h"

inline unsigned Conv_008379A0_008379A0(unsigned c) { cPixelChannels p; unsigned t = c >> 1; p.r = t & 0x7c00; p.g = t & 0x3e0; p.b = c; p.g &= 0x3e0; p.g += p.r & 0x7c00; p.b &= 0x1f; return p.g + p.b + 0x8000; }

#define BODY { unsigned v = *s; if ((v & 0xffff) != key) *d = (unsigned short)Conv_008379A0_008379A0(v); }
#pragma code_seg(".text$008379A0")
void FUN_008379a0_008379A0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, int, int, int, int, int, int, unsigned key)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned short *d = (unsigned short *)(ds.stride * y + ds.bits) + x;
        unsigned short *s = (unsigned short *)(ss.stride * y + ss.bits) + x;
        for (int c = b - a; c; --c) {
            BODY
            ++d; ++s;
        }
    } while (--n);
}
#pragma code_seg()

// submitted: ploppable-llama; model claude-opus-5-5
