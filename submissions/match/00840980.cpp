// Copies the pixel spans of an RGB555 or ARGB1555 image (its alpha bit is ignored) into an RGB565 surface.
struct Span { unsigned start, end; };
struct Surface { char *base; int pitch; unsigned width, height; int field_0x10, field_0x14; };
struct BlitParams { unsigned x, y; int dx, dy; int field_0x10; unsigned color; unsigned key; };
struct Channels { unsigned r, g, b; };

struct Masks { unsigned r, g, b; };

__forceinline void Unpack555(Channels &p, unsigned c, const Masks &from)
{
    p.r = (c & from.r) << 1;
    unsigned green = (c & from.g) << 1;
    p.g = green + (green >> 5);
    p.b = c;
}

// collects the pixel in p.r
__forceinline unsigned Pack(Channels &p, const Masks &to)
{
    p.r = (p.r & to.r) + (p.g & to.g);
    p.r += p.b & to.b;
    return p.r;
}

inline unsigned Convert555To565(unsigned c)
{
    Masks rgb555;
    rgb555.r = 0x7c00;
    rgb555.g = 0x3e0;
    rgb555.b = 0x1f;
    Masks rgb565;
    rgb565.r = 0xf800;
    rgb565.g = 0x7e0;
    rgb565.b = 0x1f;
    Channels p;
    Unpack555(p, c, rgb555);
    return Pack(p, rgb565);
}

#pragma code_seg(".text$00840980")
void __cdecl FUN_00840980(Span *spans, int count, Surface dst, Surface src, BlitParams p)
{
    do {
        Span span = *spans;
        spans++;
        unsigned x = span.start & 0xffff;
        unsigned y = span.start >> 16;
        unsigned short *d = (unsigned short *)(dst.base + y * dst.pitch) + x;
        unsigned short *s = (unsigned short *)(src.base + y * src.pitch) + x;
        for (unsigned length = span.end - span.start; length; --length) {
            unsigned v = *s;
            *d = (unsigned short)Convert555To565(v);
            d++;
            s++;
        }
    } while (--count);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
