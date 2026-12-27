// flags: icl
// Origin: Gimex, the EA image library that is linked into the game (pngread.c).
#include <string.h>

// From libpng 1.0.5's png.h.
typedef struct png_struct_def png_struct;
struct png_color { unsigned char red, green, blue; };
struct png_text;
struct png_color_16;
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
#define PNG_COLOR_TYPE_GRAY 0
#define PNG_COLOR_MASK_ALPHA 4
#define PNG_COLOR_TYPE_PALETTE 3
#define PNG_COLOR_TYPE_RGB 2
#define PNG_COLOR_TYPE_RGB_ALPHA 6
#define PNG_COLOR_TYPE_GRAY_ALPHA 4

struct PngReader {
	png_struct *png;
	png_info *info;
};

struct GINSTANCE {
	int signature, size, frames, framenum;
	void *gstream;
	PngReader *gref;
};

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

int png_get_text_A15D30(png_struct *png, png_info *info, png_text **text, int *numText);
unsigned int png_get_x_pixels_per_meter_A15D00(png_struct *png, png_info *info);
unsigned int png_get_tRNS_A15D70(png_struct *png, png_info *info, unsigned char **trans, int *numTrans, png_color_16 **transValues);
void *__stdcall Alloc_90CD3D(int bytes);
bool __stdcall Free_90CD4A(void *memory);

#pragma code_seg(".text$00A0E640")
// Returns a new description of the PNG image that PNG_open has read the header of, or 0.
GINFO *__stdcall PNG_info(GINSTANCE *instance, int frame)
{
	int originalbpp = 32;
	bool hasAlpha = false;
	PngReader *reader = instance->gref;
	GINFO *ginfo = 0;
	int depth;
	int numText;
	int i;

	ginfo = static_cast<GINFO *>(Alloc_90CD3D(sizeof(GINFO)));
	if (ginfo) {
		memset(ginfo, 0, sizeof(GINFO));
		switch (reader->info->color_type) {
		case PNG_COLOR_TYPE_GRAY:
		case PNG_COLOR_TYPE_PALETTE:
			originalbpp = reader->info->bit_depth < 8 ? reader->info->bit_depth : 8;
			break;
		case PNG_COLOR_TYPE_RGB:
			originalbpp = 24;
			break;
		case PNG_COLOR_TYPE_GRAY_ALPHA:
		case PNG_COLOR_TYPE_RGB_ALPHA:
			originalbpp = 32;
			break;
		}
		depth = reader->info->color_type == PNG_COLOR_TYPE_PALETTE ? 8 : reader->info->bit_depth;
		if (reader->info->color_type & PNG_COLOR_MASK_ALPHA)
			hasAlpha = true;
		ginfo->signature = 'PNG';
		ginfo->size = sizeof(GINFO);
		ginfo->version = 0x159;
		ginfo->framenum = 0;
		ginfo->width = reader->info->width;
		ginfo->height = reader->info->height;
		ginfo->framesize = 0;
		ginfo->subtype = 0;
		ginfo->packed = 0;
		ginfo->quality = 100;
		ginfo->alphabits = hasAlpha ? depth : 0;
		ginfo->redbits = depth;
		ginfo->greenbits = depth;
		ginfo->bluebits = depth;
		ginfo->centerx = 0;
		ginfo->centery = 0;
		ginfo->defaultx = 0;
		ginfo->defaulty = 0;
		ginfo->numhotspots = 0;
		ginfo->framename[0] = 0;
		ginfo->bpp = originalbpp <= 8 ? 8 : 32;
		ginfo->originalbpp = originalbpp;
		ginfo->numcolours = 0;
		// This stores libpng's text pointer in the comment field, not the text itself.
		png_get_text_A15D30(reader->png, reader->info, reinterpret_cast<png_text **>(ginfo->comment), &numText);
		ginfo->dpi = png_get_x_pixels_per_meter_A15D00(reader->png, reader->info) / 25.4f;
		if (originalbpp <= 8) {
			if (reader->info->color_type == PNG_COLOR_TYPE_GRAY) {
				ginfo->numcolours = 1 << originalbpp;
				for (i = 0; i < ginfo->numcolours; i++) {
					unsigned char level = i * 255 / (ginfo->numcolours - 1);
					ginfo->colourtbl[i].r = level;
					ginfo->colourtbl[i].g = level;
					ginfo->colourtbl[i].b = level;
					ginfo->colourtbl[i].a = 0xff;
				}
			} else {
				ginfo->numcolours = reader->info->num_palette;
				if (reader->info->num_palette == 0) {
					Free_90CD4A(ginfo);
					ginfo = 0;
				} else {
					unsigned char *trans = 0;
					png_color_16 *transValues = 0;
					int numTrans = 0;

					if (png_get_tRNS_A15D70(reader->png, reader->info, &trans, &numTrans, &transValues))
						ginfo->alphabits = 8;
					else
						trans = 0;
					for (i = 0; i < ginfo->numcolours; i++) {
						ginfo->colourtbl[i].r = reader->info->palette[i].red;
						ginfo->colourtbl[i].g = reader->info->palette[i].green;
						ginfo->colourtbl[i].b = reader->info->palette[i].blue;
						if (trans && i < numTrans)
							ginfo->colourtbl[i].a = trans[i];
						else
							ginfo->colourtbl[i].a = 0xff;
					}
				}
			}
		}
	}
	return ginfo;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
