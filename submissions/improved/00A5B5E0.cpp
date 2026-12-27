// flags: icl

// Compresses width * height 32-bit pixels at src into 8-byte 4x4 blocks at dst.
void lib_A5B540_00A5B5E0(unsigned int *src, unsigned char *dst, unsigned int width, unsigned int height);

#define SIGNATURE_BYTE  0xfb
#define MAX_SHORT_SIZE  16000000
#define OPTION_MODE_1   0x100
#define OPTION_MODE_200 0x200
#define OPTION_FLAG_4   4
#define OPTION_FLAG_8   8
#define PIXEL_BYTES     4
#define HEADER_BYTES    8
#define BLOCK_BYTES     8

#pragma code_seg(".text$00A5B5E0")
// Writes the header (type, signature byte, source size, mode) and the compressed blocks. Returns the bytes written.
int __stdcall lib_A5B5E0_00A5B5E0(unsigned char *dst, void *src, int srcBytes, int *options)
{
	int flags = 0;
	bool large = false;
	int mode;
	int width = 4;
	int height;
	int blocks;

	if (srcBytes > MAX_SHORT_SIZE)
		large = true;
	if (options)
		flags = *options;
	if (flags & OPTION_MODE_1)
		mode = 1;
	else if (flags & OPTION_MODE_200)
		mode = 0x200;
	else
		mode = 0;
	if (flags & OPTION_FLAG_4)
		mode |= 4;
	if (flags & OPTION_FLAG_8)
		mode = 0;

	height = srcBytes / (width * PIXEL_BYTES);

	if (flags & OPTION_MODE_1) {
		if (!large) {
			dst[0] = 0x1a;
			dst[1] = SIGNATURE_BYTE;
		} else {
			dst[0] = 0x9a;
			dst[1] = SIGNATURE_BYTE;
		}
	} else if (flags & OPTION_MODE_200) {
		if (!large) {
			dst[0] = 0x1c;
			dst[1] = SIGNATURE_BYTE;
		} else {
			dst[0] = 0x9c;
			dst[1] = SIGNATURE_BYTE;
		}
	} else if (flags & OPTION_FLAG_8) {
		if (!large) {
			dst[0] = 0x28;
			dst[1] = SIGNATURE_BYTE;
		} else {
			dst[0] = 0xa8;
			dst[1] = SIGNATURE_BYTE;
		}
	} else {
		if (!large) {
			dst[0] = 0x18;
			dst[1] = SIGNATURE_BYTE;
		} else {
			dst[0] = 0x98;
			dst[1] = SIGNATURE_BYTE;
		}
	}

	if (!large) {
		dst[2] = (unsigned char)((unsigned int)srcBytes >> 16);
		dst[3] = (unsigned char)((unsigned int)srcBytes >> 8);
		dst[4] = (unsigned char)srcBytes;
		dst[5] = (unsigned char)mode;
	} else {
		dst[2] = (unsigned char)((unsigned int)srcBytes >> 24);
		dst[3] = (unsigned char)((unsigned int)srcBytes >> 16);
		dst[4] = (unsigned char)((unsigned int)srcBytes >> 8);
		dst[5] = (unsigned char)srcBytes;
		dst[6] = (unsigned char)mode;
	}

	blocks = (height + 3) / 4;
	lib_A5B540_00A5B5E0((unsigned int *)src, dst + HEADER_BYTES, width, height);
	return blocks * BLOCK_BYTES + HEADER_BYTES;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A5B5E0
