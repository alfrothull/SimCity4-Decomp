// Copies the pixel spans of an RGB555 image into an RGB565 surface; pixels of the key colour are skipped.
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
    int stepX, stepY;
    int field_0x10;
    unsigned color;
    unsigned colorKey;
};

struct Channels
{
    unsigned red, green, blue;
};

// codegen-only: the target masks in a struct with a constructor, passed by value; known only from the bytes
struct ChannelMasks
{
    unsigned red, green, blue;

    ChannelMasks(unsigned redMask, unsigned greenMask, unsigned blueMask)
        : red(redMask), green(greenMask), blue(blueMask) {}
};

inline void Unpack555To565(unsigned color, Channels &pixel)
{
    pixel.red = (color & 0x7c00) << 1;
    const unsigned green = (color & 0x3e0) << 1; // the sixth bit repeats the top bit
    pixel.green = green + (green >> 5);
    pixel.blue = color; // already in place, the pack step masks it
}

// the mask of green drops the low bits of its shifted copy
// codegen-only: the channels by value, red masked once more; known only from the bytes
inline unsigned Pack565(Channels pixel, ChannelMasks masks)
{
    return (pixel.red & masks.red) + (pixel.green & masks.green) + (pixel.blue & masks.blue);
}

inline unsigned Convert555To565(unsigned color)
{
    const ChannelMasks masks(0xf800, 0x7e0, 0x1f);
    Channels pixel;
    Unpack555To565(color, pixel);
    return Pack565(pixel, masks);
}

// codegen-only: the surface by value; known only from the bytes
inline char *GetRow(Surface surface, unsigned y)
{
    return surface.bits + surface.pitch * y;
}

#pragma code_seg(".text$008416F0")
void __cdecl FUN_008416F0(const Span *spans, int spanCount, Surface dstSurface, Surface srcSurface, BlitParams params)
{
    do {
        const Span span = *spans++;
        const unsigned x = span.start & 0xffff;
        const unsigned y = span.start >> 16;
        unsigned short *dst = (unsigned short *)GetRow(dstSurface, y) + x;
        const unsigned short *src = (const unsigned short *)GetRow(srcSurface, y) + x;
        for (unsigned length = span.end - span.start; length; --length) {
            const unsigned color = *src;
            if ((color & 0x7fff) != params.colorKey) {
                *dst = (unsigned short)Convert555To565(color);
            }
            ++dst;
            ++src;
        }
    } while (--spanCount);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
