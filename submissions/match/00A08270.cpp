// flags: icl
// Origin: Gimex, the EA image library that is linked into the game (cmn\gifread.cpp).
#include <string.h>

struct GINSTANCE { int signature, size, frames, framenum; void *gstream; void *gref; };
struct ARGB { unsigned char b, g, r, a; };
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

struct GifColor { unsigned char red, green, blue; };
struct GifFile {
	int screenWidth, screenHeight, screenColorRes, screenBpp, screenBackground;
	int imageLeft, imageTop, imageWidth, imageHeight, imageInterlace, imageBpp;
	int transparentColor;	// -1: none
	int frameDelay;			// in 1/100 s
	int disposal;
	int field_0x38;
	GifColor *screenColorMap;
	GifColor *imageColorMap;
	int imageCount;
	void *privateData;
};

extern float g_ticksPerSecond_BBD298;	// 100.0
extern float g_defaultFps_BBD29C;		// 15.0

extern "C" void *__stdcall Alloc_90CD3D(int bytes);
extern "C" int CloseGif_A07530(GifFile *gif);
GifFile *OpenGifAtFrame_A07D30(void *stream, int frame, unsigned char *pixels, int pitch);

#pragma code_seg(".text$00A08270")
// Returns a new description of one frame of a GIF file, or 0.
GINFO *__stdcall GIF_info(GINSTANCE *instance, int frame)
{
	GINFO *info = 0;
	double fps;
	int numColors;
	int i;
	GifFile *gif = OpenGifAtFrame_A07D30(instance->gstream, frame, 0, 0);

	if (gif) {
		int width = gif->screenWidth;
		int height = gif->screenHeight;
		int transparentColor = gif->transparentColor;
		int bpp = gif->screenBpp;

		fps = g_defaultFps_BBD29C;
		if (gif->frameDelay)
			fps = g_ticksPerSecond_BBD298 / gif->frameDelay;
		if (bpp == 0)
			bpp = 8;
		numColors = (1 << bpp) > 256 ? 256 : (1 << bpp);
		if (frame < instance->frames) {
			info = static_cast<GINFO *>(Alloc_90CD3D(sizeof(GINFO)));
			if (info) {
				memset(info, 0, sizeof(GINFO));
				info->signature = '.GIF';
				info->size = sizeof(GINFO);
				info->version = 0x159;
				info->framenum = frame;
				info->width = width;
				info->height = height;
				info->subtype = gif->imageInterlace ? 1 : 0;
				info->packed = 1;
				info->quality = 100;
				if (transparentColor < 0)
					info->alphabits = 0;
				else
					info->alphabits = 1;
				info->redbits = 8;
				info->greenbits = 8;
				info->bluebits = 8;
				info->centerx = 0;
				info->centery = 0;
				info->defaultx = 0;
				info->defaulty = 0;
				info->numhotspots = 0;
				info->framename[0] = 0;
				info->bpp = 8;
				info->originalbpp = bpp;
				info->numcolours = numColors;
				info->fps = static_cast<float>(fps);
				if (gif->screenColorMap) {
					for (i = 0; i < numColors; i++) {
						info->colourtbl[i].a = i == transparentColor ? 0 : 255;
						info->colourtbl[i].r = gif->screenColorMap[i].red;
						info->colourtbl[i].g = gif->screenColorMap[i].green;
						info->colourtbl[i].b = gif->screenColorMap[i].blue;
					}
				} else {
					for (i = 0; i < 256; i++) {
						info->colourtbl[i].a = i == transparentColor ? 0 : 255;
						info->colourtbl[i].r = static_cast<unsigned char>(i);
						info->colourtbl[i].g = static_cast<unsigned char>(i);
						info->colourtbl[i].b = static_cast<unsigned char>(i);
					}
				}
			}
		}
		CloseGif_A07530(gif);
	}
	return info;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
