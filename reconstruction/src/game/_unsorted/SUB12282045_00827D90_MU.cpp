// Copies a rectangle of an RGB555 image into an RGB565 surface. The unused top bit of the image is ignored.
#include "GZDrawSoftRender.h"

// where the channels of a pixel format are

// moves every channel to its place in the target format
__forceinline void Unpack_00827D90(cPixelChannels &p, unsigned c, const cPixelFormat &from, const cPixelFormat &to)
{
    p.a = to.aMask;   // opaque, nothing if the target has no alpha
    p.r = ((c & from.rMask) >> (from.rShift + from.rBits - to.rBits)) << to.rShift;
    unsigned green = ((c & from.gMask) >> from.gShift) << (to.gShift + to.gBits - from.gBits);
    p.g = green + (green >> 5);   // the sixth bit repeats the top bit
    p.b = c;   // already in place, Pack masks it
}

__forceinline unsigned Pack_00827D90(cPixelChannels &p, const cPixelFormat &to)
{
    p.r = (p.r & to.rMask) + (p.g & to.gMask);
    p.r += p.b & to.bMask;
    return p.r + p.a;
}

inline unsigned Convert555To565_00827D90(unsigned c)
{
    const cPixelFormat rgb555(0, 0x7c00, 0x3e0, 0x1f, 0, 10, 5, 0, 0, 5, 5, 5);
    const cPixelFormat rgb565(0, 0xf800, 0x7e0, 0x1f, 0, 11, 5, 0, 0, 5, 6, 5);
    cPixelChannels p;
    Unpack_00827D90(p, c, rgb555, rgb565);
    return Pack_00827D90(p, rgb565);
}

#pragma code_seg(".text$00827D90")
void __cdecl FUN_00827D90(int width, int height, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    unsigned short *dstRow = (unsigned short *)dst.bits;
    unsigned short *srcRow = (unsigned short *)src.bits;
    do {
        unsigned short *d = dstRow;
        unsigned short *s = srcRow;
        int column = width;
        do {
            unsigned v = *s;
            *d = (unsigned short)Convert555To565_00827D90(v);
            d++;
            s++;
        } while (--column);
        dstRow = (unsigned short *)((char *)dstRow + dst.stride);
        srcRow = (unsigned short *)((char *)srcRow + src.stride);
    } while (--height);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
