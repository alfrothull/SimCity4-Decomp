// flags: icl
// Source pixel number for each output pixel: 128 entries for even 64-byte parts, 128 for odd ones.
extern unsigned int lib_pixelTable_B1BD20[256];

// Reads the 4-bit pixel that the table names; the even pixel is the low nibble.
#define READ_PIXEL(entry) \
	number = lib_pixelTable_B1BD20[entry]; \
	byteIndex = number >> 1; \
	shift = (number & 1) * 4; \
	pixel = (src[byteIndex] & (0x0f << shift)) >> shift

// Packs two pixels into output byte out + i.
#define WRITE_PAIR(i) \
	packed = 0; \
	READ_PIXEL(entry + (i) * 2); \
	packed |= pixel; \
	READ_PIXEL(entry + (i) * 2 + 1); \
	packed |= (pixel << 4) & 0xf0; \
	dst[out + (i)] = packed

#pragma code_seg(".text$00A2C3D0")
// Reorders the 4-bit pixels of one 256-byte block, 64 bytes at a time.
int lib_A2C3D0_00A2C3D0(unsigned char *src, unsigned char *dst)
{
	unsigned int part, group;
	unsigned int number, byteIndex, shift;
	unsigned char pixel, packed;
	int out = 0;

	for (part = 0; part < 4; part++) {
		int entry = (part & 1) << 7;
		for (group = 0; group < 16; group++) {
			WRITE_PAIR(0);
			WRITE_PAIR(1);
			WRITE_PAIR(2);
			WRITE_PAIR(3);
			entry += 8;
			out += 4;
		}
		src += 64;
	}
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
