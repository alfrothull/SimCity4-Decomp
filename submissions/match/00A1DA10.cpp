// flags: icl
#include <string.h>

extern "C" void *__stdcall lib_90CD3D_00A1DA10(unsigned int bytes);
extern "C" bool __stdcall lib_90CD4A_00A1DA10(void *block);
// True if name is that of a mip level, such as mm01 or a longer name with _mm01 at the end.
bool lib_A2B9F0_00A1DA10(char *name, int length);
// Number of n bytes at p, in the byte order of the platform.
unsigned int lib_A2DEA0_00A1DA10(unsigned char *p, int n, int platform);
int lib_A1D610_00A1DA10(unsigned char *shape, int platform);
// Bits per pixel and type (1, 3 or 5) of a block-compressed image. Leaves both alone for other images.
void lib_A1D940_00A1DA10(unsigned char *shape, unsigned char *codeShape, int isDxt, int *bpp, int *blockType, int platform);
int lib_A1D5D0_00A1DA10(int width, int height, int bpp, int platform, int blockType);
void lib_A1D8C0_00A1DA10(unsigned char *shape, int levels, int platform);
// Size of an image padded to the layout of platform 5 and 6.
void lib_A2CDE0_00A1DA10(int *paddedWidth, int *paddedHeight, int width, int height, int bpp);
void lib_A2CE50_00A1DA10(int *paddedWidth, int *paddedHeight, int width, int height, int bpp);
// RefPack
bool __stdcall lib_A59B20_00A1DA10(const void *packed);
int __stdcall lib_A59B60_00A1DA10(void *dest, const void *packed, int *packedBytes);
int __stdcall lib_A5A380_00A1DA10(void *packed, const void *source, int bytes, int *options);

#define SHAPE_HEADER_BYTES 16
#define DATA_HEADER_BYTES  8
#define SHAPE_COMPRESSED   0x80
#define SHAPE_SWIZZLED     0x2000
#define CODE_DXT1          0x60
#define CODE_DXT5          0x62

#define ROUND_UP(n, unit) (((n) + (unit) - 1) & ~((unit) - 1))

// A chunk of a shape and its size in bytes.
struct ShapeChunk {
	unsigned char *data;
	int bytes;
};

// One shape: its image and the chunks attached to it.
struct ShapeEntry {
	char name[4];
	ShapeChunk image;
	int field_0x0c;
	ShapeChunk palette;
	ShapeChunk chunk_0x18;
	ShapeChunk chunk_0x20;
	ShapeChunk longName;
	ShapeChunk chunk_0x30;
	ShapeChunk chunk_0x38;
	ShapeChunk chunk_0x40;
	int field_0x48[4];
};

struct ShapeGroup {
	int count;
	ShapeEntry entries[1];
};

#pragma code_seg(".text$00A1DA10")
// Merges the entries of mip levels into the image of the entry in front of them and drops entries without
// any chunk: the reverse of 00A26B00. Level sizes are rounded up with the mask align.
void lib_A1DA10_00A1DA10(ShapeGroup *group, int platform, int unused, int align)
{
	int levels = 0;
	unsigned char *merged = 0;
	int bytes = 0;
	int base = 0;
	int i;
	int kept;

	for (i = 1; i < group->count; i++) {
		ShapeEntry *baseEntry = &group->entries[base];
		unsigned char *shape = group->entries[i].image.data;
		unsigned char *baseShape = baseEntry->image.data;

		if (lib_A2B9F0_00A1DA10(group->entries[i].name, 4)) {
			int blockType = 0;
			int width = lib_A2DEA0_00A1DA10(shape + 4, 2, platform);
			int height = lib_A2DEA0_00A1DA10(shape + 6, 2, platform);
			int bpp = lib_A1D610_00A1DA10(shape, platform);
			int isDxt;
			int levelBytes;

			if (lib_A2DEA0_00A1DA10(baseShape, 1, platform) >= CODE_DXT1 &&
				lib_A2DEA0_00A1DA10(baseShape, 1, platform) <= CODE_DXT5)
				isDxt = 1;
			else if (lib_A2DEA0_00A1DA10(baseShape, 1, platform) == 0x1e)
				isDxt = 1;
			else
				isDxt = 0;
			lib_A1D940_00A1DA10(baseShape, shape, isDxt, &bpp, &blockType, platform);

			if (levels == 0) {
				int baseWidth = lib_A2DEA0_00A1DA10(baseShape + 4, 2, platform);
				int baseHeight = lib_A2DEA0_00A1DA10(baseShape + 6, 2, platform);
				int total;
				int baseBytes; // image size of the first level

				if (blockType && platform == 5) {
					baseWidth = ROUND_UP(baseWidth, 8);
					baseHeight = ROUND_UP(baseHeight, 8);
				}
				if ((platform == 5 || platform == 6) &&
					(lib_A2DEA0_00A1DA10(baseShape + 0xc, 2, platform) & SHAPE_SWIZZLED) && !blockType) {
					int paddedWidth = 0, paddedHeight = 0;

					if (platform == 5)
						lib_A2CDE0_00A1DA10(&paddedWidth, &paddedHeight, baseWidth, baseHeight, bpp);
					else if (platform == 6)
						lib_A2CE50_00A1DA10(&paddedWidth, &paddedHeight, baseWidth, baseHeight, bpp);
					baseBytes = total = lib_A1D5D0_00A1DA10(paddedWidth, paddedHeight, bpp, platform, blockType);
				} else {
					baseBytes = total = lib_A1D5D0_00A1DA10(baseWidth, baseHeight, bpp, platform, blockType);
				}
				bytes = baseBytes;

				while (baseWidth > 1 || baseHeight > 1) {
					if (baseWidth > 1)
						baseWidth >>= 1;
					if (baseHeight > 1)
						baseHeight >>= 1;
					if ((platform == 5 || platform == 6) &&
						(lib_A2DEA0_00A1DA10(baseShape + 0xc, 2, platform) & SHAPE_SWIZZLED) && !blockType) {
						int paddedWidth = 0, paddedHeight = 0;

						if (platform == 5)
							lib_A2CDE0_00A1DA10(&paddedWidth, &paddedHeight, baseWidth, baseHeight, bpp);
						else if (platform == 6)
							lib_A2CE50_00A1DA10(&paddedWidth, &paddedHeight, baseWidth, baseHeight, bpp);
						total += ((baseBytes + align) & ~align) + lib_A1D5D0_00A1DA10(paddedWidth, paddedHeight, bpp, platform, blockType);
					} else if (blockType && platform == 5) {
						total += ((baseBytes + align) & ~align) + lib_A1D5D0_00A1DA10(ROUND_UP(baseWidth, 8), ROUND_UP(baseHeight, 8), bpp, platform, blockType);
					} else {
						total += ((baseBytes + align) & ~align) + lib_A1D5D0_00A1DA10(baseWidth, baseHeight, bpp, platform, blockType);
					}
				}
				total += SHAPE_HEADER_BYTES;
				if (blockType && !isDxt)
					total += DATA_HEADER_BYTES;

				merged = (unsigned char *)lib_90CD3D_00A1DA10(total * 2 + 0x400);
				memset(merged, 0, total * 2 + 0x400);
				memcpy(merged, baseShape, SHAPE_HEADER_BYTES);
				if ((baseShape[0] & SHAPE_COMPRESSED) && lib_A59B20_00A1DA10(baseShape + SHAPE_HEADER_BYTES)) {
					lib_A59B60_00A1DA10(merged + SHAPE_HEADER_BYTES, baseShape + SHAPE_HEADER_BYTES, 0);
				} else if (blockType && !isDxt) {
					bytes += DATA_HEADER_BYTES;
					memcpy(merged + SHAPE_HEADER_BYTES, baseShape + SHAPE_HEADER_BYTES, bytes);
				} else {
					memcpy(merged + SHAPE_HEADER_BYTES, baseShape + SHAPE_HEADER_BYTES, bytes);
				}
				bytes += SHAPE_HEADER_BYTES;
				levels = 1;
			}

			if (blockType && !isDxt)
				bytes = ((bytes - (SHAPE_HEADER_BYTES + DATA_HEADER_BYTES) + align) & ~align) + SHAPE_HEADER_BYTES + DATA_HEADER_BYTES;
			else
				bytes = ((bytes - SHAPE_HEADER_BYTES + align) & ~align) + SHAPE_HEADER_BYTES;

			if ((platform == 5 || platform == 6) &&
				(lib_A2DEA0_00A1DA10(baseShape + 0xc, 2, platform) & SHAPE_SWIZZLED) && !blockType) {
				int paddedWidth = 0, paddedHeight = 0;

				if (platform == 5)
					lib_A2CDE0_00A1DA10(&paddedWidth, &paddedHeight, width, height, bpp);
				else if (platform == 6)
					lib_A2CE50_00A1DA10(&paddedWidth, &paddedHeight, width, height, bpp);
				levelBytes = lib_A1D5D0_00A1DA10(paddedWidth, paddedHeight, bpp, platform, blockType);
			} else if (blockType && platform == 5) {
				levelBytes = lib_A1D5D0_00A1DA10(ROUND_UP(width, 8), ROUND_UP(height, 8), bpp, platform, blockType);
			} else {
				levelBytes = lib_A1D5D0_00A1DA10(width, height, bpp, platform, blockType);
			}

			if ((shape[0] & SHAPE_COMPRESSED) && lib_A59B20_00A1DA10(shape + SHAPE_HEADER_BYTES))
				lib_A59B60_00A1DA10(merged + bytes, shape + SHAPE_HEADER_BYTES, 0);
			else if (blockType && !isDxt)
				memcpy(merged + bytes, shape + SHAPE_HEADER_BYTES + DATA_HEADER_BYTES, levelBytes);
			else
				memcpy(merged + bytes, shape + SHAPE_HEADER_BYTES, levelBytes);

			if (group->entries[i].image.data)
				lib_90CD4A_00A1DA10(group->entries[i].image.data);
			if (group->entries[i].palette.data)
				lib_90CD4A_00A1DA10(group->entries[i].palette.data);
			if (group->entries[i].chunk_0x40.data)
				lib_90CD4A_00A1DA10(group->entries[i].chunk_0x40.data);
			if (group->entries[i].chunk_0x18.data)
				lib_90CD4A_00A1DA10(group->entries[i].chunk_0x18.data);
			if (group->entries[i].chunk_0x30.data)
				lib_90CD4A_00A1DA10(group->entries[i].chunk_0x30.data);
			if (group->entries[i].longName.data)
				lib_90CD4A_00A1DA10(group->entries[i].longName.data);
			if (group->entries[i].chunk_0x20.data)
				lib_90CD4A_00A1DA10(group->entries[i].chunk_0x20.data);
			if (group->entries[i].chunk_0x38.data)
				lib_90CD4A_00A1DA10(group->entries[i].chunk_0x38.data);
			group->entries[i].image.bytes = 0;
			group->entries[i].palette.bytes = 0;
			group->entries[i].chunk_0x40.bytes = 0;
			group->entries[i].chunk_0x18.bytes = 0;
			group->entries[i].chunk_0x30.bytes = 0;
			group->entries[i].longName.bytes = 0;
			group->entries[i].chunk_0x20.bytes = 0;
			group->entries[i].chunk_0x38.bytes = 0;
			bytes += levelBytes;
			levels++;
		}

		if (i == group->count - 1 || !lib_A2B9F0_00A1DA10(group->entries[i].name, 4)) {
			if (merged) {
				bytes = ROUND_UP(bytes, 16);
				if ((baseShape[0] & SHAPE_COMPRESSED) && lib_A59B20_00A1DA10(baseShape + SHAPE_HEADER_BYTES)) {
					unsigned char *packed = (unsigned char *)lib_90CD3D_00A1DA10(bytes * 3 / 2 + 0x400);

					memcpy(packed, merged, SHAPE_HEADER_BYTES);
					bytes = lib_A5A380_00A1DA10(packed + SHAPE_HEADER_BYTES, merged + SHAPE_HEADER_BYTES, bytes - SHAPE_HEADER_BYTES, 0);
					bytes += SHAPE_HEADER_BYTES;
					lib_90CD4A_00A1DA10(merged);
					merged = packed;
				}
				lib_90CD4A_00A1DA10(baseEntry->image.data);
				baseEntry->image.data = merged;
				baseEntry->image.bytes = bytes;
				lib_A1D8C0_00A1DA10(merged, levels, platform);
			}
			base = i;
			levels = 0;
			merged = 0;
			bytes = 0;
		}
	}

	kept = 0;
	for (i = 0; i < group->count; i++) {
		if (group->entries[i].image.bytes || group->entries[i].palette.bytes || group->entries[i].chunk_0x40.bytes ||
			group->entries[i].chunk_0x18.bytes || group->entries[i].chunk_0x30.bytes || group->entries[i].longName.bytes ||
			group->entries[i].chunk_0x20.bytes || group->entries[i].chunk_0x38.bytes) {
			if (i != kept)
				memcpy(&group->entries[kept], &group->entries[i], sizeof(ShapeEntry));
			kept++;
		}
	}
	group->count = kept;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
