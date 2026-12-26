// flags: icl
#include <string.h>

void *__stdcall Gimex_Alloc_90CD3D(unsigned int size);
bool __stdcall Gimex_Free_90CD4A(void *block);

// Whole-image routines: every one takes (src, dst, width, height).
int lib_A2C0F0_00A1EDC0(unsigned char *src, unsigned char *dst, int width, int height);
int lib_A2C880_00A1EDC0(unsigned char *src, unsigned char *dst, int width, int height);
int lib_A2CB70_00A1EDC0(unsigned char *src, unsigned char *dst, int width, int height);
// Index in the plain image of the pixel stored at (x, y) of the bit-interleaved layout.
int lib_A2CD40_00A1EDC0(int x, int y, int width, int height);
// Byte offset of pixel (x, y) in the tiled layout.
int lib_A2CEB0_00A1EDC0(int x, int y, int width, int bpp);

// Storage formats
#define STORE_INTERLEAVED   2
#define STORE_TILED         5
#define STORE_PAGED         6
#define STORE_INTERLEAVED_B 8

// Pixel codes
#define CODE_TILED32_A 0x16
#define CODE_TILED32_B 0x1e
#define IS_4BIT_CODE(code) ((code) == 0x40 || (code) == 0x79 || (code) == 0x7a)

#pragma code_seg(".text$00A1EDC0")
// Returns a new buffer with the plain image rearranged into the given storage layout. Returns 0 when
// there is no memory or the layout cannot hold the image (24 bits per pixel in pages).
unsigned char *lib_A1EDC0_00A1EDC0(unsigned char *src, int width, int height, int bpp, int code,
	int storage, int rowBytes)
{
	int pixelBytes = 1;
	int srcRow = 0;
	int dstRow = 0;
	int imageBytes = rowBytes * height;
	unsigned char *dst;
	int x, y;
	int srcPos, dstPos;
	int pixel, srcX, srcY;
	unsigned char nibbles;

	dst = (unsigned char *)Gimex_Alloc_90CD3D(imageBytes + 16);
	if (!dst)
		return 0;
	memset(dst, 0, imageBytes + 16);

	if (storage == STORE_PAGED) {
		if (bpp == 8) {
			lib_A2C0F0_00A1EDC0(src, dst, width, height);
		} else if (bpp == 4) {
			lib_A2C880_00A1EDC0(src, dst, width, height);
		} else if (bpp == 16 || bpp == 15) {
			lib_A2CB70_00A1EDC0(src, dst, width, height);
		} else if (bpp == 32) {
			memcpy(dst, src, imageBytes);
		} else if (bpp == 24) {
			Gimex_Free_90CD4A(dst);
			return 0;
		}
	} else if (storage == STORE_TILED || storage == STORE_INTERLEAVED || storage == STORE_INTERLEAVED_B) {
		if (bpp <= 8)
			pixelBytes = 1;
		else if (bpp <= 16)
			pixelBytes = 2;
		else if (bpp <= 24)
			pixelBytes = 3;
		else if (bpp <= 32)
			pixelBytes = 4;

		for (y = 0; y < height; y++) {
			srcPos = srcRow;
			dstPos = dstRow;
			for (x = 0; x < width; x++) {
				if (storage == STORE_TILED) {
					dstPos = lib_A2CEB0_00A1EDC0(x, y, width, bpp);
				} else if (storage == STORE_INTERLEAVED || storage == STORE_INTERLEAVED_B) {
					pixel = lib_A2CD40_00A1EDC0(x, y, width, height);
					srcY = pixel / width;
					srcX = pixel % width;
					if (IS_4BIT_CODE(code))
						srcPos = srcY * rowBytes + srcX / 2;
					else
						srcPos = srcY * rowBytes + srcX * pixelBytes;
				}

				if (storage == STORE_TILED && (code == CODE_TILED32_A || code == CODE_TILED32_B)) {
					// The two halves of the pixel lie 32 bytes apart.
					dst[dstPos] = src[srcPos];
					dst[dstPos + 1] = src[srcPos + 1];
					dst[dstPos + 0x20] = src[srcPos + 2];
					dst[dstPos + 0x21] = src[srcPos + 3];
				} else if (IS_4BIT_CODE(code)) {
					nibbles = src[srcPos];
					if (x & 1)
						dst[dstPos] |= nibbles & 0xf0;
					else
						dst[dstPos] |= nibbles & 0x0f;
				} else {
					memcpy(dst + dstPos, src + srcPos, pixelBytes);
				}

				// Two 4-bit pixels share a byte.
				if (bpp != 4 || (x & 1)) {
					srcPos += pixelBytes;
					dstPos += pixelBytes;
				}
			}
			dstRow += rowBytes;
			srcRow += rowBytes;
		}
	}
	return dst;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
