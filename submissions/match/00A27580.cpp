// flags: icl
#include <string.h>

// Number of n bytes at p, in the byte order of the platform.
unsigned int lib_A2DEA0_00A27580(unsigned char *p, int n, int platform);
// Number of mip levels of a shape.
int lib_A26350_00A27580(unsigned char *shape, int platform);
// Bits per pixel of a shape once decoded.
int lib_A25FF0_00A27580(unsigned char *shape, int platform);
// Bits per pixel of a block-compressed shape; changes nothing for other shapes.
void lib_A274E0_00A27580(unsigned char *shape, unsigned char *header, int isDxt, int *bpp, int platform);
// Allocates the padded cube map: header plus six faces.
void *lib_A272B0_00A27580(int width, int height, int bpp, int *bytes, int levels, int mask);
// Offset of a face of one mip level in an image stored level by level, and the bytes of that face.
int lib_A273F0_00A27580(int level, int face, int mask, int levels, int *faceBytes, int width, int height,
	int bpp);
bool __stdcall Gimex_Free_90CD4A(void *block);

#define SHAPE_HEADER_BYTES 16
#define EXTRA_CUBE_MAP     4
#define CUBE_FACES         6
#define IS_DXT(shape, platform) \
	((lib_A2DEA0_00A27580(shape, 1, platform) >= 0x60 && lib_A2DEA0_00A27580(shape, 1, platform) <= 0x62) || \
	lib_A2DEA0_00A27580(shape, 1, platform) == 0x1e)

struct ShapeEntry_00A27580 {
	int id;
	unsigned char *data;
	int bytes;
	char pad_0x0c[0x34];
	unsigned char *extra;
	char pad_0x44[0x14];
};

struct ShapeSet_00A27580 {
	int count;
	ShapeEntry_00A27580 entries[1];
};

#pragma code_seg(".text$00A27580")
// Reorders every mipmapped cube map in the set from face by face to level by level. Returns 0 when there
// is no memory for a new image, otherwise 1.
int lib_A27580_00A27580(ShapeSet_00A27580 *set, int platform, int mask)
{
	int newBytes = 0;
	int i;

	for (i = 0; i < set->count; i++) {
		ShapeEntry_00A27580 *entry = &set->entries[i];
		unsigned char *shape = entry->data;
		int levels = lib_A26350_00A27580(shape, platform);
		unsigned char *extraFlags;
		int flags;

		if (entry->extra && (extraFlags = entry->extra + 6) != 0)
			flags = lib_A2DEA0_00A27580(extraFlags, 2, platform);
		else
			flags = 0;

		if ((flags & EXTRA_CUBE_MAP) && levels > 1) {
			int bpp = 0;
			int faceBytes = 0;
			int srcPos = SHAPE_HEADER_BYTES;
			int width, height, face, level, dstPos;
			unsigned char *newShape, *newPixels;

			width = lib_A2DEA0_00A27580(shape + 4, 2, platform);
			height = lib_A2DEA0_00A27580(shape + 6, 2, platform);
			bpp = lib_A25FF0_00A27580(shape, platform);
			lib_A274E0_00A27580(shape, shape, IS_DXT(shape, platform), &bpp, platform);

			newShape = (unsigned char *)lib_A272B0_00A27580(width, height, bpp, &newBytes, levels, mask);
			if (!newShape || newBytes <= 0)
				return 0;
			memset(newShape, 0, newBytes);
			memcpy(newShape, shape, SHAPE_HEADER_BYTES);

			for (face = 0; face < CUBE_FACES; face++) {
				for (level = 0; level < levels; level++) {
					newPixels = newShape + SHAPE_HEADER_BYTES;
					dstPos = lib_A273F0_00A27580(level, face, mask, levels, &faceBytes, width, height, bpp);
					memcpy(newPixels + dstPos, shape + srcPos, faceBytes);
					srcPos += faceBytes;
					if (level < levels - 1)
						srcPos = (srcPos + mask) & ~mask;
				}
			}

			if (entry->data)
				Gimex_Free_90CD4A(entry->data);
			entry->data = newShape;
			entry->bytes = newBytes;
		}
	}
	return 1;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
