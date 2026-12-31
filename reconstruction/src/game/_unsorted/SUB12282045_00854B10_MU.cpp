// Copies the pixel spans of a tiled alpha-only (A8) image into an ARGB4444 surface, multiplied by a colour; with a colour key.
// The colour of the image is white.
// The key test does not depend on the pixel: key 0 skips every pixel, any other key copies every pixel.
#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"

// where the channels of a pixel format are

inline unsigned ExpandA8_00854B10(unsigned alpha)
{
    const unsigned white = 0xffffff;
    const unsigned alphaShift = 24;
    return (alpha << alphaShift) + white;
}

// moves every channel to its place in the target format and drops the low bits that do not fit
__forceinline void Unpack_00854B10(cPixelChannels &p, unsigned c, const cPixelFormat &from, const cPixelFormat &to)
{
    p.a = ((c & from.aMask) >> (from.aShift + from.aBits - to.aBits)) << to.aShift;
    p.r = ((c & from.rMask) >> (from.rShift + from.rBits - to.rBits)) << to.rShift;
    p.g = ((c & from.gMask) >> (from.gShift + from.gBits - to.gBits)) << to.gShift;
    p.b = ((c & from.bMask) >> (from.bShift + from.bBits - to.bBits)) << to.bShift;
}

__forceinline unsigned Pack_00854B10(const cPixelChannels &p, const cPixelFormat &to)
{
    return (p.a & to.aMask) + (p.r & to.rMask) + (p.g & to.gMask) + (p.b & to.bMask);
}

inline unsigned Convert8888To4444_00854B10(unsigned c)
{
    const cPixelFormat argb8888(0xff000000, 0xff0000, 0xff00, 0xff, 24, 16, 8, 0, 8, 8, 8, 8);
    const cPixelFormat argb4444(0xf000, 0xf00, 0xf0, 0xf, 12, 8, 4, 0, 4, 4, 4, 4);
    cPixelChannels p;
    Unpack_00854B10(p, c, argb8888, argb4444);
    return Pack_00854B10(p, argb4444);
}

#pragma code_seg(".text$00854B10")
void __cdecl FUN_00854B10(const unsigned *spans, int count, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned spanStart = spans[0];
        unsigned spanEnd = spans[1];
        spans += 2;
        unsigned x = spanStart & 0xffff;
        unsigned y = spanStart >> 16;
        unsigned short *d = (unsigned short *)(dst.bits + y * dst.stride) + x;
        unsigned sx = (x + p.u) % src.width;
        unsigned char *row = (unsigned char *)(src.bits + (y + p.v) % src.height * src.stride);
        unsigned char *s = row + sx;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            unsigned v = *s;
            if (p.colorKey != 0) {   // A8 has no colour bits: key 0 skips every pixel, any other key none
                *d = (unsigned short)Convert8888To4444_00854B10(MulColor(ExpandA8_00854B10(v), p.color));
            }
            d++;
            s++;
            if (++sx >= src.width) {
                sx = 0;
                s = row;
            }
        }
    } while (--count);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
