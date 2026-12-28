// Copies a rectangle of an RGB555 image into an RGB565 surface. The unused top bit of the image is ignored.
struct Surface { char *base; int pitch; unsigned width, height; int field_0x10, field_0x14; };
struct BlitParams { unsigned x, y; int dx, dy; int field_0x10; unsigned color; unsigned key; };
struct Channels { unsigned a, r, g, b; };   // the channels of one pixel, at their place in the target format

// where the channels of a pixel format are
struct PixelFormat {
    unsigned aMask, rMask, gMask, bMask;
    unsigned aShift, rShift, gShift, bShift;
    unsigned aBits, rBits, gBits, bBits;
    PixelFormat(unsigned aMask_, unsigned rMask_, unsigned gMask_, unsigned bMask_,
                unsigned aShift_, unsigned rShift_, unsigned gShift_, unsigned bShift_,
                unsigned aBits_, unsigned rBits_, unsigned gBits_, unsigned bBits_)
        : aMask(aMask_), rMask(rMask_), gMask(gMask_), bMask(bMask_),
          aShift(aShift_), rShift(rShift_), gShift(gShift_), bShift(bShift_),
          aBits(aBits_), rBits(rBits_), gBits(gBits_), bBits(bBits_) {}
};

// moves every channel to its place in the target format
__forceinline void Unpack(Channels &p, unsigned c, const PixelFormat &from, const PixelFormat &to)
{
    p.a = to.aMask;   // opaque, nothing if the target has no alpha
    p.r = ((c & from.rMask) >> (from.rShift + from.rBits - to.rBits)) << to.rShift;
    unsigned green = ((c & from.gMask) >> from.gShift) << (to.gShift + to.gBits - from.gBits);
    p.g = green + (green >> 5);   // the sixth bit repeats the top bit
    p.b = c;   // already in place, Pack masks it
}

__forceinline unsigned Pack(Channels &p, const PixelFormat &to)
{
    p.r = (p.r & to.rMask) + (p.g & to.gMask);
    p.r += p.b & to.bMask;
    return p.r + p.a;
}

inline unsigned Convert555To565(unsigned c)
{
    const PixelFormat rgb555(0, 0x7c00, 0x3e0, 0x1f, 0, 10, 5, 0, 0, 5, 5, 5);
    const PixelFormat rgb565(0, 0xf800, 0x7e0, 0x1f, 0, 11, 5, 0, 0, 5, 6, 5);
    Channels p;
    Unpack(p, c, rgb555, rgb565);
    return Pack(p, rgb565);
}

#pragma code_seg(".text$00827D90")
void __cdecl FUN_00827D90(int width, int height, Surface dst, Surface src, BlitParams p)
{
    unsigned short *dstRow = (unsigned short *)dst.base;
    unsigned short *srcRow = (unsigned short *)src.base;
    do {
        unsigned short *d = dstRow;
        unsigned short *s = srcRow;
        int column = width;
        do {
            unsigned v = *s;
            *d = (unsigned short)Convert555To565(v);
            d++;
            s++;
        } while (--column);
        dstRow = (unsigned short *)((char *)dstRow + dst.pitch);
        srcRow = (unsigned short *)((char *)srcRow + src.pitch);
    } while (--height);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
