// Copies the pixel spans of an RGB888 (32 bits per pixel) image into an ARGB1555 surface, blended with a constant alpha; pixels of the key colour are skipped.
// The image has no alpha, so it counts as opaque.
struct Span { unsigned start, end; };
struct Surface { char *base; int pitch; unsigned width, height; int field_0x10, field_0x14; };
struct BlitParams { unsigned x, y; int dx, dy; int field_0x10; unsigned color; unsigned key; };
struct Channels { unsigned r, b, g; };   // the channels of one pixel, at their place in the target format

// where the colour channels of a pixel format are
struct PixelFormat {
    unsigned rMask, gMask, bMask;
    unsigned rShift, gShift, bShift;
};

unsigned short FUN_0083c490(unsigned d, unsigned s, unsigned alpha);   // blends two pixels, alpha 0 to 31; the result is an opaque ARGB1555 pixel

// moves every channel to its place in the target format; the low 3 bits of a channel are dropped (8 bits to 5)
__forceinline void Unpack(Channels &p, unsigned c, const PixelFormat &from, const PixelFormat &to)
{
    p.r = ((c & from.rMask) >> (from.rShift + 3)) << to.rShift;
    p.g = ((c & from.gMask) >> (from.gShift + 3)) << to.gShift;
    p.b = ((c & from.bMask) >> (from.bShift + 3)) << to.bShift;
}

// 0x8000 is the alpha bit of an opaque pixel; the blend uses neither it nor the high half
__forceinline unsigned Pack(const Channels &p, const PixelFormat &to)
{
    return (p.r & to.rMask) + (p.g & to.gMask) + (p.b & to.bMask) + 0x8000 | 0xffff0000;
}

inline unsigned Convert888To1555(unsigned c)
{
    PixelFormat rgb888;
    rgb888.rMask = 0xff0000;
    rgb888.gMask = 0xff00;
    rgb888.bMask = 0xff;
    rgb888.rShift = 16;
    rgb888.gShift = 8;
    rgb888.bShift = 0;
    PixelFormat rgb555;
    rgb555.rMask = 0x7c00;
    rgb555.gMask = 0x3e0;
    rgb555.bMask = 0x1f;
    rgb555.rShift = 10;
    rgb555.gShift = 5;
    rgb555.bShift = 0;
    Channels p;
    Unpack(p, c, rgb888, rgb555);
    return Pack(p, rgb555);
}

#pragma code_seg(".text$0083B550")
void __cdecl FUN_0083B550(Span *spans, int count, Surface dst, Surface src, BlitParams p)
{
    unsigned alpha = p.color >> 27;
    do {
        Span span = *spans;
        spans++;
        unsigned x = span.start & 0xffff;
        unsigned y = span.start >> 16;
        unsigned short *d = (unsigned short *)(dst.base + y * dst.pitch) + x;
        unsigned *s = (unsigned *)(src.base + y * src.pitch) + x;
        for (unsigned length = span.end - span.start; length; --length) {
            unsigned v = *s;
            if ((v & 0xffffff) != p.key) {   // the unused top byte does not count
                unsigned dv = *d;
                *d = FUN_0083c490(dv, Convert888To1555(v), alpha);
            }
            d++;
            s++;
        }
    } while (--count);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
