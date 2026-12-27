// flags: icl
// Origin: Gimex, the EA image library that is linked into the game (pngwrite.c).
#include <setjmp.h>

// From libpng 1.0.5's png.h: the fields up to the last one used here.
struct png_struct {
	jmp_buf jmpbuf;
};
struct png_color { unsigned char red, green, blue; };
struct png_info {
	unsigned int width;
	unsigned int height;
	unsigned int valid;
	unsigned int rowbytes;
	png_color *palette;
	unsigned short num_palette;
	unsigned short num_trans;
	unsigned char bit_depth;
	unsigned char color_type;
};
#define PNG_COLOR_MASK_ALPHA 4
#define PNG_COLOR_TYPE_GRAY 0
#define PNG_COLOR_TYPE_GRAY_ALPHA 4

typedef struct { unsigned char b, g, r, a; } ARGB;
struct GINFO {
	int signature, size, version, framenum, width, height, bpp, originalbpp, startcolour, numcolours;
	ARGB colourtbl[256];
	int subtype, packed, quality, framesize, alphabits, redbits, greenbits, bluebits;
	int centerx, centery, defaultx, defaulty, numhotspots;
	char framename[512];
	char comment[1024];
	int hotspottbl[1024][2];
	float dpi, fps;
	int reserved[3];
};

void *__stdcall Alloc_90CD3D(int bytes);
bool __stdcall Free_90CD4A(void *memory);
void png_write_image_A12B10(png_struct *png, unsigned char **rows);

#pragma code_seg(".text$00A0D8B0")
// Converts the image at 'src' to PNG rows and writes them. Returns 0 only after a libpng error.
int PNG_write_gimex(GINFO *ginfo, png_info *info, png_struct *png, unsigned char *src, int pitch)
{
	unsigned char **rows;
	int stride;
	unsigned char *buffer;
	int y;

	if (setjmp(png->jmpbuf) == 0) {
		rows = static_cast<unsigned char **>(Alloc_90CD3D(ginfo->height * sizeof(unsigned char *)));
		if (rows) {
			if (ginfo->bpp == 32) {
				if (info->color_type & PNG_COLOR_MASK_ALPHA)
					stride = ginfo->width * 4;
				else
					stride = ginfo->width * 3;
			} else {
				if (info->color_type & PNG_COLOR_MASK_ALPHA)
					stride = ginfo->width * 2;
				else
					stride = ginfo->width;
			}
			buffer = static_cast<unsigned char *>(Alloc_90CD3D(stride * ginfo->height));
			if (buffer) {
				for (y = 0; y < ginfo->height; y++)
					rows[y] = buffer + stride * y;
				for (y = 0; y < ginfo->height; y++) {
					unsigned char *dst;
					unsigned char *pixel;
					int x;

					if (ginfo->bpp == 32) {
						unsigned char *colour;
						dst = rows[y];
						colour = src + pitch * y;
						if (info->color_type & PNG_COLOR_MASK_ALPHA) {
							for (x = 0; x < ginfo->width; x++) {
								*dst++ = colour[2];
								*dst++ = colour[1];
								*dst++ = colour[0];
								*dst++ = colour[3];
								colour += 4;
							}
						} else {
							for (x = 0; x < ginfo->width; x++) {
								*dst++ = colour[2];
								*dst++ = colour[1];
								*dst++ = colour[0];
								colour += 4;
							}
						}
					} else {
						dst = rows[y];
						pixel = src + pitch * y;
						if (info->color_type == PNG_COLOR_TYPE_GRAY || info->color_type == PNG_COLOR_TYPE_GRAY_ALPHA) {
							int hasAlpha = info->color_type & PNG_COLOR_MASK_ALPHA;
							int bits = ginfo->originalbpp;
							int maxLevel;
							int half;
							if (bits < 1)
								bits = 1;
							if (bits > 8)
								bits = 8;
							if (bits == 1) {
								maxLevel = 1;
								half = 0;
							} else {
								maxLevel = (1 << bits) - 1;
								half = (1 << bits) >> 1;
							}
							for (x = 0; x < ginfo->width; x++) {
								*dst++ = (*pixel * 255 + half) / maxLevel;
								if (hasAlpha)
									*dst++ = ginfo->colourtbl[*pixel].a;
								pixel++;
							}
						} else {
							for (x = 0; x < ginfo->width; x++)
								*dst++ = *pixel++;
						}
					}
				}
				png_write_image_A12B10(png, rows);
				Free_90CD4A(buffer);
			}
			Free_90CD4A(rows);
		}
		return 1;
	}
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
