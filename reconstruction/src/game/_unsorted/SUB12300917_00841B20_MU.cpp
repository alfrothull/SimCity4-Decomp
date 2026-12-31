// Copies the pixel spans of a scaled RGB555 image into an RGB565 surface;
// pixels of the key colour are skipped.
#include "GZDrawSoftRender.h"

// packed end points of a horizontal run: x in the low, y in the high half

struct Channels_00841B20
{
    unsigned red, green, blue;
};

inline void Unpack555To565_00841B20(unsigned color, Channels_00841B20 &pixel)
{
    pixel.red = (color & 0x7c00) << 1;
    const unsigned green = (color & 0x3e0) << 1;
    pixel.green = green + (green >> 5);
    pixel.blue = color;
}

// codegen-only: red is masked a second time here; known only from the bytes
inline unsigned Pack565_00841B20(Channels_00841B20 pixel)
{
    return (pixel.red & 0xf800) + (pixel.green & 0x7e0) + (pixel.blue & 0x1f);
}

inline unsigned Convert555To565_00841B20(unsigned color)
{
    Channels_00841B20 pixel;
    Unpack555To565_00841B20(color, pixel);
    return Pack565_00841B20(pixel);
}

inline char *GetRow_00841B20(cGZBufferSurfaceDesc surface, unsigned y)
{
    return surface.bits + surface.stride * y;
}

#pragma code_seg(".text$00841B20")
void __cdecl FUN_00841B20(const unsigned *spans, int spanCount, cGZBufferSurfaceDesc dstSurface, cGZBufferSurfaceDesc srcSurface, cSpanImageInfo params)
{
    do {
        const unsigned spanStart = spans[0];
        const unsigned spanEnd = spans[1];
        spans += 2;
        const unsigned x = spanStart & 0xffff;
        const unsigned y = spanStart >> 16;
        unsigned short *dst = (unsigned short *)GetRow_00841B20(dstSurface, y) + x;
        const unsigned short *srcRow = (const unsigned short *)GetRow_00841B20(srcSurface, (y * params.dv + params.v) >> 16);
        unsigned column = x * params.du + params.u;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            const unsigned color = srcRow[column >> 16];
            if ((color & 0x7fff) != params.colorKey) {
                *dst = (unsigned short)Convert555To565_00841B20(color);
            }
            ++dst;
            column += params.du;
        }
    } while (--spanCount);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
