// flags: icl
struct BgraColor {
	unsigned char blue;
	unsigned char green;
	unsigned char red;
	unsigned char alpha;
};

// The source image: palette indexes (bpp <= 8) or 32-bit BGRA pixels.
struct ImageInfo {
	unsigned char pad_0x00[0x18];
	int bpp;
	unsigned char pad_0x1c[0x0c];
	BgraColor palette[256];
	unsigned char pad_0x428[0x14];
	int redBits;
	int greenBits;
	int blueBits;
};

// Each one packs a BGRA pixel into another 16 to 32-bit format.
unsigned short lib_A2B300_00A24C90(unsigned char *bgra);
unsigned short lib_A2B340_00A24C90(unsigned char *bgra);
unsigned short lib_A2B380_00A24C90(unsigned char *bgra);
unsigned short lib_A2B3C0_00A24C90(unsigned char *bgra);
unsigned short lib_A2B410_00A24C90(unsigned char *bgra);
unsigned short lib_A2B670_00A24C90(unsigned char *bgra);
unsigned short lib_A2B6C0_00A24C90(unsigned char *bgra);
unsigned short lib_A2B910_00A24C90(unsigned char *bgra);
unsigned int lib_A2B790_00A24C90(unsigned char *bgra);
unsigned int lib_A2B860_00A24C90(unsigned char *bgra);
// 4 bits of alpha and 4 bits of luma.
unsigned char lib_A2B4C0_00A24C90(unsigned char *bgra);
// 8 bits of luma.
unsigned char lib_A2B580_00A24C90(unsigned char *bgra);

// Reads one or two palette indexes and packs the upper four bits of their red channels, the first pixel high.
__forceinline int PackRedNibbles(ImageInfo *info, unsigned char *src, int &srcPos, int &x, int width)
{
	int packed = info->palette[src[srcPos++]].red / 16 * 16;

	x++;
	if (x < width)
		packed |= (info->palette[src[srcPos++]].red / 16) & 0x0f;
	return packed;
}

#pragma code_seg(".text$00A24C90")
// Converts the source pixel at *srcPosPtr to the given pixel code and stores it at *dstPosPtr. Codes with
// several pixels in a byte read them all. Moves both byte positions, and *xPtr past the extra pixels.
void lib_A24C90_00A24C90(ImageInfo *info, unsigned char *src, unsigned char *dst, int *srcPosPtr, int *dstPosPtr,
	int code, int *xPtr, int *yPtr, int width, int height)
{
	int x = *xPtr;
	int y = *yPtr;
	int srcPos = *srcPosPtr;
	int dstPos = *dstPosPtr;
	unsigned int pixel;
	int packed;
	int bit;

	switch (code) {
	case 0x01:
	case 0x18:
	case 0x40:
	case 0x58:
	case 0x62:
	case 0x63:
	case 0x79:
	case 0x7a:
		if (code == 0x01 || code == 0x40 || code == 0x79) {
			packed = src[srcPos++] & 0x0f;
			x++;
			if (x < width)
				packed |= (src[srcPos++] & 0x0f) << 4;
		} else {
			packed = src[srcPos++] << 4;
			x++;
			if (x < width)
				packed |= src[srcPos++] & 0x0f;
		}
		dst[dstPos++] = (unsigned char)packed;
		break;
	case 0x02:
	case 0x19:
	case 0x41:
	case 0x59:
		dst[dstPos++] = src[srcPos++];
		break;
	case 0x03:
		*(unsigned short *)(dst + dstPos) = lib_A2B670_00A24C90(src + srcPos);
		srcPos += 4;
		dstPos += 2;
		break;
	case 0x04:
	case 0x43:
	case 0x5d:
		dst[dstPos] = src[srcPos + 2];
		dst[dstPos + 1] = src[srcPos + 1];
		dst[dstPos + 2] = src[srcPos];
		srcPos += 4;
		dstPos += 3;
		break;
	case 0x05:
		dst[dstPos] = src[srcPos + 2];
		dst[dstPos + 1] = src[srcPos + 1];
		dst[dstPos + 2] = src[srcPos];
		dst[dstPos + 3] = src[srcPos + 3];
		srcPos += 4;
		dstPos += 4;
		break;
	case 0x10:
		if (info->bpp == 8) {
			packed = PackRedNibbles(info, src, srcPos, x, width);
		} else {
			packed = lib_A2B580_00A24C90(src + srcPos);
			srcPos += 4;
			packed <<= 4;
			x++;
			if (x < width) {
				packed |= (lib_A2B580_00A24C90(src + srcPos) / 16) & 0x0f;
				srcPos += 4;
			}
		}
		dst[dstPos++] = (unsigned char)packed;
		break;
	case 0x11:
		if (info->bpp == 8) {
			pixel = lib_A2B580_00A24C90(&info->palette[src[srcPos]].blue);
			srcPos += 1;
		} else {
			pixel = lib_A2B580_00A24C90(src + srcPos);
			srcPos += 4;
		}
		dst[dstPos] = (unsigned char)pixel;
		dstPos += 1;
		break;
	case 0x12:
		if (info->bpp == 8) {
			pixel = lib_A2B4C0_00A24C90(&info->palette[src[srcPos]].blue);
			srcPos += 1;
		} else {
			pixel = lib_A2B4C0_00A24C90(src + srcPos);
			srcPos += 4;
		}
		dst[dstPos] = (unsigned char)pixel;
		dstPos += 1;
		break;
	case 0x13:
		if (info->bpp <= 8) {
			pixel = lib_A2B410_00A24C90(&info->palette[src[srcPos]].blue);
			srcPos += 1;
		} else {
			pixel = lib_A2B410_00A24C90(src + srcPos);
			srcPos += 4;
		}
		dst[dstPos] = (unsigned char)(pixel >> 8);
		dst[dstPos + 1] = (unsigned char)pixel;
		dstPos += 2;
		break;
	case 0x14:
	case 0x5b:
		pixel = lib_A2B340_00A24C90(src + srcPos);
		dst[dstPos] = (unsigned char)(pixel >> 8);
		dst[dstPos + 1] = (unsigned char)pixel;
		srcPos += 4;
		dstPos += 2;
		break;
	case 0x15:
		pixel = lib_A2B910_00A24C90(src + srcPos);
		dst[dstPos] = (unsigned char)(pixel >> 8);
		dst[dstPos + 1] = (unsigned char)pixel;
		srcPos += 4;
		dstPos += 2;
		break;
	case 0x16:
		dst[dstPos] = src[srcPos + 3];
		dst[dstPos + 1] = src[srcPos + 2];
		dst[dstPos + 2] = src[srcPos + 1];
		dst[dstPos + 3] = src[srcPos];
		srcPos += 4;
		dstPos += 4;
		break;
	case 0x42:
		*(unsigned short *)(dst + dstPos) = lib_A2B3C0_00A24C90(src + srcPos);
		srcPos += 4;
		dstPos += 2;
		break;
	case 0x44:
	case 0x60:
		packed = 0;
		for (bit = 7; bit >= 0 && x < width; bit--) {
			packed |= (src[srcPos++] & 1) << bit;
			x++;
		}
		dst[dstPos++] = (unsigned char)packed;
		x--;
		break;
	case 0x5a:
		pixel = lib_A2B300_00A24C90(src + srcPos);
		dst[dstPos] = (unsigned char)(pixel >> 8);
		dst[dstPos + 1] = (unsigned char)pixel;
		srcPos += 4;
		dstPos += 2;
		break;
	case 0x5c:
		pixel = lib_A2B6C0_00A24C90(src + srcPos);
		dst[dstPos] = (unsigned char)(pixel >> 8);
		dst[dstPos + 1] = (unsigned char)pixel;
		srcPos += 4;
		dstPos += 2;
		break;
	case 0x5e:
		dst[dstPos] = src[srcPos + 3];
		dst[dstPos + 1] = src[srcPos + 2];
		dst[dstPos + 2] = src[srcPos + 1];
		dst[dstPos + 3] = src[srcPos];
		srcPos += 4;
		dstPos += 4;
		break;
	case 0x61:
		packed = PackRedNibbles(info, src, srcPos, x, width);
		dst[dstPos++] = (unsigned char)packed;
		break;
	case 0x64:
		if (info->bpp == 8) {
			dst[dstPos++] = info->palette[src[srcPos++]].alpha;
		} else {
			dst[dstPos++] = src[srcPos + 3];
			srcPos += 4;
		}
		break;
	case 0x65:
		if (info->bpp <= 8) {
			if (info->redBits > 1)
				dst[dstPos] = info->palette[src[srcPos]].red;
			else if (info->greenBits > 1)
				dst[dstPos] = info->palette[src[srcPos]].green;
			else if (info->blueBits > 1)
				dst[dstPos] = info->palette[src[srcPos]].blue;
			dst[dstPos + 1] = info->palette[src[srcPos]].alpha;
			srcPos += 1;
		} else {
			if (info->redBits > 1)
				dst[dstPos] = src[srcPos + 2];
			else if (info->greenBits > 1)
				dst[dstPos] = src[srcPos + 1];
			else if (info->blueBits > 1)
				dst[dstPos] = src[srcPos];
			dst[dstPos + 1] = src[srcPos + 3];
			srcPos += 4;
		}
		dstPos += 2;
		break;
	case 0x66:
		pixel = lib_A2B790_00A24C90(src + srcPos);
		dst[dstPos] = (unsigned char)pixel;
		dst[dstPos + 1] = (unsigned char)(pixel >> 8);
		dst[dstPos + 2] = (unsigned char)(pixel >> 16);
		srcPos += 4;
		dstPos += 3;
		break;
	case 0x67:
		*(unsigned short *)(dst + dstPos) = lib_A2B380_00A24C90(src + srcPos);
		srcPos += 4;
		dstPos += 2;
		break;
	case 0x6a:
		*(unsigned int *)(dst + dstPos) = lib_A2B860_00A24C90(src + srcPos);
		srcPos += 4;
		dstPos += 4;
		break;
	case 0x6d:
		*(unsigned short *)(dst + dstPos) = lib_A2B6C0_00A24C90(src + srcPos);
		srcPos += 4;
		dstPos += 2;
		break;
	case 0x78:
		*(unsigned short *)(dst + dstPos) = lib_A2B340_00A24C90(src + srcPos);
		srcPos += 4;
		dstPos += 2;
		break;
	case 0x7b:
		dst[dstPos++] = src[srcPos++];
		break;
	case 0x7d:
		dst[dstPos] = src[srcPos];
		dst[dstPos + 1] = src[srcPos + 1];
		dst[dstPos + 2] = src[srcPos + 2];
		dst[dstPos + 3] = src[srcPos + 3];
		srcPos += 4;
		dstPos += 4;
		break;
	case 0x7e:
		*(unsigned short *)(dst + dstPos) = lib_A2B300_00A24C90(src + srcPos);
		srcPos += 4;
		dstPos += 2;
		break;
	case 0x7f:
		dst[dstPos] = src[srcPos];
		dst[dstPos + 1] = src[srcPos + 1];
		dst[dstPos + 2] = src[srcPos + 2];
		dstPos += 3;
		srcPos += 4;
		break;
	}

	*xPtr = x;
	*yPtr = y;
	*srcPosPtr = srcPos;
	*dstPosPtr = dstPos;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
