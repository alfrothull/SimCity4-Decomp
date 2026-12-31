// Fills spans of a 1-5-5-5 surface with a 5-6-5 surface that repeats in both directions; pixels of the key color are skipped.
#include "GZDrawSoftRender.h"

// packed end points of a horizontal run: x in the low, y in the high half

struct Channels_008383C0
{
    unsigned red, green, blue;
};

// Channels of a 5-6-5 pixel at their 1-5-5-5 places
inline void Unpack565_008383C0(unsigned color, Channels_008383C0 &pixel)
{
    const unsigned shifted = color >> 1;
    pixel.red = shifted & 0x7c00;
    pixel.green = shifted & 0x3e0;
    pixel.blue = color;
}

// opaque 1-5-5-5 pixel
// codegen-only: red and green are masked a second time here; known only from the bytes
inline unsigned Pack1555_008383C0(Channels_008383C0 pixel)
{
    return (pixel.red & 0x7c00) + (pixel.green & 0x3e0) + (pixel.blue & 0x1f) + 0x8000;
}

inline unsigned Convert565To1555_008383C0(unsigned color)
{
    Channels_008383C0 pixel;
    Unpack565_008383C0(color, pixel);
    return Pack1555_008383C0(pixel);
}

inline char *GetRow_008383C0(cGZBufferSurfaceDesc surface, unsigned y)
{
    return surface.bits + surface.stride * y;
}

#pragma code_seg(".text$008383C0")
void __cdecl FUN_008383C0(const unsigned *spans, int spanCount, cGZBufferSurfaceDesc dstSurface, cGZBufferSurfaceDesc srcSurface, cSpanImageInfo params)
{
    do {
        const unsigned spanStart = spans[0];
        const unsigned spanEnd = spans[1];
        spans += 2;
        const unsigned x = spanStart & 0xffff;
        const unsigned y = spanStart >> 16;
        unsigned short *dst = (unsigned short *)GetRow_008383C0(dstSurface, y) + x;
        unsigned column = (x + params.u) % srcSurface.width;
        const unsigned srcY = (y + params.v) % srcSurface.height;
        const unsigned short *srcRow = (const unsigned short *)GetRow_008383C0(srcSurface, srcY);
        const unsigned short *src = srcRow + column;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            const unsigned color = *src;
            // codegen-only: the mask on a 16-bit value; known only from the bytes
            if ((color & 0xffff) != params.colorKey) {
                *dst = (unsigned short)Convert565To1555_008383C0(color);
            }
            ++dst;
            ++src;
            if (++column >= srcSurface.width) {
                column = 0;
                src = srcRow;
            }
        }
    } while (--spanCount);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
