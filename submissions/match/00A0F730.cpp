// flags: icl
struct GimexColor {
	unsigned char blue;
	unsigned char green;
	unsigned char red;
	unsigned char alpha;
};

struct GimexInfo {
	unsigned char pad_0x00[0x18];
	int bpp;
	int originalBpp;
	int startColor;
	int numColors;
	GimexColor palette[256];
};

#pragma code_seg(".text$00A0F730")
// Converts one row of pixels (palette indexes or 32-bit colours) to samples for libjpeg:
// format 0 is CMYK (here alpha, red, green, blue), 1 is grey (the green channel), 2 is RGB.
void lib_A0F730_00A0F730(unsigned char *src, unsigned char *dst, int width, int format, GimexInfo *info)
{
	int i;

	switch (format) {
	case 2:
		if (info->bpp == 32) {
			for (i = 0; i < width; i++) {
				dst[0] = reinterpret_cast<GimexColor *>(src)->red;
				dst[1] = reinterpret_cast<GimexColor *>(src)->green;
				dst[2] = reinterpret_cast<GimexColor *>(src)->blue;
				src += 4;
				dst += 3;
			}
		} else {
			for (i = 0; i < width; i++) {
				dst[0] = info->palette[*src].red;
				dst[1] = info->palette[*src].green;
				dst[2] = info->palette[*src].blue;
				src++;
				dst += 3;
			}
		}
		break;
	case 1:
		if (info->bpp == 32) {
			for (i = 0; i < width; i++) {
				dst[0] = src[1];
				src += 4;
				dst++;
			}
		} else {
			for (i = 0; i < width; i++) {
				dst[0] = info->palette[*src].green;
				dst++;
				src++;
			}
		}
		break;
	case 0:
		if (info->bpp == 32) {
			for (i = 0; i < width; i++) {
				dst[0] = src[3];
				dst[1] = src[2];
				dst[2] = src[1];
				dst[3] = src[0];
				src += 4;
				dst += 4;
			}
		} else {
			for (i = 0; i < width; i++) {
				dst[0] = info->palette[*src].alpha;
				dst[1] = info->palette[*src].red;
				dst[2] = info->palette[*src].green;
				dst[3] = info->palette[*src].blue;
				src++;
				dst += 4;
			}
		}
		break;
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
