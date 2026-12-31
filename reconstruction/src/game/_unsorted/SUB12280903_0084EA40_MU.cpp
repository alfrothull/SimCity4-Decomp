#include "GZDrawSoftRender.h"

unsigned short Blend_84bd40_0084EA40(unsigned d, unsigned s, unsigned a);
inline unsigned Conv_0084EA40(unsigned c) { cPixelChannels p; p.g = (c >> 3) & 0xf0; p.r = (c >> 4) & 0xf00; p.b = (c >> 1) & 0xf; return (p.r & 0xf00) + (p.g & 0xf0) + (p.b & 0xf) - 0x1000 | 0xffff0000; }
#pragma code_seg(".text$0084EA40")
void __cdecl FUN_0084EA40(const unsigned *spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    unsigned a = p.color >> 28;
    do {
        unsigned spanStart = spans[0];
        unsigned spanEnd = spans[1];
        spans += 2;
        unsigned x = spanStart & 0xffff;
        unsigned y = spanStart >> 16;
        char* srcRow = src.bits + y * src.stride;
        char* dstRow = dst.bits + y * dst.stride;
        unsigned short* d = (unsigned short*)dstRow + x;
        unsigned short* sp = (unsigned short*)srcRow + x;
        for (unsigned len = spanEnd - spanStart; len; --len) {
            unsigned v = *sp;
            if ((v & 0xffff) != p.colorKey) {
                unsigned dv = *d;
                *d = Blend_84bd40_0084EA40(dv, Conv_0084EA40(v), a);
            }
            d++;
            sp++;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: alfrothull; model Claude Opus 5.6
