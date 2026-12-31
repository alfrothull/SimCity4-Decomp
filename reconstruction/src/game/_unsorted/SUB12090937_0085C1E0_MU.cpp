#include "GZDrawSoftRender.h"

#pragma code_seg(".text$0085C1E0")
void FUN_0085c1e0_0085C1E0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        r += 2;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        int c = b - a;
        if (c) {
            unsigned *s = (unsigned *)(ss.stride * y + ss.bits) + x;
            for (int i = c; i; --i) {
                *d = (*s & 0xffffff) + 0xff000000;
                ++d; ++s;
            }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
