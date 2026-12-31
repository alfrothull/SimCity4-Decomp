#include "GZDrawSoftRender.h"

#pragma code_seg(".text$0085E2C0")
void FUN_0085e2c0_0085E2C0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned y = a >> 16;
        unsigned x = a & 0xffff;
        unsigned *d = (unsigned *)(ds.stride * y + ds.bits) + x;
        unsigned u = (x + fl.u) % ss.width;
        unsigned v = (y + fl.v) % ss.height;
        unsigned char *row = (unsigned char *)(v * ss.stride + ss.bits);
        unsigned char *s = row + u;
        for (int c = b - a; c; --c) {
            if (fl.colorKey) *d = (*s << 24) + 0xffffff;
            ++d; ++s;
            if (++u >= ss.width) { u = 0; s = row; }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
