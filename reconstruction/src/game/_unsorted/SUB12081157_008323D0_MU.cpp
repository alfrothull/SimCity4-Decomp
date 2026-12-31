#include "GZDrawSoftRender.h"

#pragma code_seg(".text$008323D0")
void FUN_008323d0_008323D0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, int, int, int, int, int, int, unsigned key)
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
            for (int i = c; i; --i) {
                unsigned v = *s;
                if ((v & 0xfff) != key) {
                    unsigned t = ((((v & 0xf00) * 2 + (v & 0xf0)) * 2 + (v & 0xf)) * 2) + (v & 0x8000);
                    *d = (unsigned short)(((t >> 4) & 0x421) + t);
                }
                ++d; ++s;
            }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
