// flags: icl
#include <string.h>

struct ImageInfo {
	unsigned char pad_0x00[0x10];
	int width;
	int height;
};

// Where the converter stands in both images; it moves the two byte positions itself.
struct PixelCursor {
	int x;
	int y;
	int srcPos;
	int dstPos;
};

bool __stdcall Gimex_Free_90CD4A(void *memory);
// Bits per pixel of the shape's pixel code.
int lib_A1D610_00A1F160(unsigned char *shape, int platform);
// Bytes in one row, rounded up as the platform needs it.
int lib_A1D560_00A1F160(int width, int bpp, int platform);
// Converts one pixel to the given code and stores it.
int lib_A24C90_00A1F160(ImageInfo *info, unsigned char *src, unsigned char *dst, int *srcPos, int *dstPos,
	int code, int *x, int *y, int width, int height);
// Returns a new buffer with the plain image rearranged into the platform's storage layout, or 0.
unsigned char *lib_A1EDC0_00A1F160(unsigned char *src, int width, int height, int bpp, int code,
	int storage, int rowBytes);

#define FLAG_REARRANGE 0x2000
// Platforms that store the image at its padded size when it is rearranged.
#define IS_PADDED(platform) ((platform) == 5 || (platform) == 6)

#pragma code_seg(".text$00A1F160")
// Converts src to the shape's pixel code, writes it to dst and, if asked, rearranges it in place.
void WriteShapePixels_00A1F160(char *shape, unsigned char *dst, ImageInfo *info, unsigned char *src,
	int srcRowBytes, int platform, int flags, int paddedWidth, int paddedHeight)
{
	int bpp, width, height, rowBytes;
	int srcRow, dstRow;
	PixelCursor at;
	unsigned char *rearranged;

	bpp = lib_A1D610_00A1F160((unsigned char *)shape, platform);
	width = info->width;
	height = info->height;
	rowBytes = lib_A1D560_00A1F160(width, bpp, platform);
	if ((flags & FLAG_REARRANGE) && IS_PADDED(platform))
		rowBytes = lib_A1D560_00A1F160(paddedWidth, bpp, platform);
	if ((flags & FLAG_REARRANGE) && IS_PADDED(platform))
		memset(dst, 0, paddedHeight * rowBytes);
	else
		memset(dst, 0, rowBytes * height);

	srcRow = 0;
	dstRow = 0;
	for (at.y = 0; at.y < height; at.y++) {
		at.srcPos = srcRow;
		at.dstPos = dstRow;
		for (at.x = 0; at.x < width; at.x++)
			lib_A24C90_00A1F160(info, src, dst, &at.srcPos, &at.dstPos, *shape, &at.x, &at.y, width, height);
		dstRow += rowBytes;
		srcRow += srcRowBytes;
	}

	if (flags & FLAG_REARRANGE) {
		if (IS_PADDED(platform))
			rearranged = lib_A1EDC0_00A1F160(dst, paddedWidth, paddedHeight, bpp, *shape, platform, rowBytes);
		else
			rearranged = lib_A1EDC0_00A1F160(dst, width, height, bpp, *shape, platform, rowBytes);
		if (rearranged) {
			if (IS_PADDED(platform))
				memcpy(dst, rearranged, paddedHeight * rowBytes);
			else
				memcpy(dst, rearranged, rowBytes * height);
			Gimex_Free_90CD4A(rearranged);
		}
	}
}
// submitted: alfrothull; model claude-opus-5-6
