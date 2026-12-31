#ifndef SC4_GZDRAWSOFTRENDER_H
#define SC4_GZDRAWSOFTRENDER_H

// Types of the software renderer of GZDraw (nGZDrawSoftRender): the functions that fill lists of pixel spans in a buffer.
//
// A span list is an array of pairs of words (const unsigned *spans, count in pairs): where the span starts and where it ends,
// each with x in the low and y in the high 16 bits.

// Where the pixels of a buffer are. The name is the original one (0x0082FED0, cGZDrawContextRenderToBuffer::LockTarget; 0x008310B0,
// cSpanRender1555::RenderSolid; names/mac64_pairs.tsv). The members are named after the calls of cIGZBuffer that fill them in
// cGZDrawContextRenderToBuffer::DrawPreclippedSpanList (0x008302E0): GetColorSurfaceBits, GetColorSurfaceStride, Width, Height,
// GetColorType and GetBytesPerPixel.
struct cGZBufferSurfaceDesc
{
	char *bits;
	int stride;   // in bytes
	unsigned width;
	unsigned height;
	int colorType;
	int bytesPerPixel;
};

// How the pixels of a span are taken from an image. The renderer copies its 0x20 bytes to the function it picks with sourceFormat and
// hasColorKey from its table (0x00831470). DrawPreclippedSpanList fills it. The name of the struct is ours, the original one is not known.
struct cSpanImageInfo
{
	unsigned u, v;   // position in the image for x = 0, y = 0, 16.16 fixed point when the image is scaled
	unsigned du, dv;   // step in the image for each pixel and each line, 16.16; the size of the image when it is tiled
	int sourceFormat;   // 0 ARGB4444, 1 ARGB1555, 2 RGB555, 3 RGB565, 4 ARGB8888, 5 RGB888, 6 A8
	unsigned color;   // the colour that the image is multiplied by; its alpha blends the image with the buffer
	unsigned colorKey;   // pixels of this value are not drawn
	bool hasColorKey;
};

// The channels of one pixel, taken apart. The name is ours.
struct cPixelChannels
{
	unsigned a, r, g, b;
};

// Where the channels of a pixel format are: their masks, the place of their lowest bit and their number of bits. The name is ours.
struct cPixelFormat
{
	unsigned aMask, rMask, gMask, bMask;
	unsigned aShift, rShift, gShift, bShift;
	unsigned aBits, rBits, gBits, bBits;

	cPixelFormat(unsigned aMask, unsigned rMask, unsigned gMask, unsigned bMask, unsigned aShift, unsigned rShift, unsigned gShift, unsigned bShift,
		unsigned aBits, unsigned rBits, unsigned gBits, unsigned bBits)
		: aMask(aMask), rMask(rMask), gMask(gMask), bMask(bMask), aShift(aShift), rShift(rShift), gShift(gShift), bShift(bShift),
		  aBits(aBits), rBits(rBits), gBits(gBits), bBits(bBits) {}
};

namespace nGZDrawSoftRender
{
// A colour that changes over the buffer: its value at x = 0, y = 0 and its steps for each pixel and each line, 16.16
// fixed point. The name is the original one (0x00831100, cSpanRender1555::RenderGradient). Blue is first: 0x008312D0 puts it in the low
// bits of a pixel.
struct cGradientInfo
{
	int blue, green, red, alpha;
	int bluePerX, greenPerX, redPerX, alphaPerX;
	int bluePerY, greenPerY, redPerY, alphaPerY;
};
}

#endif
