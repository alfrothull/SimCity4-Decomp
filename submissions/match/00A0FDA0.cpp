// flags: icl
// Origin: Gimex, the EA image library that is linked into the game (jpgread.c).
#include <string.h>

typedef struct { unsigned char b, g, r, a; } ARGB;

// The two libjpeg output colour spaces that need their own conversion (J_COLOR_SPACE).
enum { JCS_GRAYSCALE = 1, JCS_CMYK = 4 };

// Converts one CMYK pixel to red, green, blue.
void CmykToRgb_A0FD30(unsigned char *src, unsigned char *rgb);

#pragma code_seg(".text$00A0FDA0")
// Converts one decompressed JPEG scanline to 32-bit ARGB, or copies it when it is grayscale.
// isArgb is set for files that Gimex wrote itself with alpha: four bytes per pixel in the order a, r, g, b.
void ConvertScanline(unsigned char *src, unsigned char *dst, int width, int components, int colorSpace, int isArgb)
{
	int i;
	unsigned char rgb[3];
	ARGB *out = reinterpret_cast<ARGB *>(dst);

	if (isArgb) {
		for (i = 0; i < width; i++) {
			out[i].a = src[i * 4];
			out[i].r = src[i * 4 + 1];
			out[i].g = src[i * 4 + 2];
			out[i].b = src[i * 4 + 3];
		}
	} else {
		switch (colorSpace) {
		case JCS_CMYK:
			for (i = 0; i < width; i++) {
				CmykToRgb_A0FD30(src + i * 4, rgb);
				out[i].a = 0xff;
				out[i].r = rgb[0];
				out[i].g = rgb[1];
				out[i].b = rgb[2];
			}
			break;
		case JCS_GRAYSCALE:
			memcpy(dst, src, width);
			break;
		default:
			for (i = 0; i < width; i++) {
				out[i].a = 0xff;
				out[i].r = src[i * 3];
				out[i].g = src[i * 3 + 1];
				out[i].b = src[i * 3 + 2];
			}
			break;
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
