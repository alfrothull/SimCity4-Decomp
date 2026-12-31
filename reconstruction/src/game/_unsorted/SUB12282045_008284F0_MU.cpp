// Copies a rectangle of an RGB888 image (32 bits per pixel, top byte unused) into an ARGB1555 surface. Every pixel becomes opaque.
#include "GZDrawSoftRender.h"

struct Channels_008284F0 { unsigned r, g, b; };   // the channels of one pixel, at their place in the target format

// moves every channel to its place in the target format and drops the low bits that do not fit
__forceinline void Unpack_008284F0(Channels_008284F0 &p, unsigned c, const cPixelFormat &from, const cPixelFormat &to)
{
    p.r = ((c & from.rMask) >> (from.rShift + from.rBits - to.rBits)) << to.rShift;
    p.g = ((c & from.gMask) >> (from.gShift + from.gBits - to.gBits)) << to.gShift;
    p.b = ((c & from.bMask) >> (from.bShift + from.bBits - to.bBits)) << to.bShift;
}

__forceinline unsigned Pack_008284F0(const Channels_008284F0 &p, const cPixelFormat &to)
{
    return (p.r & to.rMask) + (p.g & to.gMask) + (p.b & to.bMask) + to.aMask;
}

inline unsigned Convert888To1555_008284F0(unsigned c)
{
    const cPixelFormat rgb888(0, 0xff0000, 0xff00, 0xff, 0, 16, 8, 0, 0, 8, 8, 8);
    const cPixelFormat argb1555(0x8000, 0x7c00, 0x3e0, 0x1f, 15, 10, 5, 0, 1, 5, 5, 5);
    Channels_008284F0 p;
    Unpack_008284F0(p, c, rgb888, argb1555);
    return Pack_008284F0(p, argb1555);
}

#pragma code_seg(".text$008284F0")
void __cdecl FUN_008284F0(int width, int height, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    unsigned short *dstRow = (unsigned short *)dst.bits;
    unsigned *srcRow = (unsigned *)src.bits;
    do {
        unsigned short *d = dstRow;
        unsigned *s = srcRow;
        int column = width;
        do {
            unsigned v = *s;
            *d = (unsigned short)Convert888To1555_008284F0(v);
            d++;
            s++;
        } while (--column);
        dstRow = (unsigned short *)((char *)dstRow + dst.stride);
        srcRow = (unsigned *)((char *)srcRow + src.stride);
    } while (--height);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
