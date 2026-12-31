#include "GZDrawSoftRender.h"

#pragma code_seg(".text$00864420")
void F864420_00864420(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, int, int, int, int, int, int, int flag)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned char *d = (unsigned char *)(ds.stride * y + ds.bits);
        r += 2;
        d += x;
        int c = b - a;
        if (c) {
            unsigned char *s = (unsigned char *)(ss.stride * y + ss.bits) + x;
            do {
                if (flag) *d = *s;
                ++d; ++s;
            } while (--c);
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
