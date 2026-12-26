// flags: icl
int __stdcall lib_A59820_00A598B0(unsigned char *src);
int __stdcall lib_A59850_00A598B0(unsigned char *src);
int __stdcall lib_A59880_00A598B0(unsigned char *src);
void lib_A58BB0_00A598B0(unsigned char *dst, int stride, unsigned char *src, int redInLowBits, int bigEndian);
void lib_A593F0_00A598B0(unsigned char *dst, int stride, unsigned char *src);
void lib_A59690_00A598B0(unsigned char *dst, int stride, unsigned char *src);
#pragma code_seg(".text$00A598B0")
int __stdcall lib_A598B0(unsigned char *dst, unsigned char *src, int *blockBytes)
{
	unsigned char *out = dst;
	int size, redInLowBits, premultiplied, i;
	int isType1A, isType1C, isType28;

	if (src[0] & 0x80) {
		size = src[2] << 24;
		size |= src[3] << 16;
		size |= src[4] << 8;
		size |= src[5];
		redInLowBits = src[6] & 4;
		premultiplied = src[6] & 8;
	} else {
		size = src[2] << 16;
		size |= src[3] << 8;
		size |= src[4];
		redInLowBits = src[5] & 4;
		premultiplied = src[5] & 8;
	}
	isType1A = lib_A59820_00A598B0(src);
	isType1C = lib_A59850_00A598B0(src);
	isType28 = lib_A59880_00A598B0(src);
	if (blockBytes)
		*blockBytes = size / 8;
	src += 8;
	if (isType1A) {
		for (i = 0; i < size; i += 64) {
			lib_A58BB0_00A598B0(out, 16, src + 8, redInLowBits, isType28);
			lib_A59690_00A598B0(out, 16, src);
			out += 64;
			src += 16;
		}
	} else if (isType1C) {
		for (i = 0; i < size; i += 64) {
			lib_A58BB0_00A598B0(out, 16, src + 8, redInLowBits, isType28);
			lib_A593F0_00A598B0(out, 16, src);
			out += 64;
			src += 16;
		}
	} else if (isType28) {
		for (i = 0; i < size; i += 64) {
			lib_A58BB0_00A598B0(out, 16, src, redInLowBits, isType28);
			out += 64;
			src += 8;
		}
	} else {
		for (i = 0; i < size; i += 64) {
			lib_A58BB0_00A598B0(out, 16, src, redInLowBits, isType28);
			out += 64;
			src += 8;
		}
	}
	if (premultiplied) {
		for (i = 0; i < size; i += 4) {
			if (dst[3]) {
				dst[2] = (unsigned char)((dst[2] * 255 + 128) / dst[3]);
				dst[1] = (unsigned char)((dst[1] * 255 + 128) / dst[3]);
				dst[0] = (unsigned char)((dst[0] * 255 + 128) / dst[3]);
			}
			dst += 4;
		}
	}
	return size;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
