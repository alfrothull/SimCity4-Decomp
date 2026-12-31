// @place 00855040 ?Fill_00855040@@YGXPAIHPAUcGZBufferSurfaceDesc@@PAUcGradientInfo@nGZDrawSoftRender@@@Z
#include "GZDrawSoftRender.h"

void __stdcall Fill_00855040(unsigned* spans, int n, cGZBufferSurfaceDesc* dst, nGZDrawSoftRender::cGradientInfo* g)
{
    int ib = g->bluePerX;
    int ig = g->greenPerX;
    int ir = g->redPerX;
    int ia = g->alphaPerX;
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned* d = (unsigned*)(dst->bits + y * dst->stride) + x;
        unsigned b = g->bluePerY * y + g->bluePerX * x + g->blue;
        unsigned gg = g->greenPerY * y + g->greenPerX * x + g->green;
        unsigned r = (g->redPerY * y + g->redPerX * x + g->red) + 0xff000000;
        unsigned a = g->alphaPerY * y + g->alphaPerX * x + g->alpha;
        for (unsigned len = e - s; len; --len) {
            unsigned c = ((b >> 16) & 0xff) + ((gg >> 8) & 0xff00) + (r & 0xffff0000);
            unsigned al = a >> 16;
            unsigned v = *d;
            unsigned rb = v & 0xff00ff;
            unsigned dg = v & 0xff00;
            unsigned rb2 = (((c & 0xff00ff) - rb) * al + 0x800080 >> 8) + rb;
            unsigned g2 = (((c & 0xff00) - dg) >> 8) * al + dg + 0x80;
            *d++ = (rb2 | 0xff00ff00) & (g2 | 0xffff00ff);
            b += ib;
            gg += ig;
            r += ir;
            a += ia;
        }
    } while (--n);
}
// submitted: g3-a; model opus
