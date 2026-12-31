#include "GZDrawSoftRender.h"

#pragma code_seg(".text$00857100")
void FUN_00857100_00857100(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, unsigned ox, unsigned oy)
{
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned y = s >> 16;
        unsigned x = s & 0xffff;
        unsigned* d = (unsigned*)(dst.bits + dst.stride * y) + x;
        unsigned sx = (x + ox) % src.width;
        unsigned short* row = (unsigned short*)(src.bits + ((y + oy) % src.height) * src.stride);
        unsigned short* p = row + sx;
        int cnt = e - s;
        for (; cnt != 0; cnt--) {
                unsigned c = *p;
                unsigned v = (-(int)((c >> 15) & 1) & 0xff000000) +
                    ((c & 0x1f) + ((c & 0x3e0) + (c & 0x7c00) * 8) * 8) * 8;
                *d = (v >> 5 & 0x70707) + v;
                d++;
                p++;
                if (++sx >= src.width) { sx = 0; p = row; }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: l4-a; model claude-opus-5-5
