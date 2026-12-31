#include "GZDrawSoftRender.h"

#define BODY unsigned char *d = (unsigned char *)(dst->bits + y * dst->stride) + x; unsigned aa = g->alphaPerY * y + g->alphaPerX * x + g->alpha;
#pragma code_seg(".text$0085E6A0")
void __stdcall FillSpans_0085E6A0(const unsigned *spans, int n, cGZBufferSurfaceDesc *dst, nGZDrawSoftRender::cGradientInfo *g)
{
    int ia = g->alphaPerX;
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        BODY
        for (unsigned len = e - s; len; --len) {
            *d++ = (unsigned char)(aa >> 16);
            aa += ia;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
