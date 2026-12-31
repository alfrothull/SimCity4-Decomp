#include "GZDrawSoftRender.h"

#pragma code_seg(".text$0083E070")
void __stdcall Fill_0083E070_0083E070(unsigned* spans, int n, cGZBufferSurfaceDesc* dst, nGZDrawSoftRender::cGradientInfo* g)
{
    int ib = g->bluePerX >> 3;
    int ig = g->greenPerX << 3;
    int ir = g->redPerX << 8;
    int ia = g->alphaPerX * 0x84;
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst->bits + y * dst->stride) + x;
        unsigned b = (unsigned)(g->bluePerY * y + g->bluePerX * x + g->blue) >> 3;
        unsigned gg = (g->greenPerY * y + g->greenPerX * x + g->green) << 3;
        unsigned r = (g->redPerY * y + g->redPerX * x + g->red) << 8;
        unsigned aa = (g->alphaPerY * y + g->alphaPerX * x + g->alpha) * 0x84;
        for (unsigned len = e - s; len; --len) {
            unsigned al = aa >> 26;
            unsigned v = *d;
            unsigned rb = ((((r & 0xf8000000) + (b & 0x1f0000)) >> 16) - (v & 0xf81f)) * al + ((v & 0xf81f) << 5) + 0x8010;
            unsigned gr = (((gg >> 16) & 0x7e0) - (v & 0x7e0)) * al + (((v & 0x7e0) + 0x10) << 5);
            *d = (unsigned short)(((rb >> 5) | 0x7e0) & ((gr >> 5) | 0xf81f));
            d++;
            b += ib;
            gg += ig;
            r += ir;
            aa += ia;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
