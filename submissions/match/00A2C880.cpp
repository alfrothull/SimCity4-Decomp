// flags: icl
#include <string.h>

// One page holds 128x128 4-bit pixels, or 32 rows of 256 bytes on the 32-bit side.
#define PAGE4_WIDTH   128
#define PAGE4_HEIGHT  128
#define PAGE4_PITCH   64
#define PAGE32_PITCH  256
#define PAGE32_HEIGHT 32
#define PAGE_BYTES    0x2000

int lib_A2C5C0_00A2C880(int width, int height, unsigned char *src, unsigned char *dst);

#pragma code_seg(".text$00A2C880")
// Rearranges a 4-bit image page by page into the 32-bit page layout.
int lib_A2C880_00A2C880(unsigned char *src, unsigned char *dst, int width, int height)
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

	// An image of a single page may be smaller than the page. The output is
	// turned: its row count follows the width and its row size the height.
	if (pagesWide == 1) {
		srcRowBytes = width / 2;
		dstRows = width / 4;
	} else {
		srcRowBytes = PAGE4_PITCH;
		dstRows = PAGE32_HEIGHT;
	}
	if (pagesHigh == 1) {
		srcRows = height;
		dstRowBytes = height * 2;
	} else {
		srcRows = PAGE4_HEIGHT;
		dstRowBytes = PAGE32_PITCH;
	}

	for (pageY = 0; pageY < pagesHigh; pageY++) {
		for (pageX = 0; pageX < pagesWide; pageX++) {
			from = src + srcRowBytes * pagesWide * srcRows * pageY + srcRowBytes * pageX;
			to = srcPage;
			for (row = 0; row < srcRows; row++) {
				memcpy(to, from, srcRowBytes);
				from += srcRowBytes * pagesWide;
				to += PAGE4_PITCH;
			}

			lib_A2C5C0_00A2C880(PAGE4_WIDTH, PAGE4_HEIGHT, srcPage, dstPage);

			to = dst + dstRows * pagesWide * dstRowBytes * pageY + dstRowBytes * pageX;
			from = dstPage;
			for (row = 0; row < dstRows; row++) {
				memcpy(to, from, dstRowBytes);
				to += dstRowBytes * pagesWide;
				from += PAGE32_PITCH;
			}
		}
	}
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
