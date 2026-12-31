// Copies a rectangle of an RGB565 image into an RGB555 surface. The unused top bit is set.
#include "GZDrawSoftRender.h"

struct Channels_008279B0 { unsigned b, r, g; };   // the channels of one pixel, at their place in the target format

// moves every channel to its place in the target format
__forceinline void Unpack_008279B0(Channels_008279B0 &p, unsigned c, const cPixelFormat &to)
{
    unsigned half = c >> 1;   // red and green lie one bit lower in the target, green loses its lowest bit
    p.r = half & to.rMask;
    p.g = half & to.gMask;
    p.b = c;   // already in place, Pack masks it
}

__forceinline unsigned Pack_008279B0(Channels_008279B0 &p, const cPixelFormat &to)
{
    p.r = (p.r & 0xfc00) + (p.g & to.gMask);   // the red mask includes the unused top bit, as in the other copies into RGB555 (00827A30, 00827C50, 00827CE0)
    p.r += p.b & to.bMask;
    return p.r | to.aMask;
}

inline unsigned Convert565To555_008279B0(unsigned c)
{
    const cPixelFormat rgb555(0x8000, 0x7c00, 0x3e0, 0x1f, 15, 10, 5, 0, 1, 5, 5, 5);
    Channels_008279B0 p;
    Unpack_008279B0(p, c, rgb555);
    return Pack_008279B0(p, rgb555);
}

#pragma code_seg(".text$008279B0")
void __cdecl FUN_008279B0(int width, int height, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    unsigned short *dstRow = (unsigned short *)dst.bits;
    unsigned short *srcRow = (unsigned short *)src.bits;
    do {
        unsigned short *d = dstRow;
        unsigned short *s = srcRow;
        int column = width;
        do {
            unsigned v = *s;
            *d = (unsigned short)Convert565To555_008279B0(v);
            d++;
            s++;
        } while (--column);
        dstRow = (unsigned short *)((char *)dstRow + dst.stride);
        srcRow = (unsigned short *)((char *)srcRow + src.stride);
    } while (--height);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
