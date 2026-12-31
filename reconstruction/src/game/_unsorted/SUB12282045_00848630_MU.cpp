// Copies the pixel spans of a scaled ARGB4444 image into an ARGB4444 surface, multiplied by a colour.
#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"

// where the channels of a pixel format are

// ARGB4444 to ARGB8888: every channel is shifted up and its 4 bits are repeated below
inline unsigned Expand4444_00848630(unsigned c)
{
    const unsigned alphaMask = 0xfffff000;   // wider than the 4 bits of alpha, as in the binary
    const unsigned redMask = 0xf00;
    const unsigned greenMask = 0xf0;
    const unsigned blueMask = 0xf;
    const unsigned lowMask = 0xf0f0f0f;
    unsigned channels = ((((c & alphaMask) * 16 + (c & redMask)) * 16 + (c & greenMask)) * 16 + (c & blueMask)) * 16;
    return ((channels >> 4) & lowMask) + channels;
}

// moves every channel to its place in the target format and drops the low bits that do not fit
__forceinline void Unpack_00848630(cPixelChannels &p, unsigned c, const cPixelFormat &from, const cPixelFormat &to)
{
    p.a = ((c & from.aMask) >> (from.aShift + from.aBits - to.aBits)) << to.aShift;
    p.r = ((c & from.rMask) >> (from.rShift + from.rBits - to.rBits)) << to.rShift;
    p.g = ((c & from.gMask) >> (from.gShift + from.gBits - to.gBits)) << to.gShift;
    p.b = ((c & from.bMask) >> (from.bShift + from.bBits - to.bBits)) << to.bShift;
}

__forceinline unsigned Pack_00848630(const cPixelChannels &p, const cPixelFormat &to)
{
    return (p.a & to.aMask) + (p.r & to.rMask) + (p.g & to.gMask) + (p.b & to.bMask);
}

inline unsigned Convert8888To4444_00848630(unsigned c)
{
    const cPixelFormat argb8888(0xff000000, 0xff0000, 0xff00, 0xff, 24, 16, 8, 0, 8, 8, 8, 8);
    const cPixelFormat argb4444(0xf000, 0xf00, 0xf0, 0xf, 12, 8, 4, 0, 4, 4, 4, 4);
    cPixelChannels p;
    Unpack_00848630(p, c, argb8888, argb4444);
    return Pack_00848630(p, argb4444);
}

#pragma code_seg(".text$00848630")
void __cdecl FUN_00848630(const unsigned *spans, int count, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned spanStart = spans[0];
        unsigned spanEnd = spans[1];
        spans += 2;
        unsigned x = spanStart & 0xffff;
        unsigned y = spanStart >> 16;
        unsigned short *d = (unsigned short *)(dst.bits + y * dst.stride) + x;
        unsigned short *row = (unsigned short *)(src.bits + ((y * p.dv + p.v) >> 16) * src.stride);
        unsigned sx = x * p.du + p.u;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            unsigned v = row[sx >> 16];
            *d = (unsigned short)Convert8888To4444_00848630(MulColor(Expand4444_00848630(v), p.color));
            d++;
            sx += p.du;
        }
    } while (--count);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
