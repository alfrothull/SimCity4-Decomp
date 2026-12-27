// flags: icl
#include <string.h>

extern "C" void *__stdcall lib_90CD3D_00A26B00(unsigned int bytes);
extern "C" bool __stdcall lib_90CD4A_00A26B00(void *block);
extern "C" int lib_9F06B2_00A26B00(char *text, const char *format, ...);
// Number of mip levels of an image.
int lib_A262B0_00A26B00(unsigned char *shape, int newLevels, int platform);
// Read and write a number of n bytes at p, in the byte order of the platform.
int lib_A2DEA0_00A26B00(unsigned char *p, int n, int platform);
void lib_A2DDE0_00A26B00(unsigned char *p, unsigned int value, int n, int platform);
int lib_A25FF0_00A26B00(unsigned char *shape, int platform);
int lib_A25EA0_00A26B00(int width, int bpp, int platform);
bool __stdcall lib_A597C0_00A26B00(unsigned char *data);
int __stdcall lib_A59820_00A26B00(unsigned char *data);
int __stdcall lib_A59850_00A26B00(unsigned char *data);
// Size of an image padded to the layout of platform 5 and 6.
void lib_A2CDE0_00A26B00(int *paddedWidth, int *paddedHeight, int width, int height, int bpp);
void lib_A2CE50_00A26B00(int *paddedWidth, int *paddedHeight, int width, int height, int bpp);

#define SHAPE_HEADER_BYTES 16
#define DATA_HEADER_BYTES  8
#define SHAPE_CODE_MASK    0x7f
#define SHAPE_SWIZZLED     0x2000
#define CODE_DXT1          0x60
#define CODE_DXT3          0x61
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

// First bytes of the data of a compressed image, repeated in front of every level.
struct DataHeader {
	int words[2];
};

struct ShapeGroup {
	int count;
	ShapeEntry entries[1];
};

// Tells whether the image of a shape is stored in the layout of platform 5 or 6.
__forceinline bool IsSwizzled(unsigned char *shape, int platform)
{
	return (lib_A2DEA0_00A26B00(shape + 0xc, 2, platform) & SHAPE_SWIZZLED) != 0;
}

__forceinline unsigned char *LongName(ShapeEntry *entry) { return entry->longName.data; }

#pragma code_seg(".text$00A26B00")
// Gives every mip level of the shapes in group an entry of its own and frees group. Returns group itself
// if no shape has more than one level or there is no memory. Image sizes are rounded up with the mask align.
ShapeGroup *lib_A26B00_00A26B00(ShapeGroup *group, int platform, int align)
{
	char *baseName = 0;
	int isCompressed = 0;
	int isDxt = 0;
	int total = 0;
	int i;
	ShapeGroup *result;
	int next;
	DataHeader dataHeader;  // kept for later entries, like isCompressed

	for (i = 0; i < group->count; i++)
		total += lib_A262B0_00A26B00(group->entries[i].image.data, 0, platform);
	if (total == group->count)
		return group;
	result = (ShapeGroup *)lib_90CD3D_00A26B00(total * sizeof(ShapeEntry) + sizeof(int));
	if (!result)
		return group;
	result->count = total;

	next = 0;
	for (i = 0; i < group->count; i++) {
		ShapeEntry *entry = &group->entries[i];
		unsigned char *shape = group->entries[i].image.data;
		unsigned char *data = shape + SHAPE_HEADER_BYTES;
		int width = lib_A2DEA0_00A26B00(shape + 4, 2, platform);
		int height = lib_A2DEA0_00A26B00(shape + 6, 2, platform);
		int bpp = lib_A25FF0_00A26B00(shape, platform);
		int levels, level;

		if ((shape[0] & SHAPE_CODE_MASK) == 0x1e || (shape[0] & SHAPE_CODE_MASK) == CODE_DXT1) {
			isDxt = 1;
			bpp = 4;
		} else if ((shape[0] & SHAPE_CODE_MASK) == CODE_DXT3 || (shape[0] & SHAPE_CODE_MASK) == CODE_DXT5) {
			isDxt = 1;
			bpp = 8;
		}

		levels = lib_A262B0_00A26B00(shape, 0, platform);
		for (level = 0; level < levels; level++) {
			int paddedWidth, paddedHeight, levelWidth, levelHeight, bytes;
			unsigned char *levelShape;

			result->entries[next] = *entry;
			if (level == 0) {
				if (baseName)
					lib_90CD4A_00A26B00(baseName);
				if (LongName(&result->entries[next])) {
					baseName = (char *)lib_90CD3D_00A26B00(strlen((char *)LongName(&result->entries[next]) + 4) + 1);
					strcpy(baseName, (char *)LongName(&result->entries[next]) + 4);
				} else {
					baseName = (char *)lib_90CD3D_00A26B00(5);
					memcpy(baseName, entry->name, 4);
					baseName[4] = 0;
				}
				if (lib_A597C0_00A26B00(data)) {
					bpp = lib_A59820_00A26B00(data) || lib_A59850_00A26B00(data) ? 8 : 4;
					isCompressed = 1;
					dataHeader = *(DataHeader *)data;
				}
			}
			if (level > 0) {
				result->entries[next].name[0] = 'm';
				result->entries[next].name[1] = 'm';
				result->entries[next].name[2] = '0' + level / 10;
				result->entries[next].name[3] = '0' + level % 10;
				result->entries[next].longName.bytes = strlen(baseName) + 18;
				result->entries[next].longName.data = (unsigned char *)lib_90CD3D_00A26B00(strlen(baseName) + 18);
				memset(result->entries[next].longName.data, 0, strlen(baseName) + 18);
				result->entries[next].longName.data[0] = platform;
				lib_9F06B2_00A26B00((char *)result->entries[next].longName.data + 4, "%s_mm%02d", baseName, level);
				if (group->entries[i].palette.data && group->entries[i].palette.bytes) {
					result->entries[next].palette.data = (unsigned char *)lib_90CD3D_00A26B00(group->entries[i].palette.bytes);
					memcpy(result->entries[next].palette.data, group->entries[i].palette.data, group->entries[i].palette.bytes);
				}
				result->entries[next].chunk_0x18.data = 0;
				result->entries[next].chunk_0x18.bytes = 0;
				result->entries[next].chunk_0x20.data = 0;
				result->entries[next].chunk_0x20.bytes = 0;
				result->entries[next].chunk_0x38.data = 0;
				result->entries[next].chunk_0x38.bytes = 0;
				result->entries[next].chunk_0x40.data = 0;
				result->entries[next].chunk_0x40.bytes = 0;
				result->entries[next].chunk_0x30.data = 0;
				result->entries[next].chunk_0x30.bytes = 0;
			}

			levelWidth = width;
			levelHeight = height;
			if ((isCompressed || isDxt) && width < 4)
				levelWidth = 4;
			if ((isCompressed || isDxt) && height < 4)
				levelHeight = 4;
			if ((platform == 5 || platform == 6) &&
				IsSwizzled(shape, platform) && !isCompressed && !isDxt) {
				if (platform == 5)
					lib_A2CDE0_00A26B00(&paddedWidth, &paddedHeight, levelWidth, levelHeight, bpp);
				else if (platform == 6)
					lib_A2CE50_00A26B00(&paddedWidth, &paddedHeight, levelWidth, levelHeight, bpp);
				levelHeight = paddedHeight;
				bytes = lib_A25EA0_00A26B00(paddedWidth, bpp, platform);
				bytes = (bytes * levelHeight + align) & ~align;
			} else if (platform == 5 && (isCompressed || isDxt)) {
				levelWidth = ROUND_UP(levelWidth, 8);
				levelHeight = ROUND_UP(levelHeight, 8);
				bytes = lib_A25EA0_00A26B00(levelWidth, bpp, platform);
				bytes = (bytes * levelHeight + align) & ~align;
			} else {
				bytes = lib_A25EA0_00A26B00(levelWidth, bpp, platform);
				bytes = (bytes * levelHeight + align) & ~align;
			}

			if (isCompressed) {
				if (level > 0)
					levelShape = (unsigned char *)lib_90CD3D_00A26B00(bytes + SHAPE_HEADER_BYTES + DATA_HEADER_BYTES);
				else
					levelShape = (unsigned char *)lib_90CD3D_00A26B00(bytes + SHAPE_HEADER_BYTES);
			} else {
				levelShape = (unsigned char *)lib_90CD3D_00A26B00(bytes + SHAPE_HEADER_BYTES);
			}
			result->entries[next].image.data = levelShape;
			result->entries[next].image.bytes = bytes + SHAPE_HEADER_BYTES;
			memcpy(levelShape, shape, SHAPE_HEADER_BYTES);
			lib_A2DDE0_00A26B00(levelShape + 4, width, 2, platform);
			lib_A2DDE0_00A26B00(levelShape + 6, height, 2, platform);
			if (level > 0 && isCompressed) {
				memcpy(levelShape + SHAPE_HEADER_BYTES, &dataHeader, DATA_HEADER_BYTES);
				memcpy(levelShape + SHAPE_HEADER_BYTES + DATA_HEADER_BYTES, data, bytes);
			} else {
				memcpy(levelShape + SHAPE_HEADER_BYTES, data, bytes);
			}
			if (level == 0 && isCompressed)
				data += bytes + DATA_HEADER_BYTES;
			else
				data += bytes;
			if (width > 1)
				width >>= 1;
			if (height > 1)
				height >>= 1;
			next++;
		}
		lib_90CD4A_00A26B00(group->entries[i].image.data);
	}
	if (baseName)
		lib_90CD4A_00A26B00(baseName);
	lib_90CD4A_00A26B00(group);
	return result;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
