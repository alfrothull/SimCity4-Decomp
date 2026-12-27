// flags: icl

// Each of these converts a 2x2 block of BGRA pixels, writes to dst and returns the next position in dst.
// Luma: two values in this row and two in the row dstWidth below.
unsigned char *lib_A1FE40_00A204C0(unsigned char *dst, unsigned char *topLeft, unsigned char *topRight,
	unsigned char *bottomLeft, unsigned char *bottomRight, int lumaOption, int width);
// Chroma: one value.
unsigned char *lib_A20060_00A204C0(unsigned char *dst, unsigned char *topLeft, unsigned char *topRight,
	unsigned char *bottomLeft, unsigned char *bottomRight, int option);
unsigned char *lib_A201F0_00A204C0(unsigned char *dst, unsigned char *topLeft, unsigned char *topRight,
	unsigned char *bottomLeft, unsigned char *bottomRight, int option);
// Swizzles the three planes. The callee does not read its last argument.
void lib_A20380_00A204C0(unsigned char *planes, int width, int height, int mask, int platform, int unused);

#define SHAPE_SWIZZLED  0x2000
#define PLATFORM_PADDED 5
#define PIXEL_BYTES     4
// One luma byte for each pixel and two chroma bytes for each 2x2 block.
#define PLANAR_BYTES(width, height) ((double)(width) * (double)(height) * 3.0 / 2.0)

struct ImageInfo_00A204C0 {
	char pad_0x00[0x10];
	int width;
	int height;
};
#pragma code_seg(".text$00A204C0")
// Converts a BGRA image to planar luma and chroma at half the size. Returns the bytes of the three planes.
int lib_A204C0_00A204C0(ImageInfo_00A204C0 *info, int stride, unsigned char *src, unsigned char *planes, int lumaOption,
	int chromaOption1, int chromaOption2, int flags, int platform, int mask, int unused, int paddedWidth, int paddedHeight)
{
	int width = info->width;
	int height = info->height;
	unsigned char *dst;
	int planarBytes;
	int lastRow;
	int x, y;

	planarBytes = (int)PLANAR_BYTES(info->width, info->height);
	if (platform == PLATFORM_PADDED && (flags & SHAPE_SWIZZLED))
		planarBytes = (int)PLANAR_BYTES(paddedWidth, paddedHeight);

	dst = planes;
	for (y = 0, lastRow = height - 1; y < lastRow; y += 2) {
		unsigned char *top = src + y * stride;
		unsigned char *bottom = top + stride;

		for (x = 0; x < width; x += 2) {
			dst = lib_A1FE40_00A204C0(dst, top, top + PIXEL_BYTES, bottom, bottom + PIXEL_BYTES, lumaOption, width);
			top += 2 * PIXEL_BYTES;
			bottom += 2 * PIXEL_BYTES;
		}
		if (platform == PLATFORM_PADDED && (flags & SHAPE_SWIZZLED))
			dst += paddedWidth;
		else
			dst += width;
	}
	for (y = 0; y < lastRow; y += 2) {
		unsigned char *top = src + y * stride;
		unsigned char *bottom = top + stride;

		for (x = 0; x < width; x += 2) {
			dst = lib_A20060_00A204C0(dst, top, top + PIXEL_BYTES, bottom, bottom + PIXEL_BYTES, chromaOption1);
			top += 2 * PIXEL_BYTES;
			bottom += 2 * PIXEL_BYTES;
		}
	}
	for (y = 0; y < lastRow; y += 2) {
		unsigned char *top = src + y * stride;
		unsigned char *bottom = top + stride;

		for (x = 0; x < width; x += 2) {
			dst = lib_A201F0_00A204C0(dst, top, top + PIXEL_BYTES, bottom, bottom + PIXEL_BYTES, chromaOption2);
			top += 2 * PIXEL_BYTES;
			bottom += 2 * PIXEL_BYTES;
		}
	}

	if (flags & SHAPE_SWIZZLED) {
		if (platform == PLATFORM_PADDED)
			lib_A20380_00A204C0(planes, paddedWidth, paddedHeight, mask, platform, unused);
		else
			lib_A20380_00A204C0(planes, width, height, mask, platform, unused);
	}
	return planarBytes;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
