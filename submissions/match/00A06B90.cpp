// flags: icl
// Origin: Gimex, the EA image library that is linked into the game; the GIF file record follows giflib (gif_lib.h), which Gimex adapts.
// GIF_write (cmn\gifwrite.cpp): appends one frame to a GIF stream opened by GIF_wopen.
#include <string.h>
typedef struct { unsigned char b, g, r, a; } ARGB;
typedef struct {
	int signature, size, version, framenum, width, height, bpp, originalbpp, startcolour, numcolours;
	ARGB colourtbl[256];
	int subtype, packed, quality, framesize, alphabits, redbits, greenbits, bluebits;
	int centerx, centery, defaultx, defaulty, numhotspots;
	char framename[512];
	char comment[1024];
	int hotspottbl[1024][2];
	float dpi, fps;
	int reserved[3];
} GINFO;
struct GifFile {
	int width, height, colorRes, bpp, background;
	int left, top, imageWidth, imageHeight, interlace, imageBpp;
	int transparent, delay, disposal;
	unsigned int streamPos;
	void *colorMap, *imageColorMap;
	int frames;
	void *writer;
};
struct GifWriteRef { int screenPos, width, height; GifFile *gif; };
typedef struct { int signature, size, frames, framenum; void *gstream; GifWriteRef *gref; } GINSTANCE;
#define max(a, b) (((a) > (b)) ? (a) : (b))
#define min(a, b) (((a) < (b)) ? (a) : (b))
extern "C" {
void *__stdcall Gimex_Alloc_90CD3D(unsigned int size);
bool __stdcall Gimex_Free_90CD4A(void *block);
int __stdcall Gimex_Seek_90CDB3(void *stream, __int64 pos);
int __stdcall Gimex_Tell_90CDDA(void *stream);
int lib_A06120(GifFile *gif, int width, int height, int colorRes, int background, int bpp, unsigned char *colours);
int lib_A065B0(GifFile *gif, int flags, int delay, int transparent);
int lib_A06690(int width, int height, void *stream, int endPos, int screenPos);
int lib_A062A0(GifFile *gif, int left, int top, int width, int height, int interlace, int bpp, unsigned char *colours);
int lib_A064B0(GifFile *gif, unsigned char *line, int len);
}
// Stores a palette entry as the three bytes of a GIF colour table.
__forceinline void StoreGifColour(unsigned char *colours, const GINFO *info, int i)
{
	colours[i * 3] = info->colourtbl[i].r;
	colours[i * 3 + 1] = info->colourtbl[i].g;
	colours[i * 3 + 2] = info->colourtbl[i].b;
}
#pragma code_seg(".text$00A06B90")
int __stdcall GIF_write_A06B90(GINSTANCE *gx, const GINFO *info, void *image, int rowbytes)
{
	int ok = 0;
	unsigned char *row = (unsigned char *)image;
	GifWriteRef *ref = gx->gref;
	if (info->bpp <= 8) {
		GifFile *gif = ref->gif;
		if (gif) {
			unsigned char *line = (unsigned char *)Gimex_Alloc_90CD3D(info->width);
			if (line) {
				ok = 1;
				if (gx->framenum == -1) {
					gif->transparent = -1;
					Gimex_Seek_90CDB3(gx->gstream, gif->streamPos);
					unsigned char colours[256 * 3];
					memset(colours, 0, sizeof(colours));
					for (int i = 0; i < info->numcolours; i++) {
						StoreGifColour(colours, info, i);
						if (info->alphabits && info->colourtbl[i].a < 0x40 && gif->transparent < 0)
							gif->transparent = i;
					}
					if (!lib_A06120(gif, info->width, info->height, info->originalbpp,
					                         max(0, gif->transparent), info->originalbpp, colours))
						ok = 0;
					ref->height = info->height;
					ref->width = info->width;
					gif->streamPos = Gimex_Tell_90CDDA(gx->gstream);
				}
				Gimex_Seek_90CDB3(gx->gstream, gif->streamPos);
				int transparent = gif->transparent;
				int flags = transparent >= 0 ? 1 : 0;
				flags |= 8;
				int delay = 10;
				if (info->fps != 0.0f)
					delay = max(0, min(6000, (int)(100.0f / info->fps + 0.5f)));
				if (transparent >= 0 || info->fps != 0.0f) {
					if (!lib_A065B0(gif, flags, delay, transparent)) ok = 0;
				}
				if (info->width > ref->width || info->height > ref->height) {
					if (!lib_A06690(info->width, info->height, gx->gstream,
					                         Gimex_Tell_90CDDA(gx->gstream), ref->screenPos))
						ok = 0;
					ref->width = info->width;
					ref->height = info->height;
				}
				if (!lib_A062A0(gif, info->defaultx, info->defaulty, info->width, info->height, 0,
				                         info->originalbpp, 0))
					ok = 0;
				for (int y = 0; y < info->height && ok; y++) {
					for (int x = 0; x < info->width; x++) {
						int index = row[x];
						line[x] = index;
						if (info->colourtbl[index].a < 0x40 && gif->transparent >= 0)
							line[x] = gif->transparent;
					}
					if (!lib_A064B0(gif, line, info->width)) ok = 0;
					row += rowbytes;
				}
				Gimex_Free_90CD4A(line);
				gif->streamPos = Gimex_Tell_90CDDA(gx->gstream);
				gx->framenum++;
			}
		}
	}
	return ok;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
