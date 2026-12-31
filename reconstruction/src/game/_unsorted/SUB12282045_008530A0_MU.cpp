// Copies the pixel spans of a tiled RGB888 (32 bits per pixel) image into an ARGB4444 surface, multiplied by a colour; pixels of the key colour are skipped.
// The image has no alpha, so it counts as opaque.
#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"

inline unsigned Expand888_008530A0(unsigned c)
{
    const unsigned opaque = 0xff000000;
    const unsigned colorMask = 0xffffff;
    return (c & colorMask) + opaque;
}

// moves every channel to its place in the target format and drops the low bits that do not fit
__forceinline void Unpack_008530A0(cPixelChannels &p, unsigned c, const cPixelFormat &from, const cPixelFormat &to)
{
    p.a = ((c & from.aMask) >> (from.aShift + from.aBits - to.aBits)) << to.aShift;
    p.r = ((c & from.rMask) >> (from.rShift + from.rBits - to.rBits)) << to.rShift;
    p.g = ((c & from.gMask) >> (from.gShift + from.gBits - to.gBits)) << to.gShift;
    p.b = ((c & from.bMask) >> (from.bShift + from.bBits - to.bBits)) << to.bShift;
}

inline unsigned Pack_008530A0(const cPixelChannels &p, const cPixelFormat &to)
{
    return (p.a & to.aMask) + (p.r & to.rMask) + (p.g & to.gMask) + (p.b & to.bMask);
}

inline unsigned Convert8888To4444_008530A0(unsigned c)
{
    const cPixelFormat argb8888(0xff000000, 0xff0000, 0xff00, 0xff, 24, 16, 8, 0, 8, 8, 8, 8);
    const cPixelFormat argb4444(0xf000, 0xf00, 0xf0, 0xf, 12, 8, 4, 0, 4, 4, 4, 4);
    cPixelChannels p;
    Unpack_008530A0(p, c, argb8888, argb4444);
    return Pack_008530A0(p, argb4444);
}

#pragma code_seg(".text$008530A0")
void __cdecl FUN_008530A0(const unsigned *spans, int count, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned spanStart = spans[0];
        unsigned spanEnd = spans[1];
        spans += 2;
        unsigned x = spanStart & 0xffff;
        unsigned y = spanStart >> 16;
        unsigned short *d = (unsigned short *)(dst.bits + y * dst.stride) + x;
        unsigned sx = (x + p.u) % src.width;
        unsigned *row = (unsigned *)(src.bits + (y + p.v) % src.height * src.stride);
        unsigned *s = row + sx;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            unsigned v = *s;
            if ((v & 0xffffff) != p.colorKey) {   // the unused top byte does not count
                *d = (unsigned short)Convert8888To4444_008530A0(MulColor(Expand888_008530A0(v), p.color));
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
