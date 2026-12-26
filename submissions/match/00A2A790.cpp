// flags: icl
// Each one unpacks a 15, 16, 24 or 32 bit pixel to four 8-bit channels.
unsigned int lib_A2AC50_00A2A790(unsigned int pixel);
unsigned int lib_A2AD00_00A2A790(unsigned int pixel);
unsigned int lib_A2ADA0_00A2A790(unsigned int pixel);
unsigned int lib_A2AE40_00A2A790(unsigned int pixel);
unsigned int lib_A2AF60_00A2A790(unsigned int pixel);
unsigned int lib_A2B010_00A2A790(unsigned int pixel);
unsigned int lib_A2B120_00A2A790(unsigned int pixel);
unsigned int lib_A2B1B0_00A2A790(unsigned int pixel);
unsigned int lib_A2B250_00A2A790(unsigned int pixel);
unsigned int lib_A2DF90_00A2A790(unsigned int pixel);

#define PIXEL_CODE_MASK 0x7f

#pragma code_seg(".text$00A2A790")
// Reads one pixel with the given code from src and stores it as four 8-bit channels, or as one byte for a
// palette index. Moves both byte positions; bitPos tells which part of a shared byte holds the pixel.
void lib_A2A790_00A2A790(int code, int *dstPosPtr, int *srcPosPtr, unsigned char *dst, unsigned char *src,
	int *bitPosPtr)
{
	int dstPos = *dstPosPtr;
	int srcPos = *srcPosPtr;
	int bitPos = *bitPosPtr;
	unsigned int index;

	switch (code & PIXEL_CODE_MASK) {
	case 0x7f:
		dst[dstPos + 3] = 0xff;
		dst[dstPos + 2] = src[srcPos + 2];
		dst[dstPos + 1] = src[srcPos + 1];
		dst[dstPos] = src[srcPos];
		srcPos += 3;
		dstPos += 4;
		break;
	case 0x7e:
		*(unsigned int *)(dst + dstPos) = lib_A2AC50_00A2A790(*(unsigned short *)(src + srcPos));
		srcPos += 2;
		dstPos += 4;
		break;
	case 0x7a:
		index = src[srcPos];
		if (bitPos & 1)
			srcPos++;
		else
			index >>= 4;
		dst[dstPos++] = index & 0x0f;
		break;
	case 0x78:
		*(unsigned int *)(dst + dstPos) = lib_A2AD00_00A2A790(*(unsigned short *)(src + srcPos));
		srcPos += 2;
		dstPos += 4;
		break;
	case 0x6d:
		*(unsigned int *)(dst + dstPos) = lib_A2B120_00A2A790(*(unsigned short *)(src + srcPos));
		srcPos += 2;
		dstPos += 4;
		break;
	case 0x6a:
		*(unsigned int *)(dst + dstPos) = lib_A2B250_00A2A790(src[srcPos + 2] << 16 | src[srcPos + 1] << 8 | src[srcPos]);
		srcPos += 4;
		dstPos += 4;
		break;
	case 0x67:
		*(unsigned int *)(dst + dstPos) = lib_A2ADA0_00A2A790(*(unsigned short *)(src + srcPos));
		srcPos += 2;
		dstPos += 4;
		break;
	case 0x66:
		*(unsigned int *)(dst + dstPos) = lib_A2B1B0_00A2A790(src[srcPos + 2] << 16 | src[srcPos + 1] << 8 | src[srcPos]);
		srcPos += 3;
		dstPos += 4;
		break;
	case 0x65:
		dst[dstPos + 3] = src[srcPos + 1];
		dst[dstPos + 2] = src[srcPos];
		dst[dstPos + 1] = src[srcPos];
		dst[dstPos] = src[srcPos];
		srcPos += 2;
		dstPos += 4;
		break;
	case 0x7d:
	case 0x62:
	case 0x61:
	case 0x60:
		dst[dstPos + 3] = src[srcPos + 3];
		dst[dstPos + 2] = src[srcPos + 2];
		dst[dstPos + 1] = src[srcPos + 1];
		dst[dstPos] = src[srcPos];
		srcPos += 4;
		dstPos += 4;
		break;
	case 0x5e:
		dst[dstPos + 3] = src[srcPos];
		dst[dstPos + 2] = src[srcPos + 1];
		dst[dstPos + 1] = src[srcPos + 2];
		dst[dstPos] = src[srcPos + 3];
		srcPos += 4;
		dstPos += 4;
		break;
	case 0x5c:
		*(unsigned int *)(dst + dstPos) = lib_A2B120_00A2A790(src[srcPos] << 8 | src[srcPos + 1]);
		srcPos += 2;
		dstPos += 4;
		break;
	case 0x5a:
		*(unsigned int *)(dst + dstPos) = lib_A2AC50_00A2A790(src[srcPos] << 8 | src[srcPos + 1]);
		srcPos += 2;
		dstPos += 4;
		break;
	case 0x44:
		index = src[srcPos];
		if ((bitPos & 7) == 7)
			srcPos++;
		else
			index >>= 7 - (bitPos & 7);
		dst[dstPos++] = index & 1;
		break;
	case 0x42:
		*(unsigned int *)(dst + dstPos) = lib_A2AE40_00A2A790(*(unsigned short *)(src + srcPos));
		srcPos += 2;
		dstPos += 4;
		break;
	case 0x1e:
	case 0x16:
		dst[dstPos + 3] = src[srcPos];
		dst[dstPos + 2] = src[srcPos + 1];
		dst[dstPos + 1] = src[srcPos + 2];
		dst[dstPos] = src[srcPos + 3];
		srcPos += 4;
		dstPos += 4;
		break;
	case 0x15:
		*(unsigned int *)(dst + dstPos) = lib_A2B010_00A2A790(src[srcPos] << 8 | src[srcPos + 1]);
		srcPos += 2;
		dstPos += 4;
		break;
	case 0x5b:
	case 0x14:
		*(unsigned int *)(dst + dstPos) = lib_A2AD00_00A2A790(src[srcPos] << 8 | src[srcPos + 1]);
		srcPos += 2;
		dstPos += 4;
		break;
	case 0x13:
		*(unsigned int *)(dst + dstPos) = lib_A2DF90_00A2A790(src[srcPos] << 8 | src[srcPos + 1]);
		srcPos += 2;
		dstPos += 4;
		break;
	case 0x58:
	case 0x18:
	case 0x10:
		index = src[srcPos];
		if (bitPos & 1)
			srcPos++;
		else
			index >>= 4;
		dst[dstPos++] = index & 0x0f;
		break;
	case 0x05:
		dst[dstPos + 2] = src[srcPos];
		dst[dstPos + 1] = src[srcPos + 1];
		dst[dstPos] = src[srcPos + 2];
		dst[dstPos + 3] = src[srcPos + 3];
		srcPos += 4;
		dstPos += 4;
		break;
	case 0x5d:
	case 0x43:
	case 0x04:
		dst[dstPos + 3] = 0xff;
		dst[dstPos + 2] = src[srcPos];
		dst[dstPos + 1] = src[srcPos + 1];
		dst[dstPos] = src[srcPos + 2];
		srcPos += 3;
		dstPos += 4;
		break;
	case 0x03:
		*(unsigned int *)(dst + dstPos) = lib_A2AF60_00A2A790(*(unsigned short *)(src + srcPos));
		srcPos += 2;
		dstPos += 4;
		break;
	case 0x7b:
	case 0x64:
	case 0x59:
	case 0x41:
	case 0x19:
	case 0x12:
	case 0x11:
	case 0x02:
		dst[dstPos++] = src[srcPos++];
		break;
	case 0x79:
	case 0x40:
	case 0x01:
		index = src[srcPos];
		if (bitPos & 1) {
			index >>= 4;
			srcPos++;
		}
		dst[dstPos++] = index & 0x0f;
		break;
	}

	*dstPosPtr = dstPos;
	*srcPosPtr = srcPos;
	*bitPosPtr = bitPos;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
