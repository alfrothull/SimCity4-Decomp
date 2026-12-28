// Copies a rectangle of an RGB888 image (32 bits per pixel, top byte unused) into an ARGB1555 surface. Every pixel becomes opaque.
struct Surface { char *base; int pitch; unsigned width, height; int field_0x10, field_0x14; };
struct BlitParams { unsigned x, y; int dx, dy; int field_0x10; unsigned color; unsigned key; };
struct Channels { unsigned r, g, b; };   // the channels of one pixel, at their place in the target format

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

// moves every channel to its place in the target format and drops the low bits that do not fit
__forceinline void Unpack(Channels &p, unsigned c, const PixelFormat &from, const PixelFormat &to)
{
    p.r = ((c & from.rMask) >> (from.rShift + from.rBits - to.rBits)) << to.rShift;
    p.g = ((c & from.gMask) >> (from.gShift + from.gBits - to.gBits)) << to.gShift;
    p.b = ((c & from.bMask) >> (from.bShift + from.bBits - to.bBits)) << to.bShift;
}

__forceinline unsigned Pack(const Channels &p, const PixelFormat &to)
{
    return (p.r & to.rMask) + (p.g & to.gMask) + (p.b & to.bMask) + to.aMask;
}

inline unsigned Convert888To1555(unsigned c)
{
    const PixelFormat rgb888(0, 0xff0000, 0xff00, 0xff, 0, 16, 8, 0, 0, 8, 8, 8);
    const PixelFormat argb1555(0x8000, 0x7c00, 0x3e0, 0x1f, 15, 10, 5, 0, 1, 5, 5, 5);
    Channels p;
    Unpack(p, c, rgb888, argb1555);
    return Pack(p, argb1555);
}

#pragma code_seg(".text$008284F0")
void __cdecl FUN_008284F0(int width, int height, Surface dst, Surface src, BlitParams p)
{
    unsigned short *dstRow = (unsigned short *)dst.base;
    unsigned *srcRow = (unsigned *)src.base;
    do {
        unsigned short *d = dstRow;
        unsigned *s = srcRow;
        int column = width;
        do {
            unsigned v = *s;
            *d = (unsigned short)Convert888To1555(v);
            d++;
            s++;
        } while (--column);
        dstRow = (unsigned short *)((char *)dstRow + dst.pitch);
        srcRow = (unsigned *)((char *)srcRow + src.pitch);
    } while (--height);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
