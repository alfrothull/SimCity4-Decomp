#include "GZDrawSoftRender.h"

#pragma code_seg(".text$00846CD0")
void FUN_00846cd0_00846CD0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        r += 2;
        unsigned short *d = (unsigned short *)(ds.stride * y + ds.bits) + x;
        int c = b - a;
        if (c) {
            unsigned short *s = (unsigned short *)(ss.stride * y + ss.bits) + x;
            do {
                unsigned v = *s;
                unsigned g = (v & 0xf0) << 3;
                unsigned rb = ((v & 0xf00) << 3) + (v & 0xf);
                unsigned t = (((g >> 4) + g) & 0x7e0) + rb * 2;
                *d = (unsigned short)(((t >> 4) & 0x801) + t);
                ++d; ++s;
            } while (--c);
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
