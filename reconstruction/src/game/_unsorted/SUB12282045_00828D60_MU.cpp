// Copies a rectangle of an ARGB8888 image into an ARGB4444 surface.
#include "GZDrawSoftRender.h"

// where the channels of a pixel format are

// moves every channel to its place in the target format and drops the low bits that do not fit
__forceinline void Unpack_00828D60(cPixelChannels &p, unsigned c, const cPixelFormat &from, const cPixelFormat &to)
{
    p.a = ((c & from.aMask) >> (from.aShift + from.aBits - to.aBits)) << to.aShift;
    p.r = ((c & from.rMask) >> (from.rShift + from.rBits - to.rBits)) << to.rShift;
    p.g = ((c & from.gMask) >> (from.gShift + from.gBits - to.gBits)) << to.gShift;
    p.b = ((c & from.bMask) >> (from.bShift + from.bBits - to.bBits)) << to.bShift;
}

__forceinline unsigned Pack_00828D60(cPixelChannels &p, const cPixelFormat &to)
{
    p.r = (p.r & to.rMask) + (p.g & to.gMask) + (p.b & to.bMask);
    p.a &= to.aMask;
    return p.r + p.a;
}

inline unsigned Convert8888To4444_00828D60(unsigned c)
{
    const cPixelFormat argb8888(0xff000000, 0xff0000, 0xff00, 0xff, 24, 16, 8, 0, 8, 8, 8, 8);
    const cPixelFormat argb4444(0xf000, 0xf00, 0xf0, 0xf, 12, 8, 4, 0, 4, 4, 4, 4);
    cPixelChannels p;
    Unpack_00828D60(p, c, argb8888, argb4444);
    return Pack_00828D60(p, argb4444);
}

#pragma code_seg(".text$00828D60")
void __cdecl FUN_00828D60(int width, int height, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    unsigned short *dstRow = (unsigned short *)dst.bits;
    unsigned *srcRow = (unsigned *)src.bits;
    do {
        unsigned short *d = dstRow;
        unsigned *s = srcRow;
        int column = width;
        do {
            unsigned v = *s;
            *d = (unsigned short)Convert8888To4444_00828D60(v);
            d++;
            s++;
        } while (--column);
        dstRow = (unsigned short *)((char *)dstRow + dst.stride);
        srcRow = (unsigned *)((char *)srcRow + src.stride);
    } while (--height);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
