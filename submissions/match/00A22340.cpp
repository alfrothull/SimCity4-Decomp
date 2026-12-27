// flags: icl
#include <string.h>

void *__stdcall Gimex_Alloc_90CD3D_00A22340(unsigned int bytes);
// Writes n bytes of value at p, in the byte order of the platform.
void lib_A2DDE0_00A22340(void *p, int value, int n, int platform);

#define GINFO_SIGNATURE 0x494c424d
#define SHAPE_SIGNATURE 0x53485000
#define GINFO_BYTES     0x2c8c
#define ATTACHMENT_BYTES   16
#define ATTACHMENT_TYPE    0x6b

struct GINFO_00A22340 {
	int signature;
	int size;
	char pad_0x0008[0x448];
	int field_0x450;
	int field_0x454;
	char pad_0x0458[0x2618];
	int field_0x2a70;
	int field_0x2a74;
	char pad_0x2a78[0x204];
	int field_0x2c7c;
	char pad_0x2c80;
	char field_0x2c81;
};
#pragma code_seg(".text$00A22340")
// Makes the 16-byte type 0x6b attachment of a shape from the image info. Returns no block when the info is not valid or has
// nothing to store. code is the pixel code of the shape; the original passes it on where 00A2DDE0 expects the platform.
void lib_A22340_00A22340(GINFO_00A22340 *info, unsigned char **out, int *size, int skip, char code)
{
	int bytes = 0;
	unsigned char *data = 0;

	if ((info->signature == GINFO_SIGNATURE || (info->signature & ~0xff) == SHAPE_SIGNATURE) &&
		info->size == GINFO_BYTES && skip == 0 && (info->field_0x2c7c || info->field_0x2c81)) {
		bytes = ATTACHMENT_BYTES;
		data = (unsigned char *)Gimex_Alloc_90CD3D_00A22340(bytes);
		if (data) {
			memset(data, 0, bytes);
			data[0] = ATTACHMENT_TYPE;
			lib_A2DDE0_00A22340(data + 8, info->field_0x2c81, 2, code);
			lib_A2DDE0_00A22340(data + 6, (info->field_0x2a74 << 6) | ((info->field_0x2a70 >> 4) & 0x3f), 2, code);
			lib_A2DDE0_00A22340(data + 4, ((code & 3) << 7) | (info->field_0x2c7c & 0x60) |
				((info->field_0x454 & 0x100) >> 4) | ((info->field_0x450 & 0x3ff) >> 6) |
				((info->field_0x454 & 0x200) << 2), 2, code);
		}
	}
	*size = bytes;
	*out = data;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
