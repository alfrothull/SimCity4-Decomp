// Copies a rectangle of an RGB555 image into an RGB565 surface; pixels of the key colour are skipped.
struct Surface
{
    char *bits;
    int pitch;
    unsigned width, height;
    int field_0x10, field_0x14;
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

// codegen-only: the key test as a function of its own; known only from the bytes
inline bool IsKeyColor(unsigned color, unsigned colorKey)
{
    return (color & 0x7fff) == colorKey;
}

#pragma code_seg(".text$00827E30")
void __cdecl FUN_00827E30(int width, int height, Surface dstSurface, Surface srcSurface, BlitParams params)
{
    char *dstRow = dstSurface.bits;
    const char *srcRow = srcSurface.bits;
    do {
        unsigned short *dst = (unsigned short *)dstRow;
        const unsigned short *src = (const unsigned short *)srcRow;
        int count = width;
        do {
            const unsigned color = *src;
            if (!IsKeyColor(color, params.colorKey)) {
                *dst = (unsigned short)Convert555To565(color);
            }
            ++dst;
            ++src;
        } while (--count);
        dstRow += dstSurface.pitch;
        srcRow += srcSurface.pitch;
    } while (--height);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
