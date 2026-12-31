// Fills spans of a 1-5-5-5 surface with a 5-6-5 surface that repeats in both directions.
#include "GZDrawSoftRender.h"

// packed end points of a horizontal run: x in the low, y in the high half

struct Channels_00837440
{
    unsigned red, green, blue;
};

// Channels of a 5-6-5 pixel at their 1-5-5-5 places
inline void Unpack565_00837440(unsigned color, Channels_00837440 &pixel)
{
    const unsigned shifted = color >> 1;
    pixel.red = shifted & 0x7c00;
    pixel.green = shifted & 0x3e0;
    pixel.blue = color;
}

// opaque 1-5-5-5 pixel
// codegen-only: red and green are masked a second time here; known only from the bytes
inline unsigned Pack1555_00837440(Channels_00837440 pixel)
{
    return (pixel.red & 0x7c00) + (pixel.green & 0x3e0) + (pixel.blue & 0x1f) + 0x8000;
}

inline unsigned Convert565To1555_00837440(unsigned color)
{
    Channels_00837440 pixel;
    Unpack565_00837440(color, pixel);
    return Pack1555_00837440(pixel);
}

inline char *GetRow_00837440(cGZBufferSurfaceDesc surface, unsigned y)
{
    return surface.bits + surface.stride * y;
}

#pragma code_seg(".text$00837440")
void __cdecl FUN_00837440(const unsigned *spans, int spanCount, cGZBufferSurfaceDesc dstSurface, cGZBufferSurfaceDesc srcSurface, cSpanImageInfo params)
{
    do {
        const unsigned spanStart = spans[0];
        const unsigned spanEnd = spans[1];
        spans += 2;
        const unsigned x = spanStart & 0xffff;
        const unsigned y = spanStart >> 16;
        unsigned short *dst = (unsigned short *)GetRow_00837440(dstSurface, y) + x;
        unsigned column = (x + params.u) % srcSurface.width;
        const unsigned srcY = (y + params.v) % srcSurface.height;
        const unsigned short *srcRow = (const unsigned short *)GetRow_00837440(srcSurface, srcY);
        const unsigned short *src = srcRow + column;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            const unsigned color = *src;
            *dst = (unsigned short)Convert565To1555_00837440(color);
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
