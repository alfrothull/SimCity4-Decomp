// Copies the pixel spans of an alpha-only (A8) image into an RGB565 surface, blended with a constant alpha; with a colour key.
// The alpha of the image is ignored and its colour is white, so every pixel gives the same colour.
// The key test does not depend on the pixel: key 0 skips every pixel, any other key copies every pixel.
#include "GZDrawSoftRender.h"

unsigned FUN_00845450_00846670(unsigned d, unsigned s, int alpha);   // blends two RGB565 pixels, alpha 0 to 31

// an alpha-only pixel as ARGB8888, colour white
inline unsigned ExpandA8_00846670(unsigned alpha)
{
    return (alpha << 24) | 0xffffff;
}

// these copies ignore the alpha of the image
inline unsigned Opaque_00846670(unsigned c)
{
    return c | 0xff000000;
}

inline unsigned Pack565_00846670(unsigned c)
{
    const unsigned redBlueMask = 0xf800f8;
    const unsigned greenMask = 0xfc00;
    return ((c & redBlueMask) * 0x21 + (c & greenMask) * 8) >> 8 | 0xffff0000;   // the pixel is the low half; the high half is set and not used
}

#pragma code_seg(".text$00846670")
void __cdecl FUN_00846670(const unsigned *spans, int count, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    unsigned alpha = p.color >> 27;
    do {
        unsigned spanStart = spans[0];
        unsigned spanEnd = spans[1];
        spans += 2;
        unsigned x = spanStart & 0xffff;
        unsigned y = spanStart >> 16;
        unsigned short *d = (unsigned short *)(dst.bits + y * dst.stride) + x;
        unsigned char *s = (unsigned char *)(src.bits + y * src.stride) + x;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            unsigned v = *s;
            if (p.colorKey != 0) {   // A8 has no colour bits: key 0 skips every pixel, any other key none
                unsigned dv = *d;
                *d = (unsigned short)FUN_00845450_00846670(dv, Pack565_00846670(Opaque_00846670(ExpandA8_00846670(v))), alpha);
            }
            d++;
            s++;
        }
    } while (--count);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
