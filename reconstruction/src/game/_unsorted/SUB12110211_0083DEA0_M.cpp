// @place 0083DEA0 ?Fill_0083DEA0@@YGXPAIHPAUcGZBufferSurfaceDesc@@PAUcGradientInfo@nGZDrawSoftRender@@@Z
#include "GZDrawSoftRender.h"

void __stdcall Fill_0083DEA0(unsigned* spans, int n, cGZBufferSurfaceDesc* dst, nGZDrawSoftRender::cGradientInfo* g)
{
    int ib = g->bluePerX >> 3;
    int ig = g->greenPerX << 3;
    int ir = g->redPerX << 8;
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
        for (unsigned len = e - s; len; --len) {
            *d++ = (unsigned short)(((r & 0xf8000000) + (gg & 0x7e00000) + (b & 0x1f0000)) >> 16);
            b += ib;
            gg += ig;
            r += ir;
        }
    } while (--n);
}
// submitted: g3-a; model opus
