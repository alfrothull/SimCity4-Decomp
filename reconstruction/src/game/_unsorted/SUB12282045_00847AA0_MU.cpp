// Copies the pixel spans of a scaled alpha-only (A8) image into an RGB565 surface; with a colour key.
// The alpha of the image is ignored and its colour is white, so every pixel gives the same colour.
// The key test does not depend on the pixel: key 0 skips every pixel, any other key copies every pixel.
#include "GZDrawSoftRender.h"

// an alpha-only pixel as ARGB8888, colour white
inline unsigned ExpandA8_00847AA0(unsigned alpha)
{
    return (alpha << 24) | 0xffffff;
}

// these copies ignore the alpha of the image
inline unsigned Opaque_00847AA0(unsigned c)
{
    return c | 0xff000000;
}

inline unsigned Pack565_00847AA0(unsigned c)
{
    const unsigned redBlueMask = 0xf800f8;
    const unsigned greenMask = 0xfc00;
    return ((c & redBlueMask) * 0x21 + (c & greenMask) * 8) >> 8;
}

#pragma code_seg(".text$00847AA0")
void __cdecl FUN_00847AA0(const unsigned *spans, int count, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned spanStart = spans[0];
        unsigned spanEnd = spans[1];
        spans += 2;
        unsigned x = spanStart & 0xffff;
        unsigned y = spanStart >> 16;
        unsigned short *d = (unsigned short *)(dst.bits + y * dst.stride) + x;
        unsigned char *row = (unsigned char *)(src.bits + ((y * p.dv + p.v) >> 16) * src.stride);
        unsigned sx = x * p.du + p.u;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            unsigned v = row[sx >> 16];
            if (p.colorKey != 0)   // A8 has no colour bits: key 0 skips every pixel, any other key none
                *d = (unsigned short)Pack565_00847AA0(Opaque_00847AA0(ExpandA8_00847AA0(v)));
            d++;
            sx += p.du;
        }
    } while (--count);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
