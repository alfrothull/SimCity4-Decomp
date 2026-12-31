// Copies a rectangle of an RGB555 image into an RGB565 surface; pixels of the key colour are skipped.
#include "GZDrawSoftRender.h"

struct Channels_00827E30
{
    unsigned red, green, blue;
};

// codegen-only: the target masks in a struct with a constructor, passed by value; known only from the bytes
struct ChannelMasks_00827E30
{
    unsigned red, green, blue;

    ChannelMasks_00827E30(unsigned redMask, unsigned greenMask, unsigned blueMask)
        : red(redMask), green(greenMask), blue(blueMask) {}
};

inline void Unpack555To565_00827E30(unsigned color, Channels_00827E30 &pixel)
{
    pixel.red = (color & 0x7c00) << 1;
    const unsigned green = (color & 0x3e0) << 1; // the sixth bit repeats the top bit
    pixel.green = green + (green >> 5);
    pixel.blue = color; // already in place, the pack step masks it
}

// the mask of green drops the low bits of its shifted copy
// codegen-only: the channels by value, red masked once more; known only from the bytes
inline unsigned Pack565_00827E30(Channels_00827E30 pixel, ChannelMasks_00827E30 masks)
{
    return (pixel.red & masks.red) + (pixel.green & masks.green) + (pixel.blue & masks.blue);
}

inline unsigned Convert555To565_00827E30(unsigned color)
{
    const ChannelMasks_00827E30 masks(0xf800, 0x7e0, 0x1f);
    Channels_00827E30 pixel;
    Unpack555To565_00827E30(color, pixel);
    return Pack565_00827E30(pixel, masks);
}

// codegen-only: the key test as a function of its own; known only from the bytes
inline bool IsKeyColor_00827E30(unsigned color, unsigned colorKey)
{
    return (color & 0x7fff) == colorKey;
}

#pragma code_seg(".text$00827E30")
void __cdecl FUN_00827E30(int width, int height, cGZBufferSurfaceDesc dstSurface, cGZBufferSurfaceDesc srcSurface, cSpanImageInfo params)
{
    char *dstRow = dstSurface.bits;
    const char *srcRow = srcSurface.bits;
    do {
        unsigned short *dst = (unsigned short *)dstRow;
        const unsigned short *src = (const unsigned short *)srcRow;
        int count = width;
        do {
            const unsigned color = *src;
            if (!IsKeyColor_00827E30(color, params.colorKey)) {
                *dst = (unsigned short)Convert555To565_00827E30(color);
            }
            ++dst;
            ++src;
        } while (--count);
        dstRow += dstSurface.stride;
        srcRow += srcSurface.stride;
    } while (--height);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
