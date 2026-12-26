// flags: icl
#include <string.h>

// One page holds 128x128 4-bit pixels, or 32 rows of 256 bytes on the 32-bit side.
#define PAGE4_WIDTH   128
#define PAGE4_HEIGHT  128
#define PAGE4_PITCH   64
#define PAGE32_PITCH  256
#define PAGE32_HEIGHT 32
#define PAGE_BYTES    0x2000

int lib_A2D770_00A2DA20(int width, int height, unsigned char *src, unsigned char *dst);

#pragma code_seg(".text$00A2DA20")
// Rearranges an image in the 32-bit page layout page by page back to 4-bit pixels.
int lib_A2DA20_00A2DA20(unsigned char *src, unsigned char *dst, int width, int height)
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

	pagesWide = (width - 1) / PAGE4_WIDTH + 1;
	pagesHigh = (height - 1) / PAGE4_HEIGHT + 1;

	// An image of a single page may be smaller than the page. The input is
	// turned: its row size follows the height and its row count the width.
	if (pagesHigh == 1) {
		srcRowBytes = height * 2;
		dstRows = height;
	} else {
		srcRowBytes = PAGE32_PITCH;
		dstRows = PAGE4_HEIGHT;
	}
	if (pagesWide == 1) {
		srcRows = width / 4;
		dstRowBytes = width / 2;
	} else {
		srcRows = PAGE32_HEIGHT;
		dstRowBytes = PAGE4_PITCH;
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

			lib_A2D770_00A2DA20(PAGE4_WIDTH, PAGE4_HEIGHT, srcPage, dstPage);

			to = dst + dstRows * pagesWide * dstRowBytes * pageY + dstRowBytes * pageX;
			from = dstPage;
			for (row = 0; row < dstRows; row++) {
				memcpy(to, from, dstRowBytes);
				to += dstRowBytes * pagesWide;
				from += PAGE4_PITCH;
			}
		}
	}
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
