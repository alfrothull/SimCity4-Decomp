// Copies the pixel spans of a scaled RGB555 image into an RGB565 surface.
#include "GZDrawSoftRender.h"

// packed end points of a horizontal run: x in the low, y in the high half

// the position in the image and the steps per pixel are 16.16 fixed point

struct Channels_00840D50
{
    unsigned red, green, blue;
};

inline void Unpack555To565_00840D50(unsigned color, Channels_00840D50 &pixel)
{
    pixel.red = (color & 0x7c00) << 1;
    const unsigned green = (color & 0x3e0) << 1; // the sixth bit repeats the top bit
    pixel.green = green + (green >> 5);
    pixel.blue = color; // already in place, the pack step masks it
}

// the mask of green drops the low bits of its shifted copy
// codegen-only: the channels by value, red masked once more; known only from the bytes
inline unsigned Pack565_00840D50(Channels_00840D50 pixel)
{
    return (pixel.red & 0xf800) + (pixel.green & 0x7e0) + (pixel.blue & 0x1f);
}

inline unsigned Convert555To565_00840D50(unsigned color)
{
    Channels_00840D50 pixel;
    Unpack555To565_00840D50(color, pixel);
    return Pack565_00840D50(pixel);
}

// codegen-only: the surface by value; known only from the bytes
inline char *GetRow_00840D50(cGZBufferSurfaceDesc surface, unsigned y)
{
    return surface.bits + surface.stride * y;
}

#pragma code_seg(".text$00840D50")
void __cdecl FUN_00840D50(const unsigned *spans, int spanCount, cGZBufferSurfaceDesc dstSurface, cGZBufferSurfaceDesc srcSurface, cSpanImageInfo params)
{
    do {
        const unsigned spanStart = spans[0];
        const unsigned spanEnd = spans[1];
        spans += 2;
        const unsigned x = spanStart & 0xffff;
        const unsigned y = spanStart >> 16;
        unsigned short *dst = (unsigned short *)GetRow_00840D50(dstSurface, y) + x;
        const unsigned short *srcRow = (const unsigned short *)GetRow_00840D50(srcSurface, (y * params.dv + params.v) >> 16);
        unsigned column = x * params.du + params.u;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            const unsigned color = srcRow[column >> 16];
            *dst = (unsigned short)Convert555To565_00840D50(color);
            ++dst;
            column += params.du;
        }
    } while (--spanCount);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
