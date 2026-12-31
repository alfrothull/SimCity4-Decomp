// Fills pixel spans of an RGB565 surface with an RGB555 image that repeats in both directions.
#include "GZDrawSoftRender.h"

// packed end points of a horizontal run: x in the low, y in the high half

struct Channels_00841200
{
    unsigned red, green, blue;
};

inline void Unpack555To565_00841200(unsigned color, Channels_00841200 &pixel)
{
    pixel.red = (color & 0x7c00) << 1;
    const unsigned green = (color & 0x3e0) << 1; // the sixth bit repeats the top bit
    pixel.green = green + (green >> 5);
    pixel.blue = color; // already in place, the pack step masks it
}

// the mask of green drops the low bits of its shifted copy
// codegen-only: the channels by value, red masked once more; known only from the bytes
inline unsigned Pack565_00841200(Channels_00841200 pixel)
{
    return (pixel.red & 0xf800) + (pixel.green & 0x7e0) + (pixel.blue & 0x1f);
}

inline unsigned Convert555To565_00841200(unsigned color)
{
    Channels_00841200 pixel;
    Unpack555To565_00841200(color, pixel);
    return Pack565_00841200(pixel);
}

// codegen-only: the surface by value; known only from the bytes
inline char *GetRow_00841200(cGZBufferSurfaceDesc surface, unsigned y)
{
    return surface.bits + surface.stride * y;
}

#pragma code_seg(".text$00841200")
void __cdecl FUN_00841200(const unsigned *spans, int spanCount, cGZBufferSurfaceDesc dstSurface, cGZBufferSurfaceDesc srcSurface, cSpanImageInfo params)
{
    do {
        const unsigned spanStart = spans[0];
        const unsigned spanEnd = spans[1];
        spans += 2;
        const unsigned x = spanStart & 0xffff;
        const unsigned y = spanStart >> 16;
        unsigned short *dst = (unsigned short *)GetRow_00841200(dstSurface, y) + x;
        unsigned column = (x + params.u) % srcSurface.width;
        const unsigned srcY = (y + params.v) % srcSurface.height;
        const unsigned short *srcRow = (const unsigned short *)GetRow_00841200(srcSurface, srcY);
        const unsigned short *src = srcRow + column;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            const unsigned color = *src;
            *dst = (unsigned short)Convert555To565_00841200(color);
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
