// Fills spans of a 1-5-5-5 surface from a scaled 5-6-5 surface (16.16 source steps).
#include "GZDrawSoftRender.h"

// packed end points of a horizontal run: x in the low, y in the high half

struct Channels_00836F10
{
    unsigned red, green, blue;
};

// Channels of a 5-6-5 pixel at their 1-5-5-5 places
inline void Unpack565_00836F10(unsigned color, Channels_00836F10 &pixel)
{
    const unsigned shifted = color >> 1;
    pixel.red = shifted & 0x7c00;
    pixel.green = shifted & 0x3e0;
    pixel.blue = color;
}

// opaque 1-5-5-5 pixel
// codegen-only: red and green are masked a second time here; known only from the bytes
inline unsigned Pack1555_00836F10(Channels_00836F10 pixel)
{
    return (pixel.red & 0x7c00) + (pixel.green & 0x3e0) + (pixel.blue & 0x1f) + 0x8000;
}

inline unsigned Convert565To1555_00836F10(unsigned color)
{
    Channels_00836F10 pixel;
    Unpack565_00836F10(color, pixel);
    return Pack1555_00836F10(pixel);
}

inline char *GetRow_00836F10(cGZBufferSurfaceDesc surface, unsigned y)
{
    return surface.bits + surface.stride * y;
}

#pragma code_seg(".text$00836F10")
void __cdecl FUN_00836f10(const unsigned *spans, int spanCount, cGZBufferSurfaceDesc dstSurface, cGZBufferSurfaceDesc srcSurface, cSpanImageInfo params)
{
    do {
        const unsigned spanStart = spans[0];
        const unsigned spanEnd = spans[1];
        spans += 2;
        const unsigned x = spanStart & 0xffff;
        const unsigned y = spanStart >> 16;
        unsigned short *dst = (unsigned short *)GetRow_00836F10(dstSurface, y) + x;
        const unsigned srcY = (y * params.dv + params.v) >> 16;
        const unsigned short *srcRow = (const unsigned short *)GetRow_00836F10(srcSurface, srcY);
        unsigned column = x * params.du + params.u;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            const unsigned color = srcRow[column >> 16];
            *dst = (unsigned short)Convert565To1555_00836F10(color);
            ++dst;
            column += params.du;
        }
    } while (--spanCount);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
