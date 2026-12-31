// Copies the pixel spans of a tiled ARGB8888 image into an ARGB4444 surface, blended with a constant alpha;
// pixels of the key colour are skipped, the alpha of the source is ignored.
#include "GZDrawSoftRender.h"

inline unsigned Blend4444_00851270(unsigned d, unsigned s, int alpha)
{
    unsigned g = ((s & 0xf0) - (d & 0xf0)) * alpha + (((d & 0xfffffff0) + 8) << 4);
    unsigned rb = ((s & 0xf0f) - (d & 0xf0f)) * alpha + ((d & 0xffffff0f) << 4) + 0x808;
    return (((g & 0xf00) + (rb & 0xf0f0)) >> 4) | 0xf000;
}

__forceinline void Unpack8888To4444_00851270(cPixelChannels &p, unsigned c)
{
    p.a = (c >> 16) & 0xf000;
    p.r = (c >> 12) & 0xf00;
    p.g = (c >> 8) & 0xf0;
    p.b = (c >> 4) & 0xf;
}

__forceinline unsigned Pack4444_00851270(cPixelChannels &p)
{
    p.r &= 0xf00;                  // the pixel is collected in p.r
    p.r += p.a & 0xfffff000;
    p.r += p.b & 0xf;
    p.r += p.g & 0xf0;
    return p.r | 0xffff0000;
}

inline unsigned Convert8888To4444_00851270(unsigned c)
{
    cPixelChannels p;
    Unpack8888To4444_00851270(p, c);
    return Pack4444_00851270(p);
}

#pragma code_seg(".text$00851270")
void __cdecl FUN_00851270(const unsigned *spans, int count, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    unsigned alpha = p.color >> 28;
    do {
        unsigned spanStart = spans[0];
        unsigned spanEnd = spans[1];
        spans += 2;
        unsigned x = spanStart & 0xffff;
        unsigned y = spanStart >> 16;
        unsigned short *d = (unsigned short *)(dst.bits + y * dst.stride) + x;
        unsigned sx = (x + p.u) % src.width;
        unsigned *row = (unsigned *)(src.bits + (y + p.v) % src.height * src.stride);
        unsigned *sp = row + sx;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            if ((*sp & 0xffffff) != p.colorKey) {
                unsigned dv = *d;
                *d = (unsigned short)Blend4444_00851270(dv, Convert8888To4444_00851270(*sp), alpha);
            }
            d++;
            sp++;
            if (++sx >= src.width) {
                sx = 0;
                sp = row;
            }
        }
    } while (--count);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
