#include "GZDrawSoftRender.h"

#pragma code_seg(".text$00858CA0")
void FUN_00858ca0_00858CA0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits);
        unsigned short *s = (unsigned short *)(ss.stride * y + ss.bits);
        r += 2;
        d += x; s += x;
        int c = b - a;
        if (c) do {
            unsigned v = *s;
            if ((v & 0x7fff) != fl.colorKey) {
                unsigned t = ((((v & 0x7c00) * 8 + (v & 0x3e0)) * 8 + (v & 0x1f)) * 8) + 0xff000000;
                *d = ((t >> 5) & 0x70707) + t;
            }
            ++d; ++s;
        } while (--c);
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
