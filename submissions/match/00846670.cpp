// Copies the pixel spans of an alpha-only (A8) image into an RGB565 surface, blended with a constant alpha; with a colour key.
// The alpha of the image is ignored and its colour is white, so every pixel gives the same colour.
// The key test does not depend on the pixel: key 0 skips every pixel, any other key copies every pixel.
struct Span { unsigned start, end; };
struct Surface { char *base; int pitch; unsigned width, height; int field_0x10, field_0x14; };
struct BlitParams { unsigned x, y; int dx, dy; int field_0x10; unsigned color; unsigned key; };

unsigned FUN_00845450(unsigned d, unsigned s, int alpha);   // blends two RGB565 pixels, alpha 0 to 31

// an alpha-only pixel as ARGB8888, colour white
inline unsigned ExpandA8(unsigned alpha)
{
    return (alpha << 24) | 0xffffff;
}

// these copies ignore the alpha of the image
inline unsigned Opaque(unsigned c)
{
    return c | 0xff000000;
}

inline unsigned Pack565(unsigned c)
{
    const unsigned redBlueMask = 0xf800f8;
    const unsigned greenMask = 0xfc00;
    return ((c & redBlueMask) * 0x21 + (c & greenMask) * 8) >> 8 | 0xffff0000;   // the pixel is the low half; the high half is set and not used
}

#pragma code_seg(".text$00846670")
void __cdecl FUN_00846670(Span *spans, int count, Surface dst, Surface src, BlitParams p)
{
    unsigned alpha = p.color >> 27;
    do {
        Span span = *spans;
        spans++;
        unsigned x = span.start & 0xffff;
        unsigned y = span.start >> 16;
        unsigned short *d = (unsigned short *)(dst.base + y * dst.pitch) + x;
        unsigned char *s = (unsigned char *)(src.base + y * src.pitch) + x;
        for (unsigned length = span.end - span.start; length; --length) {
            unsigned v = *s;
            if (p.key != 0) {   // A8 has no colour bits: key 0 skips every pixel, any other key none
                unsigned dv = *d;
                *d = (unsigned short)FUN_00845450(dv, Pack565(Opaque(ExpandA8(v))), alpha);
            }
            d++;
            s++;
        }
    } while (--count);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
