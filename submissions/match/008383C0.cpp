// Fills spans of a 1-5-5-5 surface with a 5-6-5 surface that repeats in both directions; pixels of the key color are skipped.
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

struct BlitParams
{
    unsigned x, y;
    unsigned stepX, stepY;
    int field_0x10;
    unsigned color;
    unsigned colorKey;
};

struct Channels
{
    unsigned red, green, blue;
};

// Channels of a 5-6-5 pixel at their 1-5-5-5 places
inline void Unpack565(unsigned color, Channels &pixel)
{
    const unsigned shifted = color >> 1;
    pixel.red = shifted & 0x7c00;
    pixel.green = shifted & 0x3e0;
    pixel.blue = color;
}

// opaque 1-5-5-5 pixel
// codegen-only: red and green are masked a second time here; known only from the bytes
inline unsigned Pack1555(Channels pixel)
{
    return (pixel.red & 0x7c00) + (pixel.green & 0x3e0) + (pixel.blue & 0x1f) + 0x8000;
}

inline unsigned Convert565To1555(unsigned color)
{
    Channels pixel;
    Unpack565(color, pixel);
    return Pack1555(pixel);
}

inline char *GetRow(Surface surface, unsigned y)
{
    return surface.bits + surface.pitch * y;
}

#pragma code_seg(".text$008383C0")
void __cdecl FUN_008383C0(const Span *spans, int spanCount, Surface dstSurface, Surface srcSurface, BlitParams params)
{
    do {
        const Span span = *spans++;
        const unsigned x = span.start & 0xffff;
        const unsigned y = span.start >> 16;
        unsigned short *dst = (unsigned short *)GetRow(dstSurface, y) + x;
        unsigned column = (x + params.x) % srcSurface.width;
        const unsigned srcY = (y + params.y) % srcSurface.height;
        const unsigned short *srcRow = (const unsigned short *)GetRow(srcSurface, srcY);
        const unsigned short *src = srcRow + column;
        for (unsigned length = span.end - span.start; length; --length) {
            const unsigned color = *src;
            // codegen-only: the mask on a 16-bit value; known only from the bytes
            if ((color & 0xffff) != params.colorKey) {
                *dst = (unsigned short)Convert565To1555(color);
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
