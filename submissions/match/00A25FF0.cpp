// flags: icl
#include <string.h>

// Files of this platform use only the two 24-bit codes tested below; everything else is 8-bit.
#define PLATFORM_3 3

// The high bit of a shape's code marks a compressed shape.
#define SHAPE_CODE_MASK 0x7f

#pragma code_seg(".text$00A25FF0")
// Bits per pixel, once decoded, of the image or palette whose header starts at shape. The first header
// byte is its pixel code; block-compressed codes (0x60 to 0x63) count with the depth they decode to and
// unknown codes with 8 bits.
int lib_A25FF0_00A25FF0(unsigned char *shape, int platform)
{
	int bpp;

	if (platform != PLATFORM_3) {
		switch (shape[0] & SHAPE_CODE_MASK) {
		case 0x01: bpp = 4; break;
		case 0x02: bpp = 8; break;
		case 0x03: bpp = 15; break;
		case 0x04: bpp = 24; break;
		case 0x05: bpp = 32; break;
		case 0x10: bpp = 4; break;
		case 0x11: bpp = 8; break;
		case 0x12: bpp = 8; break;
		case 0x13: bpp = 16; break;
		case 0x14: bpp = 16; break;
		case 0x15: bpp = 15; break;
		case 0x16: bpp = 32; break;
		case 0x18: bpp = 4; break;
		case 0x19: bpp = 8; break;
		case 0x1a: bpp = 16; break;
		case 0x1c: bpp = 12; break;
		case 0x1e: bpp = 16; break;
		case 0x20: bpp = 15; break;
		case 0x21: bpp = 32; break;
		case 0x22: bpp = 24; break;
		case 0x23: bpp = 16; break;
		case 0x24: bpp = 24; break;
		case 0x27: bpp = 16; break;
		case 0x28: bpp = 16; break;
		case 0x29: bpp = 16; break;
		case 0x2a: bpp = 32; break;
		case 0x2c: bpp = 32; break;
		case 0x2d: bpp = 16; break;
		case 0x2e: bpp = 32; break;
		case 0x30: bpp = 16; break;
		case 0x31: bpp = 16; break;
		case 0x32: bpp = 15; break;
		case 0x33: bpp = 32; break;
		case 0x38: bpp = 32; break;
		case 0x39: bpp = 15; break;
		case 0x40: bpp = 4; break;
		case 0x41: bpp = 8; break;
		case 0x42: bpp = 16; break;
		case 0x43: bpp = 24; break;
		case 0x44: bpp = 1; break;
		case 0x58: bpp = 4; break;
		case 0x59: bpp = 8; break;
		case 0x5a: bpp = 15; break;
		case 0x5b: bpp = 16; break;
		case 0x5c: bpp = 16; break;
		case 0x5d: bpp = 24; break;
		case 0x5e: bpp = 32; break;
		case 0x60: bpp = 16; break;
		case 0x61: bpp = 32; break;
		case 0x62: bpp = 32; break;
		case 0x63: bpp = 16; break;
		case 0x64: bpp = 8; break;
		case 0x65: bpp = 16; break;
		case 0x66: bpp = 24; break;
		case 0x67: bpp = 16; break;
		case 0x68: bpp = 16; break;
		case 0x6a: bpp = 32; break;
		case 0x6c: bpp = 12; break;
		case 0x6d: bpp = 16; break;
		case 0x78: bpp = 16; break;
		case 0x79: bpp = 4; break;
		case 0x7a: bpp = 4; break;
		case 0x7b: bpp = 8; break;
		case 0x7d: bpp = 32; break;
		case 0x7e: bpp = 15; break;
		case 0x7f: bpp = 24; break;
		default: bpp = 8; break;
		}
	} else {
		switch (shape[0]) {
		case 0x22: bpp = 24; break;
		case 0x24: bpp = 24; break;
		default: bpp = 8; break;
		}
	}
	return bpp;
}
#pragma code_seg()

int lib_A25BA0_00A26540(unsigned char *shape, int platform);
// Number of n bytes at p, in the byte order of the platform.
int lib_A2DEA0_00A26540(unsigned char *p, int n, int platform);
// Number of colours in a palette with bits-wide indices; *first gets the first index.
int lib_A263C0_00A26540(unsigned char *shape, int *first, int bits, int platform);
bool lib_A26510_00A26540(unsigned char *shape, int platform);
// Number of palette entries stored for count colours in the swizzled layout.
int lib_A2BAF0_00A26540(int count);
int lib_A25EA0_00A26540(int width, int bpp, int platform);
bool __stdcall lib_A597C0_00A26540(unsigned char *data);
int __stdcall lib_A59820_00A26540(unsigned char *data);
int __stdcall lib_A59850_00A26540(unsigned char *data);
int lib_A262B0_00A26540(unsigned char *shape, int newLevels, int platform);
int lib_A42840_00A26540(unsigned char *data);
int lib_A427A0_00A26540(unsigned char *data, int *width, int *height, int *alphaBits, int *quality, int *bytes);
// Size of an image padded to the layout of platform 5 and 6.
void lib_A2CDE0_00A26540(int *paddedWidth, int *paddedHeight, int width, int height, int bpp);
void lib_A2CE50_00A26540(int *paddedWidth, int *paddedHeight, int width, int height, int bpp);

#define SHAPE_HEADER_BYTES 16
#define SHAPE_COMPRESSED   0x80
#define SHAPE_SWIZZLED     0x2000
#define CODE_DXT1          0x60
#define CODE_DXT3          0x61
#define CODE_DXT5          0x62

#define KIND_IMAGE   1
#define KIND_PALETTE 2

#define MAX(a, b)         ((a) < (b) ? (b) : (a))
#define ROUND_UP(n, unit) (((n) + (unit) - 1) & ~((unit) - 1))

#pragma code_seg(".text$00A26540")
// Bytes taken by the chunk whose header starts at shape, with its header and all mip levels.
int lib_A26540_00A26540(unsigned char *shape, int platform)
{
	int bytes = 0;
	bool blocks = false;
	int kind = lib_A25BA0_00A26540(shape, platform);

	switch (kind) {
	case KIND_PALETTE: {
		int first;
		int count = lib_A263C0_00A26540(shape, &first, 8, platform);

		if (platform == 6 || platform == 0x10) {
			if (lib_A26510_00A26540(shape, platform))
				count = lib_A2BAF0_00A26540(count);
		}
		bytes = lib_A25EA0_00A26540(count, lib_A25FF0_00A25FF0(shape, platform), platform) + SHAPE_HEADER_BYTES;
		if (shape[0] == 0x33)
			bytes = ROUND_UP(count * 2, 32) + count * 2 + SHAPE_HEADER_BYTES;
		break;
	}
	case KIND_IMAGE: {
		int width = lib_A2DEA0_00A26540(shape + 4, 2, platform);
		int height = lib_A2DEA0_00A26540(shape + 6, 2, platform);
		int bpp, levels;
		int isDxt;

		// Never true here: the original tests the kind again, as if palettes once came this way.
		if (kind != KIND_IMAGE) {
			height = 1;
			if (platform == 3)
				width = 256;
			else if (width > 256)
				width = 256;
		}
		bpp = lib_A25FF0_00A25FF0(shape, platform);
		if (((char)shape[0] & SHAPE_CODE_MASK) == 0x1e ||
			(((char)shape[0] & SHAPE_CODE_MASK) >= CODE_DXT1 && ((char)shape[0] & SHAPE_CODE_MASK) <= CODE_DXT5))
			isDxt = 1;
		else
			isDxt = 0;

		if ((((char)shape[0] & SHAPE_COMPRESSED) && lib_A597C0_00A26540(shape + SHAPE_HEADER_BYTES)) || isDxt) {
			if ((isDxt && ((shape[0] & SHAPE_CODE_MASK) == CODE_DXT3 || (shape[0] & SHAPE_CODE_MASK) == CODE_DXT5)) ||
				lib_A59820_00A26540(shape + SHAPE_HEADER_BYTES) || lib_A59850_00A26540(shape + SHAPE_HEADER_BYTES))
				bpp = 8;
			else
				bpp = 4;
			blocks = true;
		}

		levels = lib_A262B0_00A26540(shape, 0, platform);
		bytes = SHAPE_HEADER_BYTES;
		while (levels--) {
			if (((shape[0] & SHAPE_COMPRESSED) && lib_A597C0_00A26540(shape + SHAPE_HEADER_BYTES)) || isDxt) {
				if (platform == 5)
					bytes += ROUND_UP(MAX(ROUND_UP(width, 8), 4) * bpp * MAX(ROUND_UP(height, 8), 4) / 8, 16);
				else
					bytes += ROUND_UP(MAX(width, 4) * bpp * MAX(height, 4) / 8, 16);
				if (levels == 0 && !isDxt)
					bytes += 8;
				blocks = true;
			} else if ((shape[0] & SHAPE_COMPRESSED) && lib_A42840_00A26540(shape + SHAPE_HEADER_BYTES)) {
				int imageWidth, imageHeight, alphaBits, quality;

				// The stored size replaces the bytes counted so far.
				if (lib_A427A0_00A26540(shape + SHAPE_HEADER_BYTES, &imageWidth, &imageHeight, &alphaBits, &quality, &bytes))
					bytes += SHAPE_HEADER_BYTES;
			} else if ((platform == 5 || platform == 6) &&
				(lib_A2DEA0_00A26540(shape + 0xc, 2, platform) & SHAPE_SWIZZLED) && !blocks) {
				int paddedWidth, paddedHeight, rows, rowBytes;

				if (platform == 5)
					lib_A2CDE0_00A26540(&paddedWidth, &paddedHeight, width, height, bpp);
				else if (platform == 6)
					lib_A2CE50_00A26540(&paddedWidth, &paddedHeight, width, height, bpp);
				rows = paddedHeight;
				rowBytes = lib_A25EA0_00A26540(paddedWidth, bpp, platform);
				bytes += rowBytes * rows;
			} else {
				bytes += lib_A25EA0_00A26540(width, bpp, platform) * height;
			}
			if (width > 1)
				width >>= 1;
			if (height > 1)
				height >>= 1;
		}
		break;
	}
	case 3:
		bytes = lib_A2DEA0_00A26540(shape + 4, 4, platform) * 8 + 8;
		break;
	case 4:
		bytes = lib_A2DEA0_00A26540(shape + 4, 4, platform) + 8;
		break;
	case 5:
		bytes = lib_A2DEA0_00A26540(shape + 4, 4, platform) * 4 + 8;
		break;
	case 6:
		bytes = 12;
		break;
	case 7:
		bytes = strlen((char *)shape + 4) + 5;
		break;
	case 8:
		bytes = 16;
		break;
	}
	return bytes;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
