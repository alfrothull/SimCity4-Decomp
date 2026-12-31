// @place 00854E60 ?Fill_00854E60@@YGXPAIHPAUcGZBufferSurfaceDesc@@PAUcGradientInfo@nGZDrawSoftRender@@@Z
#include "GZDrawSoftRender.h"

void __stdcall Fill_00854E60(unsigned* spans, int n, cGZBufferSurfaceDesc* dst, nGZDrawSoftRender::cGradientInfo* g)
{
    int ib = g->bluePerX;
    int ig = g->greenPerX;
    int ir = g->redPerX;
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned* d = (unsigned*)(dst->bits + y * dst->stride) + x;
        unsigned b = g->bluePerY * y + g->bluePerX * x + g->blue;
        unsigned gg = g->greenPerY * y + g->greenPerX * x + g->green;
        unsigned r = (g->redPerY * y + g->redPerX * x + g->red) | 0xff000000;
        for (unsigned len = e - s; len; --len) {
            *d++ = ((b >> 16) & 0xff) + ((gg >> 8) & 0xff00) + (r & 0xffff0000);
            b += ib;
            gg += ig;
            r += ir;
        }
    } while (--n);
}
// submitted: g3-a; model opus
