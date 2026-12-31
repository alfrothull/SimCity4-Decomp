#include "GZDrawSoftRender.h"

unsigned short Blend_83c490_0083EBE0(unsigned d, unsigned s, unsigned a);
#pragma code_seg(".text$0083EBE0")
void FUN_0083ebe0_0083EBE0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    unsigned al = fl.color >> 27;
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned short *d = (unsigned short *)(ds.stride * y + ds.bits) + x;
        int sp = ss.stride * y;
        r += 2;
        unsigned *s = (unsigned *)(sp + ss.bits) + x;
        int c = b - a;
        if (c) do {
            unsigned v = *s;
            if ((v & 0xffffff) != fl.colorKey) { unsigned dp = *d; *d = Blend_83c490_0083EBE0(dp, (((v & 0xf800f8) * 0x21) + ((v & 0xfc00) << 3)) >> 8, al); }
            ++d; ++s;
        } while (--c);
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
