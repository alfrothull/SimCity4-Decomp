#include "GZDrawSoftRender.h"

#define CONV unsigned v = *s; if ((v & 0x7fff) != key) { unsigned t = (-(int)((v >> 15) & 1) & 0xff000000) + ((((v & 0x7c00) * 8 + (v & 0x3e0)) * 8 + (v & 0x1f)) * 8); *d = ((t >> 5) & 0x70707) + t; }
#pragma code_seg(".text$00857510")
void FUN_00857510_00857510(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, int, int, int, int, int, int, unsigned key)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        int sp = ss.stride * y;
        r += 2;
        unsigned short *s = (unsigned short *)(sp + ss.bits) + x;
        int c = b - a;
        if (c) for (int i = c; i; --i) { CONV ++d; ++s; }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
