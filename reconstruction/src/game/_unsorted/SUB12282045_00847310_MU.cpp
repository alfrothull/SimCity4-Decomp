// Copies the pixel spans of an ARGB4444 image into an RGB565 surface, multiplied by a colour; pixels of the key colour are skipped,
// the alpha of the source is ignored.
#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"

inline unsigned Expand4444_00847310(unsigned c)
{
    const unsigned redMask = 0xf00;
    const unsigned greenMask = 0xf0;
    const unsigned blueMask = 0xf;
    const unsigned opaque = 0xff000;                    // full alpha, before the shifts
    unsigned channels = ((((c & redMask) + opaque) * 16 + (c & greenMask)) * 16 + (c & blueMask)) * 16;
    unsigned lowBits = (channels >> 4) & 0xf0f0f;       // the 4 bits of each channel again below themselves
    return lowBits + channels;
}

inline unsigned Pack565_00847310(unsigned c)
{
    const unsigned redBlueMask = 0xf800f8;
    const unsigned greenMask = 0xfc00;
    return ((c & redBlueMask) * 0x21 + (c & greenMask) * 8) >> 8;
}

#pragma code_seg(".text$00847310")
void __cdecl FUN_00847310(const unsigned *spans, int count, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned spanStart = spans[0];
        unsigned spanEnd = spans[1];
        spans += 2;
        unsigned x = spanStart & 0xffff;
        unsigned y = spanStart >> 16;
        unsigned short *d = (unsigned short *)(dst.bits + y * dst.stride) + x;
        unsigned short *s = (unsigned short *)(src.bits + y * src.stride) + x;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            unsigned v = *s;
            if ((v & 0xfff) != p.colorKey)
                *d = (unsigned short)Pack565_00847310(MulColor(Expand4444_00847310(v), p.color));
            d++;
            s++;
        }
    } while (--count);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
