#include "GZDrawSoftRender.h"

#pragma code_seg(".text$0085DD40")
void G356_0085DD40_0085DD40(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, int, int, int, int, int, int, int flag)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned char *s = (unsigned char *)(ss.stride * y + ss.bits);
        r += 2;
        s += x;
        int c = b - a;
        if (c) do {
            if (flag) *d = (*s << 24) + 0xffffff;
            ++d; ++s;
        } while (--c);
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
