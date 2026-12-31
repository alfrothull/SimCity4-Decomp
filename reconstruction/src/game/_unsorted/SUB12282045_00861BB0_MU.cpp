// Copies the pixel spans of a tiled image into an alpha-only (A8) surface: every pixel becomes opaque. The plain copy uses it
// for formats without alpha, the copy with a constant alpha for every format (the constant is ignored as well).
// The source format (32, 16 or 8 bits per pixel) does not show in the code, 32 bits is assumed.
#include "GZDrawSoftRender.h"

// every pixel counts as opaque
inline unsigned Opaque_00861BB0(unsigned c)
{
    return c | 0xff000000;
}

// ARGB8888 to alpha only
inline unsigned PackA8_00861BB0(unsigned c)
{
    return c >> 24;
}

#pragma code_seg(".text$00861BB0")
void __cdecl FUN_00861BB0(const unsigned *spans, int count, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    do {
        unsigned spanStart = spans[0];
        unsigned spanEnd = spans[1];
        spans += 2;
        unsigned x = spanStart & 0xffff;
        unsigned y = spanStart >> 16;
        unsigned char *d = (unsigned char *)(dst.bits + y * dst.stride) + x;
        unsigned sx = (x + p.u) % src.width;
        unsigned *row = (unsigned *)(src.bits + (y + p.v) % src.height * src.stride);
        unsigned *s = row + sx;
        for (unsigned length = spanEnd - spanStart; length; --length) {
            unsigned v = *s;
            *d = (unsigned char)PackA8_00861BB0(Opaque_00861BB0(v));
            d++;
            s++;
            if (++sx >= src.width) {
                sx = 0;
                s = row;
            }
        }
    } while (--count);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
