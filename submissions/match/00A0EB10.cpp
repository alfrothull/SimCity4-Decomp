// flags: icl
// Gimex cmn\ijlwrite.cpp: writes a 32-bit picture as a JPEG through the Intel JPEG library.
#include <string.h>

struct ARGB { unsigned char b, g, r, a; };
struct GINSTANCE { int signature, size, frames, framenum; void *gstream; void *gref; };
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

// The property block shared with the JPEG library; only the fields used here are named.
struct IjlProperties {
	int field_0x00;
	unsigned char *dibBytes;
	int dibWidth, dibHeight, dibPadBytes, dibChannels, dibColour;
	int field_0x1c, field_0x20;
	void *jpegBytes;
	int jpegSize, jpegWidth, jpegHeight, jpegChannels, jpegColour, jpegSubsampling;
	int field_0x40, field_0x44, field_0x48, field_0x4c;
	int quality;
	char pad_0x54[0x4e50 - 0x54];
	int hasDensity;
	unsigned short version;
	unsigned char densityUnits;
	unsigned short xDensity, yDensity;
	const char *comment;
	unsigned short commentSize;
	int field_0x4e64;
};

extern int (__stdcall *ijlInit_BB88CC_00A0EB10)(IjlProperties *props);
extern int (__stdcall *ijlWrite_BB88D4_00A0EB10)(IjlProperties *props, int mode);
extern int (__stdcall *ijlFree_BB88D8_00A0EB10)(IjlProperties *props);
int LoadIjl_A0EE50_00A0EB10();
int __stdcall JPG_Write_A0FAA0_00A0EB10(GINSTANCE *instance, const GINFO *info, const unsigned char *pixels, int pitch);
extern "C" {
void *__stdcall Gimex_Alloc_90CD3D_00A0EB10(int size);
bool __stdcall Gimex_Free_90CD4A_00A0EB10(void *memory);
int __stdcall Gimex_Write_90CD8C_00A0EB10(void *stream, const void *src, int size);
}

#pragma code_seg(".text$00A0EB10")
int __stdcall IJL_Write_00A0EB10(GINSTANCE *instance, const GINFO *info, const unsigned char *pixels, int pitch)
{
	int x, y;
	int quality = info->packed ? info->quality : 100;
	int ok = 0;

	if (info->bpp > 8) {
		if (LoadIjl_A0EE50_00A0EB10()) {
			unsigned char *rgb = static_cast<unsigned char *>(Gimex_Alloc_90CD3D_00A0EB10(info->width * 3 * info->height));
			if (rgb) {
				unsigned char *dst = rgb;
				for (y = 0; y < info->height; y++) {
					const unsigned char *src = pixels + y * pitch;
					for (x = 0; x < info->width; x++) {
						dst[0] = src[0];
						dst[1] = src[1];
						dst[2] = src[2];
						src += 4;
						dst += 3;
					}
				}
				int size = static_cast<int>(info->width * 3 * info->height * 1.1f + 1024.0f);
				char *buffer = static_cast<char *>(Gimex_Alloc_90CD3D_00A0EB10(size));
				if (buffer) {
					IjlProperties props;
					strcpy(buffer, "jpeg buffer");
					memset(&props, 0, sizeof(props));
					if (ijlInit_BB88CC_00A0EB10(&props) == 0) {
						props.jpegBytes = buffer;
						props.jpegSize = size;
						props.quality = quality;
						props.jpegWidth = info->width;
						props.jpegHeight = info->height;
						props.jpegChannels = 3;
						props.jpegColour = 3;
						props.jpegSubsampling = 2;
						props.field_0x40 = 0;
						props.field_0x44 = 0;
						props.dibBytes = rgb;
						props.dibWidth = info->width;
						props.dibHeight = info->height;
						props.dibPadBytes = 0;
						props.dibChannels = 3;
						props.dibColour = 2;
						props.field_0x48 = 1;
						if (ijlWrite_BB88D4_00A0EB10(&props, 9) == 0) {
							ok = Gimex_Write_90CD8C_00A0EB10(instance->gstream, buffer, props.jpegSize);
							if (ok)
								ok = 100;
						}
						if (ijlFree_BB88D8_00A0EB10(&props) != 0)
							ok = 0;
					}
				}
				Gimex_Free_90CD4A_00A0EB10(buffer);
			}
			Gimex_Free_90CD4A_00A0EB10(rgb);
		} else {
			ok = JPG_Write_A0FAA0_00A0EB10(instance, info, pixels, pitch);
		}
	}
	return ok;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
