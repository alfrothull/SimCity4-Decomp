// flags: icl
// Gimex cmn\ijlread.cpp: decodes a JPEG to 32-bit pixels through the Intel JPEG library.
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

extern int (__stdcall *ijlInit_BB88CC_00A0F410)(IjlProperties *props);
extern int (__stdcall *ijlRead_BB88D0_00A0F410)(IjlProperties *props, int mode);
extern int (__stdcall *ijlFree_BB88D8_00A0F410)(IjlProperties *props);
extern "C" {
int __stdcall Gimex_Len_90CDCC_00A0F410(void *stream);
}

#pragma code_seg(".text$00A0F410")
int __stdcall IJL_Read_00A0F410(GINSTANCE *instance, const GINFO *info, unsigned char *dst, int pitch)
{
	int x, y;
	int ok = 0;
	IjlProperties props;

	memset(&props, 0, sizeof(props));
	if (ijlInit_BB88CC_00A0F410(&props) == 0) {
		props.jpegBytes = instance->gref;
		props.jpegSize = Gimex_Len_90CDCC_00A0F410(instance->gstream);
		if (ijlRead_BB88D0_00A0F410(&props, 1) == 0) {
			props.dibWidth = info->width;
			props.dibHeight = info->height;
			props.dibBytes = dst;
			props.dibPadBytes = 0;
			switch (props.jpegChannels) {
			case 1:
				props.jpegColour = 4;
				props.dibChannels = 3;
				props.dibColour = 2;
				break;
			case 3:
				props.jpegColour = 3;
				props.dibChannels = 3;
				props.dibColour = 2;
				break;
			case 4:
				props.jpegColour = 6;
				props.dibChannels = 4;
				props.dibColour = 5;
				break;
			default:
				props.dibColour = 255;
				props.jpegColour = 255;
				props.dibChannels = props.jpegChannels;
				break;
			}
			props.dibPadBytes = pitch - props.dibChannels * info->width;
			ijlRead_BB88D0_00A0F410(&props, 3);
			if (props.dibChannels == 4) {
				// scale the colours by alpha and swap red and blue
				for (y = 0; y < info->height; y++) {
					unsigned char *pixel = dst + y * pitch;
					for (x = 0; x < info->width; x++) {
						int alpha = pixel[3];
						int c0 = pixel[0];
						int c1 = pixel[1];
						int c2 = pixel[2];
						pixel[3] = 255;
						pixel[2] = (c0 * alpha + 128) >> 8;
						pixel[1] = (c1 * alpha + 128) >> 8;
						pixel[0] = (c2 * alpha + 128) >> 8;
						pixel += 4;
					}
				}
			} else {
				// widen 24-bit pixels to 32 bits in place, from the end of each row
				for (y = 0; y < info->height; y++) {
					unsigned char *src24 = dst + y * pitch + info->width * 3 - 3;
					unsigned char *dst32 = dst + y * pitch + info->width * 4 - 4;
					for (x = 0; x < info->width; x++) {
						*reinterpret_cast<unsigned int *>(dst32) = *reinterpret_cast<unsigned int *>(src24) | 0xff000000;
						src24 -= 3;
						dst32 -= 4;
					}
				}
			}
			ok = 100;
		}
		if (ijlFree_BB88D8_00A0F410(&props) != 0)
			ok = 0;
	}
	return ok;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
