// Copies the pixel spans of a tiled ARGB1555 image into an ARGB4444 surface, blended with a constant alpha;
// pixels of the key colour are skipped.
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
    unsigned red, green, blue, alpha;
};

inline unsigned Blend4444(unsigned dst, unsigned src, int alpha)
{
    unsigned green = ((src & 0xf0) - (dst & 0xf0)) * alpha + (((dst & 0xfffffff0) + 8) << 4);
    unsigned redBlue = ((src & 0xf0f) - (dst & 0xf0f)) * alpha + ((dst & 0xffffff0f) << 4) + 0x808;
    return (((green & 0xf00) + (redBlue & 0xf0f0)) >> 4) | 0xf000;
}

inline void Unpack1555To4444(unsigned color, Channels &pixel)
{
    pixel.red = (color >> 3) & 0xf00;
    pixel.alpha = -((color >> 15) & 1) & 0xf000;
    pixel.green = (color >> 2) & 0xf0;
    pixel.blue = (color >> 1) & 0xf;
}

// The masks of Unpack1555To4444 once more, as in the binary. Blend4444 uses neither the alpha nor the upper half.
inline unsigned Pack4444(Channels &pixel)
{
    pixel.red &= 0xf00;
    pixel.green &= 0xf0;
    pixel.green += pixel.alpha + (pixel.blue & 0xf) + pixel.red;   // the pixel is collected in green
    return pixel.green | 0xffff0000;
}

inline unsigned Convert1555To4444(unsigned color)
{
    Channels pixel;
    Unpack1555To4444(color, pixel);
    return Pack4444(pixel);
}

inline char *GetRow(Surface surface, unsigned y)
{
    return surface.bits + surface.pitch * y;
}

#pragma code_seg(".text$0084B6C0")
void __cdecl FUN_0084B6C0(const Span *spans, int spanCount, Surface dstSurface, Surface srcSurface, BlitParams params)
{
    const unsigned alpha = params.color >> 28;
    do {
        const Span span = *spans++;
        const unsigned x = span.start & 0xffff;
        const unsigned y = span.start >> 16;
        unsigned short *dst = (unsigned short *)GetRow(dstSurface, y) + x;
        unsigned column = (x + params.x) % srcSurface.width;
        const unsigned short *srcRow = (const unsigned short *)GetRow(srcSurface, (y + params.y) % srcSurface.height);
        const unsigned short *src = srcRow + column;
        for (unsigned length = span.end - span.start; length; --length) {
            if ((*src & 0x7fff) != params.colorKey) {
                const unsigned dstColor = *dst;
                *dst = (unsigned short)Blend4444(dstColor, Convert1555To4444(*src), alpha);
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
