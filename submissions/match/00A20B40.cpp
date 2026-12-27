// flags: icl
// Origin: Gimex, the EA image library that is linked into the game.
#include <string.h>

extern "C" void *__stdcall lib_90CD3D(int bytes);
extern "C" bool __stdcall lib_90CD4A(void *block);
// RefPack encoder: returns the packed size.
int __stdcall lib_A5A380(void *packed, const void *src, int bytes, int *options);

typedef struct { unsigned char b, g, r, a; } ARGB;

struct GINFO {
	int signature, size, version, framenum, width, height, bpp, originalbpp, startcolour, numcolours;
	ARGB colourtbl[256];
	int subtype, packed, quality, framesize, alphabits, redbits, greenbits, bluebits;
	int centerx, centery, defaultx, defaulty, numhotspots;
	char framename[512];
	char comment[1024];
	int hotspottbl[1024][2];
	float dpi, fps;
	int reserved[3];
};

// Writes a number of n bytes at p, in the byte order of the platform.
void lib_A2DDE0(unsigned char *p, unsigned int value, int n, int platform);
// Position of the highest set bit.
int lib_A20AF0(unsigned int value);
// Size of the image as platform 5 or platform 6 stores it.
void lib_A2CDE0(int *paddedWidth, int *paddedHeight, int width, int height, int bits);
void lib_A2CE50(int *paddedWidth, int *paddedHeight, int width, int height, int bits);
// Bytes of an image.
int lib_A1D5D0(int width, int height, int bits, int platform, int dxt);

// The encoders. All but the first return the bytes written.
void lib_A1F160(unsigned char *shape, unsigned char *dst, GINFO *info, unsigned char *src, int stride, int platform,
	int flags, int paddedWidth, int paddedHeight);
int lib_A1FB60(GINFO *info, int stride, unsigned char *src, unsigned char *dst);
int lib_A204C0(GINFO *info, int stride, unsigned char *src, unsigned char *dst, int lumaOption, int chromaOption1,
	int chromaOption2, int flags, int platform, int code, int unused, int paddedWidth, int paddedHeight);
int lib_A20820(GINFO *info, int stride, unsigned char *src, unsigned char *dst, int platform, int noHeader);
int lib_A20A20(GINFO *info, int stride, unsigned char *src, unsigned char *dst);

#define SHAPE_HEADER_BYTES 16
#define SHAPE_COMPRESSED   0x80
#define SHAPE_SWIZZLED     0x2000

// GINFO::subtype. 0x800, 0x1000 and SHAPE_SWIZZLED go to the flags of the shape header.
#define SUBTYPE_GREY_ALPHA  0x20000   // platform 5: code 0x13, but 0x1e for DXT data without its header
#define SUBTYPE_DXT_HEADER  0x100000  // keep the 8-byte header in front of DXT data
#define SUBTYPE_PREFER_CODE 0x400000  // allows the rarer pixel codes

// GINFO::packed
#define PACKED_REFPACK 2
#define PACKED_DXT     3
#define PACKED_DCT     4
#define PACKED_DXT_ALT 5

#pragma code_seg(".text$00A20B40")
// Writes the shape header and the image to shape. Returns the bytes used, rounded up to 16.
int lib_A20B40(unsigned char *shape, GINFO *info, int bits, unsigned char *src, int stride, int unused, int platform,
	int greyBits, int greyAlphaBits)
{
	int flags = info->subtype;
	int dxt = 0;
	bool dct = false;
	int noHeader = !(flags & SUBTYPE_DXT_HEADER);
	// Unlike `a && b` alone, which compiles to different code, this matches.
	bool greyAlpha = platform == 5 && (flags & SUBTYPE_GREY_ALPHA) ? true : false;
	int code;
	int width, height;
	int x, y;
	int paddedWidth, paddedHeight;
	int bytes;

	memset(shape, 0, SHAPE_HEADER_BYTES);

	if ((info->packed == PACKED_DXT || info->packed == PACKED_DXT_ALT) && bits > 8 && info->bpp > 8 && greyAlphaBits == 0 && greyBits == 0) {
		if (info->alphabits >= 4) {
			bits = 16;
			dxt = 3;
		} else if (info->alphabits > 1) {
			bits = 16;
			dxt = 5;
		} else {
			bits = 16;
			dxt = 1;
		}
	}
	if (info->packed == PACKED_DCT && bits > 8) {
		bits = 16;
		// The second test of greenbits was probably meant for bluebits.
		if (info->redbits > 5 || info->greenbits > 6 || info->greenbits > 5)
			bits = 24;
		if (info->alphabits > 1)
			bits = 32;
		dct = true;
	}

	if (platform == 1) {
		switch (bits) {
		case 8:
			code = 0x41;
			break;
		case 15:
		case 16:
		case 32:
			code = 0x42;
			break;
		case 24:
			code = 0x43;
			break;
		default:
			code = 0x40;
			break;
		}
	} else if (platform == 6) {
		switch (bits) {
		case 8:
			code = 2;
			break;
		case 15:
		case 16:
			if (info->alphabits > 2)
				code = 5;
			else if (info->alphabits == 0 && info->redbits == 2 && info->greenbits == 8 && info->bluebits == 2)
				code = 0x6c;
			else
				code = 3;
			break;
		case 24:
			code = 4;
			break;
		case 32:
			code = 5;
			break;
		default:
			code = 1;
			break;
		}
		if (bits == 24 && (flags & SUBTYPE_PREFER_CODE))
			code = 4;
	} else if (platform == 9) {
		switch (bits) {
		case 8:
			code = 2;
			break;
		case 15:
		case 16:
			code = 3;
			break;
		default:
			code = 1;
			break;
		}
	} else if (platform == 5) {
		if (greyAlpha || greyAlphaBits == 8)
			code = 0x13;
		else if (greyAlphaBits == 4)
			code = 0x12;
		else if (greyBits == 8 && (flags & SUBTYPE_PREFER_CODE))
			code = 0x11;
		else if (greyBits == 4 && (flags & SUBTYPE_PREFER_CODE))
			code = 0x10;
		else
			switch (bits) {
			case 8:
				code = 0x19;
				break;
			case 15:
			case 16:
				if (info->alphabits > 0 && !dxt)
					code = 0x15;
				else if (info->alphabits == 0 && info->redbits == 2 && info->greenbits == 8 && info->bluebits == 2)
					code = 0x1c;
				else
					code = 0x14;
				break;
			case 24:
			case 32:
				code = 0x16;
				break;
			default:
				code = 0x18;
				break;
			}
	} else if (platform == 7) {
		switch (bits) {
		case 8:
			code = 0x59;
			break;
		case 15:
		case 16:
			if (info->alphabits >= 4 && !dxt)
				code = 0x5c;
			else if (info->greenbits >= 6 || dxt)
				code = 0x5b;
			else
				code = 0x5a;
			break;
		case 24:
			code = 0x5d;
			break;
		case 32:
			code = 0x5e;
			break;
		default:
			code = 0x58;
			break;
		}
	} else if (platform == 8) {
		switch (bits) {
		case 15:
		case 16:
			if (info->alphabits >= 4 && !dxt)
				code = 0x6d;
			else if (info->alphabits == 0 && info->redbits == 2 && info->greenbits == 8 && info->bluebits == 2)
				code = 0x6c;
			else if (info->alphabits == 0 && info->redbits == 4 && info->greenbits == 8 && info->bluebits == 4)
				code = 0x68;
			else if (info->greenbits >= 6 || dxt)
				code = 0x78;
			else if (info->redbits >= 6)
				code = 0x67;
			else
				code = 0x7e;
			break;
		case 24:
			code = 0x7f;
			break;
		case 32:
			code = 0x7d;
			break;
		default:
			code = 0x7b;
			break;
		}
		if (greyAlphaBits == 8)
			code = 0x65;
		else if (greyBits == 8)
			code = 0x64;
	} else {
		switch (bits) {
		case 8:
			code = 0x7b;
			break;
		case 15:
		case 16:
			if (info->alphabits >= 4 && !dxt)
				code = 0x6d;
			else if (info->alphabits == 0 && info->redbits == 2 && info->greenbits == 8 && info->bluebits == 2)
				code = 0x6c;
			else if (info->alphabits == 0 && info->redbits == 4 && info->greenbits == 8 && info->bluebits == 4)
				code = 0x68;
			else if (info->greenbits >= 6 || dxt)
				code = 0x78;
			else if (info->redbits >= 6)
				code = 0x67;
			else
				code = 0x7e;
			break;
		case 24:
			if (info->alphabits >= 6 && (info->subtype & SUBTYPE_PREFER_CODE))
				code = 0x66;
			else
				code = 0x7f;
			break;
		case 32:
			if (info->alphabits <= 2 && (info->subtype & SUBTYPE_PREFER_CODE))
				code = 0x6a;
			else
				code = 0x7d;
			break;
		default:
			code = 0x79;
			break;
		}
		if (greyAlphaBits == 8)
			code = 0x65;
		else if (greyBits == 8)
			code = 0x64;
	}

	if (dxt && noHeader) {
		if (platform == 5) {
			code = 0x1e;
		} else if (platform == 8 || platform == 2 || platform == 6 || platform == 9) {
			switch (dxt) {
			case 3:
				code = 0x61;
				break;
			case 5:
				code = 0x62;
				break;
			default:
				code = 0x60;
				break;
			}
		} else {
			noHeader = false;
		}
	}

	width = info->width;
	height = info->height;
	x = info->defaultx;
	y = info->defaulty;
	if (flags & SHAPE_SWIZZLED) {
		if (platform == 8 || platform == 2) {
			if (width != 1 << lib_A20AF0(width) || height != 1 << lib_A20AF0(height))
				flags &= ~SHAPE_SWIZZLED;
		} else if (platform == 6) {
			if (width != 1 << lib_A20AF0(width) || height != 1 << lib_A20AF0(height) || bits >= 24)
				flags &= ~SHAPE_SWIZZLED;
			lib_A2CE50(&paddedWidth, &paddedHeight, width, height, bits);
		} else if (platform == 5 && !dxt) {
			lib_A2CDE0(&paddedWidth, &paddedHeight, width, height, bits);
		} else {
			flags &= ~SHAPE_SWIZZLED;
		}
	}
	if (dxt) {
		if (platform == 5)
			flags |= SHAPE_SWIZZLED;
		else
			flags &= ~SHAPE_SWIZZLED;
	}
	if (bits == 24 || ((bits == 4 || code == 0x68) && (platform == 8 || platform == 2)))
		flags &= ~SHAPE_SWIZZLED;

	x &= 0xfff;
	if (flags & 0x800)
		x |= 0x8000;
	if (flags & 0x1000)
		x |= 0x4000;
	if (flags & SHAPE_SWIZZLED)
		x |= SHAPE_SWIZZLED;
	y &= 0xfff;

	lib_A2DDE0(shape, code, 1, platform);
	lib_A2DDE0(shape + 4, width, 2, platform);
	lib_A2DDE0(shape + 6, height, 2, platform);
	lib_A2DDE0(shape + 8, info->centerx, 2, platform);
	lib_A2DDE0(shape + 10, info->centery, 2, platform);
	lib_A2DDE0(shape + 12, x, 2, platform);
	lib_A2DDE0(shape + 14, y, 2, platform);

	if (dxt) {
		bytes = lib_A20820(info, stride, src, shape + SHAPE_HEADER_BYTES, platform, noHeader);
		if (!noHeader)
			shape[0] |= SHAPE_COMPRESSED;
	} else if (code == 0x1c || code == 0x6c) {
		bytes = lib_A204C0(info, stride, src, shape + SHAPE_HEADER_BYTES, 1, 1, 1, flags, platform, code, stride,
			paddedWidth, paddedHeight);
	} else if (code == 0x68) {
		bytes = lib_A1FB60(info, stride, src, shape + SHAPE_HEADER_BYTES);
	} else if (dct) {
		bytes = lib_A20A20(info, stride, src, shape + SHAPE_HEADER_BYTES);
		shape[0] |= SHAPE_COMPRESSED;
	} else {
		lib_A1F160(shape, shape + SHAPE_HEADER_BYTES, info, src, stride, platform, flags, paddedWidth, paddedHeight);
		if ((platform == 5 || platform == 6) && (flags & SHAPE_SWIZZLED))
			bytes = lib_A1D5D0(paddedWidth, paddedHeight, bits, platform, dxt);
		else
			bytes = lib_A1D5D0(info->width, info->height, bits, platform, dxt);
	}

	if (info->packed == PACKED_REFPACK) {
		unsigned char *packed = (unsigned char *)lib_90CD3D((int)(bytes * 1.2 + 1024.0));

		if (packed) {
			int packedBytes = (lib_A5A380(packed, shape + SHAPE_HEADER_BYTES, bytes, 0) + 15) & ~15;

			if (packedBytes < bytes) {
				memcpy(shape + SHAPE_HEADER_BYTES, packed, packedBytes);
				bytes = packedBytes;
				shape[0] |= SHAPE_COMPRESSED;
			}
			lib_90CD4A(packed);
		}
	}
	return (bytes + SHAPE_HEADER_BYTES + 15) & ~15;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
