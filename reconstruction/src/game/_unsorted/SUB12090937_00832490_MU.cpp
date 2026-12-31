#include "GZDrawSoftRender.h"

unsigned short Blend_83c490_00832490(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$00832490")
void FUN_00832490_00832490(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    unsigned al = fl.color >> 27;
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
                if ((v & 0xfff) != fl.colorKey) {
                    unsigned dp = *d;
                    unsigned t = ((((v & 0xf00) * 2 + (v & 0xf0)) * 2 + (v & 0xf)) * 2) + (v & 0x8000);
                    *d = Blend_83c490_00832490(dp, (((t >> 4) & 0x421) + t) | 0xffff0000, al);
                }
                ++d; ++s;
            }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
