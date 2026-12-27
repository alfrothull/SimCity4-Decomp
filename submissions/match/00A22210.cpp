// flags: icl
#include <string.h>

void *__stdcall Gimex_Alloc_00A22210(unsigned int bytes);
// Writes n bytes of value at p, in the byte order of the platform.
void lib_A2DDE0_00A22210(unsigned char *p, unsigned int value, int n, int platform);

#define GINFO_SIGNATURE 0x494c424d
#define SHAPE_SIGNATURE 0x53485000
#define GINFO_BYTES     0x2c8c
#define REGIONS_TYPE    'n'

struct Region_00A22210 {
	int x, y, width, height;
};

struct GINFO_00A22210 {
	int signature;
	int size;
	char pad_0x0008[0x2a70];
	int regionCount;
	Region_00A22210 regions[1];
};

__forceinline int HasRegions(GINFO_00A22210 *info) { return info->regionCount > 0; }

#pragma code_seg(".text$00A22210")
// Makes the type 0x6e attachment of a shape from the regions of the image info: their number, then the low bytes of the four
// fields of each (their names are a guess). Returns no block when the info is not valid or has none.
void lib_A22210(GINFO_00A22210 *info, unsigned char **out, int *size, int skip, int platform)
{
	int bytes = 0;
	unsigned char *data = 0;
	int i;

	if ((info->signature == GINFO_SIGNATURE || (info->signature & ~0xff) == SHAPE_SIGNATURE) &&
		info->size == GINFO_BYTES && HasRegions(info) && !skip) {
		bytes = (info->regionCount * 8 + 0x17) & ~0xf;
		data = (unsigned char *)Gimex_Alloc_00A22210(bytes);
		if (data) {
			memset(data, 0, bytes);
			data[0] = REGIONS_TYPE;
			lib_A2DDE0_00A22210(data + 4, info->regionCount, 4, platform);
			for (i = 0; i < info->regionCount; i++) {
				data[8 + i * 4] = info->regions[i].x;
				data[9 + i * 4] = info->regions[i].y;
				data[10 + i * 4] = info->regions[i].width;
				data[11 + i * 4] = info->regions[i].height;
			}
		}
	}
	*size = bytes;
	*out = data;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
