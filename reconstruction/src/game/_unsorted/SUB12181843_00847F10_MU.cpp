// nGZDrawSoftRender::cSpanRender4444::RenderAlphaGradient (class tables): alpha-blended Gouraud fill of 4444 spans.
#include "GZDrawSoftRender.h"

#pragma code_seg(".text$00847F10")
void __stdcall Fill_00847F10_00847F10(unsigned* spans, int n, cGZBufferSurfaceDesc* dst, nGZDrawSoftRender::cGradientInfo* g)
{
    int ib = g->bluePerX >> 4;
    int ig = g->greenPerX;
    int ir = g->redPerX << 4;
    int ia = g->alphaPerX * 0x88;
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst->bits + y * dst->stride) + x;
        unsigned b = (unsigned)(g->bluePerY * y + g->bluePerX * x + g->blue) >> 4;
        unsigned gg = g->greenPerY * y + g->greenPerX * x + g->green;
        unsigned r = (g->redPerY * y + g->redPerX * x + g->red) << 4;
        unsigned aa = (g->alphaPerY * y + g->alphaPerX * x + g->alpha) * 0x88;
        for (unsigned len = e - s; len; --len) {
            unsigned alpha = aa >> 27;
            unsigned v = *d;
            unsigned vrb = v & 0xf0f;
            unsigned vg = v & 0xf0;
            unsigned rb = ((((r & 0xf000000) + (b & 0xf0000)) >> 16) - vrb) * alpha + (vrb << 4) + 0x808;
            unsigned gr = (((gg >> 16) & 0xf0) - vg) * alpha + ((vg + 8) << 4);
            *d = (unsigned short)(((rb >> 4) | 0xf0f0) & ((gr >> 4) | 0xff0f));
            d++;
            b += ib;
            gg += ig;
            r += ir;
            aa += ia;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.5
