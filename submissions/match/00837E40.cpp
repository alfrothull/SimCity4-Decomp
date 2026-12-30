// Copies the pixel spans of a scaled RGB565 image into an ARGB1555 surface; pixels of the key colour are skipped.
struct Surface
{
    char *bits;
    int pitch;
    unsigned width, height;
    int field_0x10, field_0x14;
};

// packed end points of a horizontal run: x in the low, y in the high half
struct Span
{
    unsigned start, end;
};

// the position in the image and the steps per pixel are 16.16 fixed point
struct BlitParams
{
    unsigned x, y;
    int stepX, stepY;
    int field_0x10;
    unsigned color;
    unsigned colorKey;
};

struct Channels
{
    unsigned red, green, blue;
};

inline void Unpack565To1555(unsigned color, Channels &pixel)
{
    pixel.red = (color >> 1) & 0x7c00;
    pixel.green = (color >> 1) & 0x3e0;
    pixel.blue = color; // already in place, the pack step masks it
}

// 0x8000 is the alpha bit: opaque
// codegen-only: the channels by value, red and green masked once more; known only from the bytes
inline unsigned Pack1555(Channels pixel)
{
    return (pixel.red & 0x7c00) + (pixel.green & 0x3e0) + (pixel.blue & 0x1f) + 0x8000;
}

inline unsigned Convert565To1555(unsigned color)
{
    Channels pixel;
    Unpack565To1555(color, pixel);
    return Pack1555(pixel);
}

// codegen-only: the surface by value; known only from the bytes
inline char *GetRow(Surface surface, unsigned y)
{
    return surface.bits + surface.pitch * y;
}

#pragma code_seg(".text$00837E40")
void __cdecl FUN_00837E40(const Span *spans, int spanCount, Surface dstSurface, Surface srcSurface, BlitParams params)
{
    do {
        const Span span = *spans++;
        const unsigned x = span.start & 0xffff;
        const unsigned y = span.start >> 16;
        unsigned short *dst = (unsigned short *)GetRow(dstSurface, y) + x;
        const unsigned short *srcRow = (const unsigned short *)GetRow(srcSurface, (y * params.stepY + params.y) >> 16);
        unsigned column = x * params.stepX + params.x;
        for (unsigned length = span.end - span.start; length; --length) {
            const unsigned color = srcRow[column >> 16];
            // codegen-only: the mask has no effect on a 16-bit pixel, but the original has it
            if ((color & 0xffff) != params.colorKey) {
                *dst = (unsigned short)Convert565To1555(color);
            }
            ++dst;
            column += params.stepX;
        }
    } while (--spanCount);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
