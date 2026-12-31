// Copies the pixel spans of a scaled RGB565 image into an ARGB4444 surface, blended with a constant alpha; pixels of the key colour are skipped.
#include "GZDrawSoftRender.h"

struct Channels_0084EF20 { unsigned r, g, b, a; };
struct Masks_0084EF20 { unsigned r, g, b, a; };

inline unsigned Blend4444_0084EF20(unsigned d, unsigned s, int alpha)
{
    unsigned g = ((s & 0xf0) - (d & 0xf0)) * alpha + (((d & 0xfffffff0) + 8) << 4);
    unsigned rb = ((s & 0xf0f) - (d & 0xf0f)) * alpha + ((d & 0xffffff0f) << 4) + 0x808;
    return (((g & 0xf00) + (rb & 0xf0f0)) >> 4) | 0xf000;
}

inline void Unpack565_0084EF20(unsigned c, Channels_0084EF20 &p, const Masks_0084EF20 &m)
{
    p.r = (c >> 4) & m.r;
    p.g = (c >> 3) & m.g;
    p.b = (c >> 1) & m.b;
    p.a = 0xffffffff;
}

inline unsigned Pack_0084EF20(const Channels_0084EF20 &p, const Masks_0084EF20 &m)
{
    return (p.r & m.r) + (p.g & m.g) + (p.b & m.b) + (p.a & m.a) | 0xffff0000;
}

inline unsigned Convert565To4444_0084EF20(unsigned c)
{
    Masks_0084EF20 m;
    m.r = 0xf00;
    m.g = 0xf0;
    m.b = 0xf;
    m.a = 0xfffff000;
    Channels_0084EF20 p;
    Unpack565_0084EF20(c, p, m);
    return Pack_0084EF20(p, m);
}

#pragma code_seg(".text$0084EF20")
void __cdecl FUN_0084EF20(const unsigned *spans, int count, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    unsigned alpha = p.color >> 28;
    do {
        unsigned spanStart = spans[0];
        unsigned spanEnd = spans[1];
        spans += 2;
        unsigned x = spanStart & 0xffff;
        unsigned y = spanStart >> 16;
        unsigned short *d = (unsigned short *)(dst.bits + y * dst.stride) + x;
        unsigned short *row = (unsigned short *)(src.bits + ((y * p.dv + p.v) >> 16) * src.stride);
        unsigned sx = x * p.du + p.u;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            unsigned v = row[sx >> 16];
            if ((v & 0xffff) != p.colorKey) {
                unsigned converted = Convert565To4444_0084EF20(v);
                *d = (unsigned short)Blend4444_0084EF20(*d, converted, alpha);
            }
            d++;
            sx += p.du;
        }
    } while (--count);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
