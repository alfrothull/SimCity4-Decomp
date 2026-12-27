// flags: icl
// Origin: Gimex, the EA image library that is linked into the game.
#include <string.h>

extern "C" void *__stdcall lib_90CD3D(int bytes);

typedef struct { unsigned char b, g, r, a; } ARGB;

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

// The larger info that the shape reader makes.
struct ShapeInfo : GINFO {
	int paletteFlags;     // and the default x, in the low 12 bits
	int paletteDefaultY;
	char pad_0x2a78[0x210];
	int align;  // of the image data in the file, 0 for the default
};

// A chunk of a shape and its size in bytes.
struct ShapeChunk {
	unsigned char *data;
	int bytes;
};

// One shape: its image and the chunks attached to it.
struct ShapeEntry {
	unsigned char name[4];
	ShapeChunk image;
	unsigned char paletteName[4];
	ShapeChunk palette;
	ShapeChunk chunk_0x18;
	ShapeChunk chunk_0x20;
	ShapeChunk longName;
	ShapeChunk chunk_0x30;
	ShapeChunk chunk_0x38;
	ShapeChunk chunk_0x40;
	int flags;
	int compression;
	int loadedBytes;
	int align;  // mask, 0 to keep the current one
};

struct ShapeGroup {
	int count;
	ShapeEntry entries[1];
};

// True if the image has only greys.
int lib_A2DD10(unsigned char *pixels, GINFO *info);
// True for the name of a mip level ("mm" and a digit).
bool lib_A2B9F0(const char *name, int length);
// Size of the image as platform 5 or platform 6 stores it.
void lib_A2CDE0(int *paddedWidth, int *paddedHeight, int width, int height, int bits);
void lib_A2CE50(int *paddedWidth, int *paddedHeight, int width, int height, int bits);
// Bytes of an image.
int lib_A1D5D0(int width, int height, int bits, int platform, int dxt);
// Writes the shape header and the image; returns the bytes used.
int lib_A20B40(unsigned char *shape, GINFO *info, int bits, unsigned char *src, int stride, int unused, int platform,
	int greyBits, int greyAlphaBits);

// These make the chunks that go with an image. *data is 0 if there is nothing to write.
void lib_A218A0(GINFO *info, int count, ARGB *palette, unsigned char **data, int *bytes, int noPalette, int platform);
void lib_A22490(GINFO *info, unsigned char **data, int *bytes, int platform);
void lib_A22110(GINFO *info, unsigned char **data, int *bytes, int skip, int platform);
void lib_A22210(GINFO *info, unsigned char **data, int *bytes, int skip, int platform);
void lib_A226E0(GINFO *info, unsigned char **data, int *bytes, int skip);
void lib_A22640(GINFO *info, unsigned char **data, int *bytes, int skip, int platform);
void lib_A22340(GINFO *info, unsigned char **data, int *bytes, int skip, char code);

#define SIGNATURE_SHAPE    0x53485000  // 'SHP' and any character
#define SHAPE_HEADER_BYTES 16
#define SHAPE_SWIZZLED     0x2000

// GINFO::subtype
#define SUBTYPE_NO_PALETTE  1
#define SUBTYPE_NO_IMAGE    2
#define SUBTYPE_NO_CHUNK_18 4
#define SUBTYPE_NO_CHUNK_20 8
#define SUBTYPE_NO_CHUNK_30 0x10
#define SUBTYPE_NO_CHUNK_38 0x20
#define SUBTYPE_NO_LONGNAME 0x8000
#define SUBTYPE_PREFER_CODE 0x400000

// GINFO::packed
#define PACKED_REFPACK 2
#define PACKED_DXT     3
#define PACKED_DCT     4
#define PACKED_DXT_ALT 5

#define READ_ID(p) ((((unsigned char *)(p))[0] << 24) | (((unsigned char *)(p))[1] << 16) | (((unsigned char *)(p))[2] << 8) | \
	((unsigned char *)(p))[3])
#define WRITE_ID(p, id) \
	(p)[0] = (unsigned char)((id) >> 24); \
	(p)[1] = (unsigned char)((id) >> 16); \
	(p)[2] = (unsigned char)((id) >> 8); \
	(p)[3] = (unsigned char)(id);

// Only one of the colour channels has more than n bits, the others have none.
#define ONE_CHANNEL(info, n) \
	(((info)->redbits > n && (info)->greenbits == 0 && (info)->bluebits == 0) || \
	((info)->redbits == 0 && (info)->greenbits > n && (info)->bluebits == 0) || \
	((info)->redbits == 0 && (info)->greenbits == 0 && (info)->bluebits > n))
#define IN_RANGE(x, low, high) ((x) > (low) && (x) <= (high))
#define ONE_CHANNEL_IN_RANGE(info, low, high) \
	((IN_RANGE((info)->redbits, low, high) && (info)->greenbits == 0 && (info)->bluebits == 0) || \
	((info)->redbits == 0 && IN_RANGE((info)->greenbits, low, high) && (info)->bluebits == 0) || \
	((info)->redbits == 0 && (info)->greenbits == 0 && IN_RANGE((info)->bluebits, low, high)))

// Copies up to four characters and fills up with spaces.
#define COPY_NAME(dst, src) \
	for (i = 0; i < 4 && (src)[i]; i++) \
		dst[i] = (src)[i]; \
	while (i < 4) \
		dst[i++] = ' ';

#pragma code_seg(".text$00A22780")
// Makes entry index of the group from an image. False if there is no memory for the image.
int lib_A22780(ShapeGroup *group, GINFO *info, unsigned char *pixels, int stride, int index, int platform)
{
	unsigned char *palette = 0, *chunk40 = 0, *chunk18 = 0, *chunk30 = 0, *chunk20 = 0, *longName = 0, *chunk38 = 0;
	int bits = 0;
	int paletteBytes = 0, chunk40Bytes = 0, chunk18Bytes = 0, chunk30Bytes = 0, chunk20Bytes = 0, longNameBytes = 0,
		chunk38Bytes = 0;
	int greyAlphaBits = 0;
	int greyBits = 0;
	bool isGrey = false;
	int dxt;
	int ok;
	int bytes;
	int i;
	unsigned char *shape;
	char name[5];         // the fifth character is not used
	char paletteName[5];
	unsigned int id;

	// Bits per pixel that the platform offers for this image. An image with only one channel, or only alpha, is stored as grey.
	switch (platform) {
	case 1:
		bits = 4;
		if (info->originalbpp > 4)
			bits = 8;
		if (info->originalbpp > 8)
			bits = 16;
		if (info->originalbpp > 16)
			bits = 24;
		break;
	case 2:
		bits = 4;
		if (info->originalbpp > 4)
			bits = 8;
		if (info->originalbpp > 8)
			bits = 15;
		if (info->originalbpp > 15)
			bits = 16;
		if (info->originalbpp > 16)
			bits = 24;
		if (info->originalbpp > 24)
			bits = 32;
		if (info->alphabits > 4 && info->packed < PACKED_DXT && ONE_CHANNEL(info, 4)) {
			bits = 16;
			greyAlphaBits = 8;
			greyBits = 0;
			isGrey = true;
		} else if (info->alphabits > 4 && info->redbits == 0 && info->bluebits == 0 && info->greenbits == 0 && info->packed < PACKED_DXT) {
			greyBits = 8;
			bits = 8;
			greyAlphaBits = 0;
			isGrey = true;
		}
		break;
	case 3:
		bits = 8;
		break;
	case 4:
		bits = 1;
		if (info->originalbpp > 1)
			bits = 4;
		if (info->originalbpp > 4)
			bits = 8;
		if (info->originalbpp > 8)
			bits = 15;
		if (info->originalbpp > 15)
			bits = 16;
		if (info->originalbpp > 16)
			bits = 32;
		if (info->alphabits == 8 && info->redbits == 8 && info->greenbits == 0 && info->bluebits == 0)
			bits = 16;
		break;
	case 5:
		bits = 4;
		if (info->originalbpp > 4)
			bits = 8;
		if (info->originalbpp > 8)
			bits = 15;
		if (info->originalbpp > 15)
			bits = 16;
		if (info->originalbpp > 19)
			bits = 32;
		lib_A2DD10(pixels, info);  // the result is not used
		if ((info->alphabits > 4 && info->packed < PACKED_DXT && ONE_CHANNEL(info, 4)) ||
			(info->alphabits > 4 && info->packed < PACKED_DXT && !(info->subtype & SUBTYPE_PREFER_CODE) && info->redbits == 0 &&
			info->greenbits == 0 && info->bluebits == 0 && IN_RANGE(info->bpp, 4, 8))) {
			greyBits = 0;
			if (info->bpp == 8) {
				greyAlphaBits = 9;
			} else {
				greyAlphaBits = 8;
				bits = 16;
				isGrey = true;
			}
		} else if ((IN_RANGE(info->alphabits, 2, 4) && info->packed < PACKED_DXT && ONE_CHANNEL_IN_RANGE(info, 2, 4)) ||
			(IN_RANGE(info->alphabits, 2, 4) && info->packed < PACKED_DXT && !(info->subtype & SUBTYPE_PREFER_CODE) && info->redbits == 0 &&
			info->greenbits == 0 && info->bluebits == 0 && IN_RANGE(info->bpp, 2, 4))) {
			greyAlphaBits = 4;
			bits = 8;
			greyBits = 0;
			isGrey = true;
		} else if ((info->subtype & SUBTYPE_PREFER_CODE) && info->alphabits == 8 && info->redbits == 0 && info->greenbits == 0 &&
			info->bluebits == 0 && info->packed < PACKED_DXT) {
			greyBits = 8;
			bits = 8;
			isGrey = true;
		} else if ((info->subtype & SUBTYPE_PREFER_CODE) && info->alphabits == 8 && info->redbits == 0 && info->greenbits == 0 &&
			info->bluebits == 0 && info->packed < PACKED_DXT) {
			// Never reached: 4 was probably meant for alphabits.
			greyBits = 4;
			bits = 4;
			isGrey = true;
		} else {
			greyBits = 0;
			greyAlphaBits = 0;
			isGrey = false;
		}
		break;
	case 6:
		bits = 4;
		if (info->originalbpp > 4)
			bits = 8;
		if (info->originalbpp > 8)
			bits = 15;
		if (info->originalbpp > 16)
			bits = 24;
		if (info->originalbpp > 24)
			bits = 32;
		if (bits == 15 && info->alphabits > 2)
			bits = 32;
		break;
	case 7:
		bits = 4;
		if (info->originalbpp > 4)
			bits = 8;
		if (info->originalbpp > 8)
			bits = 15;
		if (info->originalbpp > 15)
			bits = 16;
		if (info->originalbpp > 16)
			bits = 24;
		if (info->originalbpp > 24)
			bits = 32;
		break;
	case 8:
		bits = 8;
		if (info->originalbpp > 8)
			bits = 15;
		if (info->originalbpp > 15)
			bits = 16;
		if (info->originalbpp > 16)
			bits = 32;
		if (info->alphabits > 4 && info->packed < PACKED_DXT && ONE_CHANNEL(info, 4)) {
			bits = 16;
			greyAlphaBits = 8;
			greyBits = 0;
			isGrey = true;
		} else if (info->alphabits > 4 && info->redbits == 0 && info->bluebits == 0 && info->greenbits == 0 && info->packed < PACKED_DXT) {
			greyBits = 8;
			bits = 8;
			greyAlphaBits = 0;
			isGrey = true;
		}
		break;
	case 9:
		bits = 4;
		if (info->originalbpp > 4)
			bits = 8;
		if (info->originalbpp > 8)
			bits = 15;
		break;
	}
	if (platform != 3 && info->alphabits == 0 && info->redbits == 2 && info->greenbits == 8 && info->bluebits == 2)
		bits = 16;
	dxt = info->packed == PACKED_DXT || info->packed == PACKED_DXT_ALT ? 1 : 0;
	if (dxt && info->bpp > 8)
		bits = 16;

	ok = 1;
	if (info->subtype & SUBTYPE_NO_IMAGE) {
		shape = 0;
		bytes = 0;
	} else {
		if ((platform == 5 || platform == 6) && (info->subtype & SHAPE_SWIZZLED) && !dxt) {
			int width = info->width;
			int height = info->height;

			if (platform == 5)
				lib_A2CDE0(&width, &height, info->width, info->height, bits);
			else if (platform == 6)
				lib_A2CE50(&width, &height, info->width, info->height, bits);
			bytes = lib_A1D5D0(height, width, bits, platform, dxt);
		} else if (platform == 6 && ((info->subtype & SHAPE_SWIZZLED) & !dxt)) {
			// Never reached: 1 & 0x2000 is 0.
			int width = info->width;
			int height = info->height;

			lib_A2CE50(&width, &height, info->width, info->height, bits);
			bytes = lib_A1D5D0(height, width, bits, platform, dxt);
		} else if ((platform == 8 || platform == 2) && info->alphabits == 0 && info->redbits == 4 && info->greenbits == 8 &&
			info->bluebits == 4) {
			bytes = lib_A1D5D0(info->height, (info->width + 1) & ~1, bits, platform, dxt);
		} else {
			bytes = lib_A1D5D0(info->width, info->height, bits, platform, dxt);
		}
		// Room for the encoders.
		if (info->packed == PACKED_DCT)
			bytes = bytes * 4 + 1024;
		else if (info->packed >= PACKED_REFPACK)
			bytes = (int)(bytes * 1.2f + 1024.0f);
		bytes = (bytes + SHAPE_HEADER_BYTES + 15) & ~15;
		shape = (unsigned char *)lib_90CD3D(bytes);
		if (shape) {
			memset(shape, 0, bytes);
			bytes = (lib_A20B40(shape, info, bits, pixels, stride, info->subtype & SUBTYPE_NO_IMAGE, platform, greyBits, greyAlphaBits) +
				15) & ~15;
		} else {
			ok = 0;
		}
	}

	lib_A218A0(info, info->numcolours, info->colourtbl, &palette, &paletteBytes,
		(info->subtype & SUBTYPE_NO_PALETTE) || isGrey ? 1 : 0, platform);
	lib_A22490(info, &chunk40, &chunk40Bytes, platform);
	lib_A22110(info, &chunk18, &chunk18Bytes, info->subtype & SUBTYPE_NO_CHUNK_18, platform);
	lib_A22210(info, &chunk30, &chunk30Bytes, info->subtype & SUBTYPE_NO_CHUNK_30, platform);
	lib_A226E0(info, &longName, &longNameBytes, info->subtype & SUBTYPE_NO_LONGNAME);
	lib_A22640(info, &chunk20, &chunk20Bytes, info->subtype & SUBTYPE_NO_CHUNK_20, platform);
	if (shape && platform == 1)
		lib_A22340(info, &chunk38, &chunk38Bytes, info->subtype & SUBTYPE_NO_CHUNK_38, shape[0]);

	if (info->framename[0] == 0) {
		// No name: the number of the entry.
		name[0] = (char)(index / 1000 % 10 + '0');
		name[1] = (char)(index / 100 % 10 + '0');
		name[2] = (char)(index / 10 % 10 + '0');
		name[3] = (char)(index % 10 + '0');
	} else if (!lib_A2B9F0(info->framename, 0)) {
		COPY_NAME(name, info->framename)
	} else {
		// The name of a mip level starts at "mm" and a digit.
		char *mipName = info->framename;
		int last = strlen(info->framename) - 3;

		for (i = 0; i < last; i++) {
			if (mipName[0] == 'm' && mipName[1] == 'm' && mipName[2] >= '0' && mipName[2] <= '9')
				break;
			mipName++;
		}
		for (i = 0; i < 4 && *mipName; i++)
			name[i] = *mipName++;
		while (i < 4)
			name[i++] = ' ';
	}
	paletteName[0] = '!';
	for (i = 1; i < 4; i++)
		paletteName[i] = name[i];
	// Characters 5 to 8 of the frame name are the name of the palette.
	for (i = 0; i < 4 && info->framename[i]; i++)
		;
	if (info->framename[i]) {
		COPY_NAME(paletteName, info->framename + 4)
	}

	// Through an integer, like the names that the reader handles.
	id = READ_ID(name);
	WRITE_ID(group->entries[index].name, id);
	id = READ_ID(paletteName);
	WRITE_ID(group->entries[index].paletteName, id);
	group->entries[index].image.data = shape;
	group->entries[index].image.bytes = bytes;
	group->entries[index].palette.data = palette;
	group->entries[index].palette.bytes = paletteBytes;
	group->entries[index].chunk_0x40.data = chunk40;
	group->entries[index].chunk_0x40.bytes = chunk40Bytes;
	group->entries[index].chunk_0x18.data = chunk18;
	group->entries[index].chunk_0x18.bytes = chunk18Bytes;
	group->entries[index].chunk_0x30.data = chunk30;
	group->entries[index].chunk_0x30.bytes = chunk30Bytes;
	group->entries[index].longName.data = longName;
	group->entries[index].longName.bytes = longNameBytes;
	group->entries[index].chunk_0x20.data = chunk20;
	group->entries[index].chunk_0x20.bytes = chunk20Bytes;
	group->entries[index].chunk_0x38.data = chunk38;
	group->entries[index].chunk_0x38.bytes = chunk38Bytes;
	group->entries[index].flags = info->subtype;
	if ((info->signature & 0xffffff00) == SIGNATURE_SHAPE && info->size == sizeof(ShapeInfo) && ((ShapeInfo *)info)->align)
		group->entries[index].align = ((ShapeInfo *)info)->align - 1;
	else
		group->entries[index].align = 0;
	return ok;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
