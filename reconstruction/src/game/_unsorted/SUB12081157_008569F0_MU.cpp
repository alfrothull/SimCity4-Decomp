#include "GZDrawSoftRender.h"

#define CONV unsigned v = *s; unsigned t = (-(int)((v >> 15) & 1) & 0xff000000) + ((((v & 0x7c00) * 8 + (v & 0x3e0)) * 8 + (v & 0x1f)) * 8); *d = ((t >> 5) & 0x70707) + t;
#pragma code_seg(".text$008569F0")
void FUN_008569f0_008569F0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss)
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
