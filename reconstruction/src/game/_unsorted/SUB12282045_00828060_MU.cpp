// Copies a rectangle of an RGB888 image (32 bits per pixel, top byte unused) into an RGB565 surface.
#include "GZDrawSoftRender.h"

struct Channels_00828060 { unsigned r, g, b; };   // the channels of one pixel, at their place in the target format

// moves every channel to its place in the target format and drops the low bits that do not fit
__forceinline void Unpack_00828060(Channels_00828060 &p, unsigned c, const cPixelFormat &from, const cPixelFormat &to)
{
    p.r = ((c & from.rMask) >> (from.rShift + from.rBits - to.rBits)) << to.rShift;
    p.g = ((c & from.gMask) >> (from.gShift + from.gBits - to.gBits)) << to.gShift;
    p.b = ((c & from.bMask) >> (from.bShift + from.bBits - to.bBits)) << to.bShift;
}

__forceinline unsigned Pack_00828060(const Channels_00828060 &p, const cPixelFormat &to)
{
    return (p.r & to.rMask) + (p.g & to.gMask) + (p.b & to.bMask);
}

inline unsigned Convert888To565_00828060(unsigned c)
{
    const cPixelFormat rgb888(0, 0xff0000, 0xff00, 0xff, 0, 16, 8, 0, 0, 8, 8, 8);
    const cPixelFormat rgb565(0, 0xf800, 0x7e0, 0x1f, 0, 11, 5, 0, 0, 5, 6, 5);
    Channels_00828060 p;
    Unpack_00828060(p, c, rgb888, rgb565);
    return Pack_00828060(p, rgb565);
}

#pragma code_seg(".text$00828060")
void __cdecl FUN_00828060(int width, int height, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    unsigned short *dstRow = (unsigned short *)dst.bits;
    unsigned *srcRow = (unsigned *)src.bits;
    do {
        unsigned short *d = dstRow;
        unsigned *s = srcRow;
        int column = width;
        do {
            unsigned v = *s;
            *d = (unsigned short)Convert888To565_00828060(v);
            d++;
            s++;
        } while (--column);
        dstRow = (unsigned short *)((char *)dstRow + dst.stride);
        srcRow = (unsigned *)((char *)srcRow + src.stride);
    } while (--height);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
