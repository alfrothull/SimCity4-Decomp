// flags: icl
#include <string.h>

// One page holds 128x64 8-bit pixels, or 32 rows of 256 bytes on the 32-bit side.
#define PAGE8_WIDTH   128
#define PAGE8_HEIGHT  64
#define PAGE32_PITCH  256
#define PAGE32_HEIGHT 32
#define PAGE_BYTES    0x2000

int lib_A2CFF0_00A2D2A0(int width, int height, unsigned char *src, unsigned char *dst);

#pragma code_seg(".text$00A2D2A0")
// Rearranges an image in the 32-bit page layout page by page back to 8-bit pixels.
int lib_A2D2A0_00A2D2A0(unsigned char *src, unsigned char *dst, int width, int height)
{
	unsigned char srcPage[PAGE_BYTES];
	unsigned char dstPage[PAGE_BYTES];
	int pagesWide, pagesHigh;
	int srcRowBytes, dstRowBytes;
	int srcRows, dstRows;
	int pageX, pageY, row;
	unsigned char *from, *to;

	memset(srcPage, 0, PAGE_BYTES);
	memset(dstPage, 0, PAGE_BYTES);

	pagesWide = (width - 1) / PAGE8_WIDTH + 1;
	pagesHigh = (height - 1) / PAGE8_HEIGHT + 1;

	// An image of a single page may be smaller than the page.
	if (pagesWide == 1) {
		srcRowBytes = width * 2;
		dstRowBytes = width;
	} else {
		srcRowBytes = PAGE32_PITCH;
		dstRowBytes = PAGE8_WIDTH;
	}
	if (pagesHigh == 1) {
		srcRows = height / 2;
		dstRows = height;
	} else {
		srcRows = PAGE32_HEIGHT;
		dstRows = PAGE8_HEIGHT;
	}

	for (pageY = 0; pageY < pagesHigh; pageY++) {
		for (pageX = 0; pageX < pagesWide; pageX++) {
			from = src + srcRowBytes * pagesWide * srcRows * pageY + srcRowBytes * pageX;
			to = srcPage;
			for (row = 0; row < srcRows; row++) {
				memcpy(to, from, srcRowBytes);
				from += srcRowBytes * pagesWide;
				to += PAGE32_PITCH;
			}

			lib_A2CFF0_00A2D2A0(PAGE8_WIDTH, PAGE8_HEIGHT, srcPage, dstPage);

			to = dst + dstRowBytes * pagesWide * dstRows * pageY + dstRowBytes * pageX;
			from = dstPage;
			for (row = 0; row < dstRows; row++) {
				memcpy(to, from, dstRowBytes);
				to += dstRowBytes * pagesWide;
				from += PAGE8_WIDTH;
			}
		}
	}
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
