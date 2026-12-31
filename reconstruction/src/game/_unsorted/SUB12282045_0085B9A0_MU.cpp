// Copies the pixel spans of an ARGB8888 image into a surface of the same format, multiplied by a colour; pixels whose colour is the key are left out.
#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"

// a source pixel as ARGB8888: here the source has that format already
inline unsigned Expand8888_0085B9A0(unsigned c)
{
    return c;
}

#pragma code_seg(".text$0085B9A0")
extern "C" void __cdecl FUN_0085B9A0(const unsigned *spans, int count, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned spanStart = spans[0];
        unsigned spanEnd = spans[1];
        spans += 2;
        unsigned x = spanStart & 0xffff;
        unsigned y = spanStart >> 16;
        unsigned *d = (unsigned *)(dst.bits + y * dst.stride) + x;
        unsigned *s = (unsigned *)(src.bits + y * src.stride) + x;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            unsigned v = *s;
            if ((v & 0xffffff) != p.colorKey) {
                unsigned c = Expand8888_0085B9A0(v);
                *d = MulColor(c, p.color);
            }
            d++;
            s++;
        }
    } while (--count);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
