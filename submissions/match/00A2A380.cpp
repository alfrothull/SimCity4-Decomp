// flags: icl
bool __stdcall Gimex_Free_90CD4A(void *memory);

// Properties of a shape file image; platform is the machine the file was made for.
int lib_A25FF0_00A2A380(char *shape, int platform);
unsigned int lib_A2DEA0_00A2A380(char *field, int size, int platform);
int lib_A25EA0_00A2A380(int width, int bpp, int platform);
// Whether the pixels are stored in the platform's own layout.
int lib_A29080_00A2A380(char *shape, int platform, int width, int height, int bpp);

// Tests for the two kinds of compressed data.
int __stdcall lib_A597C0_00A2A380(unsigned char *data);
int lib_A42840_00A2A380(unsigned char *data);

// Image size padded to whole blocks (platform 5) or pages (platform 6).
void lib_A2CDE0_00A2A380(int *paddedWidth, int *paddedHeight, int width, int height, int bpp);
void lib_A2CE50_00A2A380(int *paddedWidth, int *paddedHeight, int width, int height, int bpp);

// Whole-image converters.
void lib_A2A000_00A2A380(unsigned char *src, int code, unsigned char *dst, int blockCompressed, int dstRowBytes,
	int width, int height);
void lib_A42260_00A2A380(unsigned char *dst, int dstRowBytes, unsigned char *src, int width, int height, int flags);
void lib_A29D90_00A2A380(unsigned char *dst, int dstRowBytes, unsigned char *src, int width, int height, int code,
	int platform, int unpack);
void lib_A29910_00A2A380(unsigned char *dst, int dstRowBytes, unsigned char *src, int width, int height);
// Returns a new buffer with the image in plain rows, or 0.
unsigned char *lib_A29130_00A2A380(unsigned char *src, int clearRowBytes, int rowBytes, int bpp, int code,
	int platform, int width, int height);
// Reads one pixel and moves both byte positions.
void lib_A2A790_00A2A380(int code, int *dstPos, int *srcPos, unsigned char *dst, unsigned char *src, int *x);

#define SHAPE_HEADER_SIZE 0x10
#define SHAPE_COMPRESSED  0x80
#define SHAPE_CODE_MASK   0x7f

#pragma code_seg(".text$00A2A380")
// Decodes the image of a shape into dst, whose rows are dstRowBytes apart. Always returns 1.
int lib_A2A380_00A2A380(char *shape, unsigned char *dst, int dstRowBytes, int platform)
{
	unsigned char *plain = 0;
	int bpp, width, height, code, rowBytes;
	int blockCompressed, rearranged;
	int x, y;
	int paddedHeight, paddedWidth;
	int dstPos, srcPos, dstRow, srcRow;
	int blockWidth, blockHeight;
	unsigned int size;
	unsigned char *data;

	bpp = lib_A25FF0_00A2A380(shape, platform);
	width = lib_A2DEA0_00A2A380(shape + 4, 2, platform);
	height = lib_A2DEA0_00A2A380(shape + 6, 2, platform);
	code = lib_A2DEA0_00A2A380(shape, 1, platform) & SHAPE_CODE_MASK;
	data = (unsigned char *)shape + SHAPE_HEADER_SIZE;
	blockCompressed = (code >= 0x60 && code <= 0x62) || code == 0x1e ? 1 : 0;
	rowBytes = lib_A25EA0_00A2A380(width, bpp, platform);

	if (!((*(unsigned char *)shape & SHAPE_COMPRESSED) && (unsigned char)lib_A597C0_00A2A380(data)) &&
		!blockCompressed) {
		if ((*shape & SHAPE_COMPRESSED) && lib_A42840_00A2A380(data)) {
			// The data starts with its own header; store the decoded size there.
			blockWidth = (width + 3) & ~3;
			blockHeight = (height + 3) & ~3;
			size = blockWidth * blockHeight * 4;
			data[2] = (unsigned char)(size >> 16);
			data[3] = (unsigned char)(size >> 8);
			data[4] = (unsigned char)size;
			lib_A42260_00A2A380(dst, dstRowBytes, data, width, height, 0);
			return 1;
		}
		if ((*shape & SHAPE_CODE_MASK) == 0x1c || (*shape & SHAPE_CODE_MASK) == 0x6c) {
			lib_A29D90_00A2A380(dst, dstRowBytes, data, width, height, code, platform,
				lib_A29080_00A2A380(shape, platform, width, height, bpp));
			return 1;
		}
		if ((*shape & SHAPE_CODE_MASK) == 0x68 || (*shape & SHAPE_CODE_MASK) == 0x63) {
			lib_A29910_00A2A380(dst, dstRowBytes, data, width, height);
			return 1;
		}

		rearranged = lib_A29080_00A2A380(shape, platform, width, height, bpp);
		dstRow = 0;
		srcRow = 0;
		if (rearranged) {
			if (platform == 5 || platform == 6) {
				if (platform == 5)
					lib_A2CDE0_00A2A380(&paddedWidth, &paddedHeight, width, height, bpp);
				else
					lib_A2CE50_00A2A380(&paddedWidth, &paddedHeight, width, height, bpp);
				rowBytes = lib_A25EA0_00A2A380(paddedWidth, bpp, platform);
				plain = lib_A29130_00A2A380(data, dstRowBytes, rowBytes, bpp, code, platform, paddedWidth,
					paddedHeight);
			} else {
				plain = lib_A29130_00A2A380(data, dstRowBytes, rowBytes, bpp, code, platform, width, height);
			}
		}
		if (!plain)
			rearranged = 0;

		for (y = 0; y < height; y++) {
			dstPos = dstRow;
			srcPos = srcRow;
			for (x = 0; x < width; x++) {
				if (rearranged)
					lib_A2A790_00A2A380(code, &dstPos, &srcPos, dst, plain, &x);
				else
					lib_A2A790_00A2A380(code, &dstPos, &srcPos, dst, data, &x);
			}
			srcRow += rowBytes;
			dstRow += dstRowBytes;
		}
		if (plain)
			Gimex_Free_90CD4A(plain);
		return 1;
	}
	lib_A2A000_00A2A380(data, code, dst, blockCompressed, dstRowBytes, width, height);
	return 1;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
