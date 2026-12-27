// flags: icl
// Origin: EA codex library, linked into the game (S3TC encoder).

// DXT encoder (00A629A0): stride in bytes, weights for red, green and blue; returns the bytes written.
extern "C" int EncodeImage(int width, int height, int stride, unsigned char *src, unsigned char *dst, int flags, float *weights,
                           int colour555, int bigEndian);

#define MAX_SHORT_SIZE 16000000
#define OPTION_4       4
#define OPTION_8       8
#define OPTION_ALPHA_4BIT         0x100
#define OPTION_ALPHA_INTERPOLATED 0x200
#define HEADER_BYTES   8
#define PIXEL_BYTES    4

// Writes the lowest count bytes of value, high byte first.
__forceinline void PutBytes(void *dst, unsigned int value, int count)
{
	unsigned char *out = (unsigned char *)dst;
	switch (count) {
	case 1:
		out[0] = (unsigned char)value;
		break;
	case 2:
		out[0] = (unsigned char)(value >> 8);
		out[1] = (unsigned char)value;
		break;
	case 3:
		out[0] = (unsigned char)(value >> 16);
		out[1] = (unsigned char)(value >> 8);
		out[2] = (unsigned char)value;
		break;
	case 4:
		out[0] = (unsigned char)(value >> 24);
		out[1] = (unsigned char)(value >> 16);
		out[2] = (unsigned char)(value >> 8);
		out[3] = (unsigned char)value;
		break;
	}
}

#pragma code_seg(".text$00A63EE0")
// Writes a codex header (type, 0xfb, source size in 3 or 4 bytes, mode byte) and the DXT blocks for srcBytes of 32-bit pixels,
// taken as an image 4 pixels wide. Option 4 selects 1:5:5:5 end points, option 8 big-endian output. Returns the bytes written.
int __stdcall lib_A63EE0(unsigned char *dst, void *src, int srcBytes, int *optionPtr)
{
	int options = 0;
	int colour555 = 0;
	int bigEndian = 0;
	int large = 0;
	int width = 4;
	int mode;
	int height;
	float weights[3];

	weights[0] = 0.3f;
	weights[1] = 0.4f;
	weights[2] = 0.3f;
	if (srcBytes > MAX_SHORT_SIZE)
		large = 1;
	if (optionPtr)
		options = *optionPtr;
	if (options & OPTION_ALPHA_4BIT)
		mode = 1;
	else if (options & OPTION_ALPHA_INTERPOLATED)
		mode = 0x200;
	else
		mode = 0;
	if (options & OPTION_4) {
		colour555 = 1;
		mode |= 4;
	}
	if (options & OPTION_8) {
		bigEndian = 1;
		mode = 0;
	}

	height = srcBytes / (width * PIXEL_BYTES);

	if (options & OPTION_ALPHA_4BIT) {
		if (!large)
			PutBytes(dst, 0x1afb, 2);
		else
			PutBytes(dst, 0x9afb, 2);
	} else if (options & OPTION_ALPHA_INTERPOLATED) {
		if (!large)
			PutBytes(dst, 0x1cfb, 2);
		else
			PutBytes(dst, 0x9cfb, 2);
	} else if (options & OPTION_8) {
		if (!large) {
			PutBytes(dst, 0x28fb, 2);
			options &= ~OPTION_8;
		} else {
			PutBytes(dst, 0xa8fb, 2);
			options &= ~OPTION_8;
		}
	} else {
		if (!large)
			PutBytes(dst, 0x18fb, 2);
		else
			PutBytes(dst, 0x98fb, 2);
	}
	if (!large) {
		PutBytes(dst + 2, srcBytes, 3);
		PutBytes(dst + 5, mode, 1);
	} else {
		PutBytes(dst + 2, srcBytes, 4);
		PutBytes(dst + 6, mode, 1);
	}

	return EncodeImage(width, height, width * PIXEL_BYTES, (unsigned char *)src, dst + HEADER_BYTES, options & ~OPTION_4,
	                   weights, colour555, bigEndian) + HEADER_BYTES;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
