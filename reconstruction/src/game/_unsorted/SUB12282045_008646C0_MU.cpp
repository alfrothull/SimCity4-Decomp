// Fills the pixel spans of an alpha-only (A8) surface from a scaled A8 image, with a colour key: the copy with a constant alpha.
// Every pixel becomes opaque, neither alpha is used. The image has no colour, so with the key 0 nothing is drawn, with any other
// key everything.
#include "GZDrawSoftRender.h"

// an alpha-only pixel as ARGB8888, colour white
inline unsigned ExpandA8_008646C0(unsigned alpha)
{
    return (alpha << 24) | 0xffffff;
}

// these copies ignore the alpha of the image
inline unsigned Opaque_008646C0(unsigned c)
{
    return c | 0xff000000;
}

// ARGB8888 to alpha only
inline unsigned PackA8_008646C0(unsigned c)
{
    return c >> 24;
}

#pragma code_seg(".text$008646C0")
void __cdecl FUN_008646C0(const unsigned *spans, int count, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned spanStart = spans[0];
        unsigned spanEnd = spans[1];
        spans += 2;
        unsigned x = spanStart & 0xffff;
        unsigned y = spanStart >> 16;
        unsigned char *d = (unsigned char *)(dst.bits + y * dst.stride) + x;
        unsigned sx = x * p.du + p.u;
        unsigned char *row = (unsigned char *)(src.bits + ((y * p.dv + p.v) >> 16) * src.stride);
        for (unsigned length = spanEnd - spanStart; length; --length) {
            unsigned v = row[sx >> 16];
            if (p.colorKey != 0)   // A8 has no colour bits: key 0 skips every pixel, any other key none
                *d = (unsigned char)PackA8_008646C0(Opaque_008646C0(ExpandA8_008646C0(v)));
            d++;
            sx += p.du;
        }
    } while (--count);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
