// flags: icl
// Gimex TGA writer: packs one scanline for the file. Palettised lines have one byte per pixel, true-colour lines
// are BGRA. With 'packed' the line is run-length encoded. Returns the number of bytes written.
__forceinline unsigned int ggeti(const void *src, int bytes)
{
	if (bytes == 1)
		return *(const unsigned char *)src;
	else if (bytes == 2)
		return *(const unsigned short *)src;
	else if (bytes == 4)
		return *(const unsigned int *)src;
	else if (bytes == 3)
		return (((const unsigned char *)src)[2] << 16) | (((const unsigned char *)src)[1] << 8) | ((const unsigned char *)src)[0];
	return 0;
}
// Number of equal pixels at the start of src, 128 at most.
__forceinline int CountRun(const unsigned char *src, int width, int bytes)
{
	int run = 0;
	if (width > 128)
		width = 128;
	while (run < width && ggeti(src, bytes) == ggeti(src + run * bytes, bytes))
		run++;
	return run;
}
#pragma code_seg(".text$00A08C50")
int TGA_packline_A08C50(const unsigned char *src, unsigned char *line, int width, int bits, const unsigned char *remap,
                        int packed, int alphabits)
{
	unsigned char *dst = line;
	if (bits == 15)
		bits = 16;
	if (!packed) {
		for (int x = 0; x < width; x++) {
			if (bits == 32) {
				dst[0] = src[0];
				dst[1] = src[1];
				dst[2] = src[2];
				dst[3] = src[3];
				dst += 4;
				src += 4;
			} else if (bits == 24) {
				dst[0] = src[0];
				dst[1] = src[1];
				dst[2] = src[2];
				dst += 3;
				src += 4;
			} else if (bits == 16) {
				int a = 255;
				if (alphabits)
					a = src[3] >> 7;
				int r = src[2] >> 3;
				int g = src[1] >> 3;
				int b = src[0] >> 3;
				*(unsigned short *)dst = (a << 15) | (r << 10) | (g << 5) | b;
				dst += 2;
				src += 4;
			} else if (bits == 8) {
				*dst++ = remap[*src++];
			}
		}
	} else {
		int bytes = bits == 8 ? 1 : 4;
		while (width > 0) {
			int run = CountRun(src, width, bytes);
			int next = CountRun(src + run * bytes, width - run, bytes);
			if (run >= 3 || (run >= 2 && (next >= 2 || bits > 8))) {
				*dst++ = (run - 1) | 0x80;
				if (bits == 32) {
					dst[0] = src[0];
					dst[1] = src[1];
					dst[2] = src[2];
					dst[3] = src[3];
					dst += 4;
					src += run * 4;
				} else if (bits == 24) {
					dst[0] = src[0];
					dst[1] = src[1];
					dst[2] = src[2];
					dst += 3;
					src += run * 4;
				} else if (bits == 16) {
					int a = 255;
					if (alphabits)
						a = src[3] >> 7;
					int r = src[2] >> 3;
					int g = src[1] >> 3;
					int b = src[0] >> 3;
					*(unsigned short *)dst = (a << 15) | (r << 10) | (g << 5) | b;
					dst += 2;
					src += run * 4;
				} else if (bits == 8) {
					*dst++ = remap[*src];
					src += run;
				}
				width -= run;
			} else {
				int count = 1;
				while (count < width && count < 128) {
					int ahead = CountRun(src + count * bytes, width - count, bytes);
					if (ahead >= 3 || (ahead >= 2 && bits > 8))
						break;
					count++;
				}
				if (count >= width - 3)
					count = width;
				if (count > 128)
					count = 128;
				*dst++ = count - 1;
				while (count--) {
					width--;
					if (bits == 32) {
						dst[3] = src[3];
						dst[2] = src[2];
						dst[1] = src[1];
						dst[0] = src[0];
						dst += 4;
						src += 4;
					} else if (bits == 24) {
						dst[2] = src[2];
						dst[1] = src[1];
						dst[0] = src[0];
						dst += 3;
						src += 4;
					} else if (bits == 16) {
						int a = 255;
						if (alphabits)
							a = src[3] >> 7;
						int r = src[2] >> 3;
						int g = src[1] >> 3;
						int b = src[0] >> 3;
						*(unsigned short *)dst = (a << 15) | (r << 10) | (g << 5) | b;
						dst += 2;
						src += 4;
					} else if (bits == 8) {
						*dst++ = remap[*src];
						src++;
					}
				}
			}
		}
	}
	return dst - line;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
