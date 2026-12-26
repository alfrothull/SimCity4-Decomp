// flags: icl
#include <string.h>

// Number of n bytes at p, in the byte order of the platform.
unsigned int lib_A2DEA0_00A1E680(unsigned char *p, int n, int platform);
// Number of mip levels of a shape.
int lib_A26350_00A1E680(unsigned char *shape, int platform);
// Bits per pixel of a shape.
int lib_A1D610_00A1E680(unsigned char *shape, int platform);
// Bits per pixel and DXT type of a block-compressed shape; changes nothing for other shapes.
void lib_A1D940_00A1E680(unsigned char *shape, unsigned char *header, int isDxt, int *bpp, int *dxtType,
	int platform);
// Allocates the padded cube map: header plus six faces. The callee does not read its last argument.
void *lib_A1E480_00A1E680(int width, int height, int bpp, int *bytes, int levels, int mask, int unused);
// Offset of a face of one mip level in an image stored level by level, and the bytes of that face.
int lib_A1E590_00A1E680(int level, int face, int unused, int mask, int levels, int *faceBytes, int width,
	int height, int bpp);
bool __stdcall Gimex_Free_90CD4A(void *block);

#define SHAPE_CUBE_MAP 0x40000
#define SHAPE_HEADER_BYTES 16
#define CUBE_FACES     6
#define IS_DXT(shape, platform) \
	((lib_A2DEA0_00A1E680(shape, 1, platform) >= 0x60 && lib_A2DEA0_00A1E680(shape, 1, platform) <= 0x62) || \
	lib_A2DEA0_00A1E680(shape, 1, platform) == 0x1e)

struct ShapeEntry_00A1E680 {
	int id;
	unsigned char *data;
	int bytes;
	char pad_0x0c[0x3c];
	int flags;
	char pad_0x4c[0x0c];
};

struct ShapeSet_00A1E680 {
	int count;
	ShapeEntry_00A1E680 entries[1];
};

#pragma code_seg(".text$00A1E680")
// Reorders every mipmapped cube map in the set from level by level to face by face.
void lib_A1E680_00A1E680(ShapeSet_00A1E680 *set, int platform, int unused, int mask)
{
	int newBytes = 0;
	int i;

	for (i = 0; i < set->count; i++) {
		ShapeEntry_00A1E680 *entry = &set->entries[i];
		unsigned char *shape = entry->data;
		int levels = lib_A26350_00A1E680(shape, platform);

		if ((entry->flags & SHAPE_CUBE_MAP) && levels > 1) {
			int bpp = 0;
			int dxtType = 0;
			int faceBytes = 0;
			int dstPos = SHAPE_HEADER_BYTES;
			int width, height, face, level, srcPos;
			unsigned char *newShape, *pixels;

			width = lib_A2DEA0_00A1E680(shape + 4, 2, platform);
			height = lib_A2DEA0_00A1E680(shape + 6, 2, platform);
			bpp = lib_A1D610_00A1E680(shape, platform);
			lib_A1D940_00A1E680(shape, shape, IS_DXT(shape, platform), &bpp, &dxtType, platform);

			newShape = (unsigned char *)lib_A1E480_00A1E680(width, height, bpp, &newBytes, levels, mask, unused);
			memset(newShape, 0, newBytes);
			memcpy(newShape, shape, SHAPE_HEADER_BYTES);

			for (face = 0; face < CUBE_FACES; face++) {
				for (level = 0; level < levels; level++) {
					pixels = shape + SHAPE_HEADER_BYTES;
					srcPos = lib_A1E590_00A1E680(level, face, unused, mask, levels, &faceBytes, width, height, bpp);
					memcpy(newShape + dstPos, pixels + srcPos, faceBytes);
					dstPos += faceBytes;
					if (level < levels - 1)
						dstPos = (dstPos + mask) & ~mask;
				}
			}

			if (entry->data)
				Gimex_Free_90CD4A(entry->data);
			entry->data = newShape;
			entry->bytes = newBytes;
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
