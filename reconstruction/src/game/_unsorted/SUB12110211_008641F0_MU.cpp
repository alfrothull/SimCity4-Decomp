#include "GZDrawSoftRender.h"

#pragma code_seg(".text$008641F0")
void FUN_008641F0_008641F0_008641F0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned y = a >> 16;
        unsigned x = a & 0xffff;
        unsigned char *d = (unsigned char *)(ds.stride * y + ds.bits) + x;
        unsigned u = (x + fl.u) % ss.width;
        unsigned v = (y + fl.v) % ss.height;
        unsigned char *row = (unsigned char *)(v * ss.stride + ss.bits);
        unsigned char *s = row + u;
        for (int c = b - a; c; --c) {
            *d = *s;
            ++d; ++s;
            if (++u >= ss.width) { u = 0; s = row; }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: c3-a; model opus
