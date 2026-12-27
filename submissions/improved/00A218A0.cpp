// flags: icl
#include <string.h>

extern "C" void *__stdcall lib_90CD3D(unsigned int bytes);
// Writes a number of n bytes at p, in the byte order of the platform.
void lib_A2DDE0(unsigned char *p, unsigned int value, int n, int platform);

// Code of the palette format that holds the given numbers of bits, per platform.
int lib_A2BB90(int alphabits, int redbits, int greenbits, int bluebits);
int lib_A2BB20(int alphabits, int redbits, int greenbits, int bluebits);
int lib_A2BC90(int alphabits, int redbits, int greenbits, int bluebits);
int lib_A2BC40(int alphabits, int redbits, int greenbits, int bluebits);
int lib_A2BCF0(int alphabits, int redbits, int greenbits, int bluebits);
int lib_A2BD30(int alphabits, int redbits, int greenbits, int bluebits);
int lib_A2DF80(int alphabits, int redbits, int greenbits, int bluebits);

typedef struct { unsigned char b, g, r, a; } ARGB;

// True for a ramp of greys, which needs no palette on platform 4.
int lib_A2BA90(ARGB *palette, int count, int packed);
// Number of colours rounded up to a palette size of platform 6.
int lib_A2BAF0(int count);

// Pack one colour into 16 bits.
unsigned short lib_A2B300(ARGB *colour);  // 1555
unsigned short lib_A2B340(ARGB *colour);  // 565
unsigned short lib_A2B3C0(ARGB *colour);
unsigned short lib_A2B410(ARGB *colour);
unsigned short lib_A2B620(ARGB *colour);
unsigned short lib_A2B670(ARGB *colour);
unsigned short lib_A2B910(ARGB *colour);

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

// The larger info that the shape reader makes, with room for two header fields of the palette.
struct ShapeInfo : GINFO {
	int paletteFlags;     // and the default x, in the low 12 bits
	int paletteDefaultY;
	char pad_0x2a78[0x214];
};

#define SHAPE_HEADER_BYTES 16
#define SIGNATURE_TIM      0x2e54494d  // '.TIM'
#define SIGNATURE_SHPP     0x53485050  // 'SHPP'
#define SHAPE_SWIZZLED     0x2000
#define ROUND_UP(n, unit)  (((n) + (unit) - 1) & ~((unit) - 1))

// Both small functions are inlined into 00A218A0, as in the original.

// Code of the palette format of the platform; returns the bytes the colours take, 0 for no palette.
__forceinline int PaletteFormat(ShapeInfo *info, int count, ARGB *palette, int platform, int *code, int *swizzled)
{
	int bytes = count;

	switch (platform) {
	case 1:
		*code = 0x23;
		bytes = count * 2;
		break;
	case 2:
		if (info->subtype & 0x400000)
			*code = lib_A2BB90(info->alphabits, info->redbits, info->greenbits, info->bluebits);
		else
			*code = lib_A2BB20(info->alphabits, info->redbits, info->greenbits, info->bluebits);
		if (*code == 0x29 || *code == 0x2d)
			bytes = count * 2;
		else if (*code == 0x22 || *code == 0x24)
			bytes = count * 3;
		else
			bytes = count * 4;
		break;
	case 3:
		*code = 0x22;
		bytes = count * 3;
		break;
	case 4:
		*code = 0x27;
		if (lib_A2BA90(palette, count, info->subtype & 1))
			bytes = 0;
		else
			bytes = count * 2;
		break;
	case 5:
		if (info->subtype & 0x400000)
			*code = lib_A2BC90(info->alphabits, info->redbits, info->greenbits, info->bluebits);
		else
			*code = lib_A2BC40(info->alphabits, info->redbits, info->greenbits, info->bluebits);
		if (*code == 0x33)
			bytes = ROUND_UP(count * 2, 32) + count * 2;
		else
			bytes = count * 2;
		break;
	case 6:
		*code = lib_A2BCF0(info->alphabits, info->redbits, info->greenbits, info->bluebits);
		if (info->originalbpp > 4) {
			if (!(info->subtype & 0x4000))
				*swizzled = true;
			bytes = lib_A2BAF0(count);
		}
		if (*code == 0x20)
			bytes *= 2;
		else
			bytes *= 4;
		break;
	case 7:
		*code = lib_A2BD30(info->alphabits, info->redbits, info->greenbits, info->bluebits);
		if (*code == 0x39)
			bytes = count * 2;
		else
			bytes = count * 4;
		break;
	case 8:
		*code = lib_A2DF80(info->alphabits, info->redbits, info->greenbits, info->bluebits);
		if (*code == 0x29 || *code == 0x2d)
			bytes = count * 2;
		else
			bytes = count * 4;
		break;
	case 9:
		*code = 0x20;
		bytes = count * 2;
		break;
	}
	return bytes;
}

// Writes the colours in the format code.
__forceinline void PutColours(unsigned char *dst, ARGB *palette, int count, int code, int swizzled, int platform)
{
	int i;

	for (i = 0; i < count; i++) {
		int index;
		unsigned int packed;

		// Platform 6 stores 8 x 4 blocks: the second and third row of 8 colours change places.
		if (swizzled && (i & 31) >= 8 && (i & 31) <= 23)
			index = i ^ 0x18;
		else
			index = i;

		switch (platform) {
		case 1:
			*(unsigned short *)(dst + index * 2) = lib_A2B3C0(&palette[i]);
			break;
		case 2:
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
			switch (code) {
			case 0x20:
				*(unsigned short *)(dst + index * 2) = lib_A2B670(&palette[i]);
				break;
			case 0x21:
				dst[index * 4] = palette[i].r;
				dst[index * 4 + 1] = palette[i].g;
				dst[index * 4 + 2] = palette[i].b;
				dst[index * 4 + 3] = palette[i].a;
				break;
			case 0x22:
				dst[index * 3] = palette[i].r >> 2;
				dst[index * 3 + 1] = palette[i].g >> 2;
				dst[index * 3 + 2] = palette[i].b >> 2;
				break;
			case 0x24:
				dst[index * 3] = palette[i].r;
				dst[index * 3 + 1] = palette[i].g;
				dst[index * 3 + 2] = palette[i].b;
				break;
			case 0x29:
				*(unsigned short *)(dst + index * 2) = lib_A2B340(&palette[i]);
				break;
			case 0x2a:
				dst[index * 4] = palette[i].b;
				dst[index * 4 + 1] = palette[i].g;
				dst[index * 4 + 2] = palette[i].r;
				dst[index * 4 + 3] = palette[i].a;
				break;
			case 0x2c:
				*(unsigned short *)(dst + index * 4) = lib_A2B340(&palette[i]);
				dst[index * 4 + 2] = 0;
				dst[index * 4 + 3] = palette[i].a;
				break;
			case 0x2d:
				*(unsigned short *)(dst + index * 2) = lib_A2B300(&palette[i]);
				break;
			case 0x2e:
				*(unsigned short *)(dst + index * 4) = lib_A2B300(&palette[i]);
				dst[index * 4 + 2] = 0;
				dst[index * 4 + 3] = palette[i].a;
				break;
			case 0x30:
				packed = lib_A2B410(&palette[i]);
				dst[index * 2] = (unsigned char)(packed >> 8);
				dst[index * 2 + 1] = (unsigned char)packed;
				break;
			case 0x31:
				packed = lib_A2B340(&palette[i]);
				dst[index * 2] = (unsigned char)(packed >> 8);
				dst[index * 2 + 1] = (unsigned char)packed;
				break;
			case 0x32:
				packed = lib_A2B910(&palette[i]);
				dst[index * 2] = (unsigned char)(packed >> 8);
				dst[index * 2 + 1] = (unsigned char)packed;
				break;
			case 0x33:
				// Two planes: alpha and red, then green and blue.
				dst[index * 2] = palette[i].a;
				dst[index * 2 + 1] = palette[i].r;
				dst[ROUND_UP(count * 2, 32) + index * 2] = palette[i].g;
				dst[ROUND_UP(count * 2, 32) + index * 2 + 1] = palette[i].b;
				break;
			case 0x38:
				dst[index * 4] = palette[i].a;
				dst[index * 4 + 1] = palette[i].r;
				dst[index * 4 + 2] = palette[i].g;
				dst[index * 4 + 3] = palette[i].b;
				break;
			case 0x39:
				packed = lib_A2B300(&palette[i]);
				dst[index * 2] = (unsigned char)(packed >> 8);
				dst[index * 2 + 1] = (unsigned char)packed;
				break;
			}
			break;
		case 3:
			dst[index * 3] = palette[i].r >> 2;
			dst[index * 3 + 1] = palette[i].g >> 2;
			dst[index * 3 + 2] = palette[i].b >> 2;
			break;
		case 4:
			packed = lib_A2B620(&palette[i]);
			dst[index * 2] = (unsigned char)(packed >> 8);
			dst[index * 2 + 1] = (unsigned char)packed;
			break;
		}
	}
}

#pragma code_seg(".text$00A218A0")
// Makes the palette chunk of a shape in the format of the platform: a shape header and the colours.
// *outData is 0 if there is no palette to write.
void lib_A218A0(ShapeInfo *info, int count, ARGB *palette, unsigned char **outData, int *outBytes, int noPalette,
	int platform)
{
	int swizzled = false;
	unsigned char *data = 0;
	int bytes = 0;

	if (count > 0 && !noPalette) {
		int code = count;  // for a platform without a format of its own

		bytes = PaletteFormat(info, count, palette, platform, &code, &swizzled);
		if (bytes) {
			bytes = ROUND_UP(bytes + SHAPE_HEADER_BYTES, 16);
			data = (unsigned char *)lib_90CD3D(bytes);
			if (data) {
				int flags = 0;
				int defaultY = 0;

				if (platform == 1)
					defaultY = 0xf0;
				if ((info->signature == SIGNATURE_TIM || info->signature == SIGNATURE_SHPP) && info->size == sizeof(ShapeInfo)) {
					flags = info->paletteFlags;
					defaultY = info->paletteDefaultY;
				}
				if (swizzled || code == 0x33)
					flags |= SHAPE_SWIZZLED;

				memset(data, 0, bytes);
				lib_A2DDE0(data, code, 1, platform);
				lib_A2DDE0(data + 4, count, 2, platform);
				lib_A2DDE0(data + 6, 1, 2, platform);
				lib_A2DDE0(data + 8, count, 2, platform);
				lib_A2DDE0(data + 10, 0, 2, platform);
				lib_A2DDE0(data + 12, flags, 2, platform);
				lib_A2DDE0(data + 14, defaultY, 2, platform);

				PutColours(data + SHAPE_HEADER_BYTES, palette, count, code, swizzled, platform);
			}
		}
	}
	*outBytes = bytes;
	*outData = data;
}
#pragma code_seg()

// submitted: alfrothull; model claude-opus-5-6
// improves: 00A218A0
