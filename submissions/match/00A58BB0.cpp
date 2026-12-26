// flags: icl
struct Pixel32 {
	unsigned char b, g, r, a;
};
#pragma code_seg(".text$00A58BB0")
void lib_A58BB0(unsigned char *dst, int stride, unsigned char *src, int redInLowBits, int bigEndian)
{
	Pixel32 color[4];
	unsigned int c0, c1;
	int y;

	if (!bigEndian) {
		c0 = ((unsigned short *)src)[0];
		c1 = ((unsigned short *)src)[1];
	} else {
		c0 = (src[0] << 8) | src[1];
		c1 = (src[2] << 8) | src[3];
	}
	if (redInLowBits) {
		if (c0 > c1) {
			color[0].a = 255;
			color[0].r = (unsigned char)(((c0 & 31) * 255 + 16) / 31);
			color[0].g = (unsigned char)((((c0 >> 5) & 31) * 255 + 16) / 31);
			color[0].b = (unsigned char)((((c0 >> 10) & 31) * 255 + 16) / 31);
			color[1].a = 255;
			color[1].r = (unsigned char)(((c1 & 31) * 255 + 16) / 31);
			color[1].g = (unsigned char)((((c1 >> 5) & 31) * 255 + 16) / 31);
			color[1].b = (unsigned char)((((c1 >> 10) & 31) * 255 + 16) / 31);
			color[2].a = 255;
			color[2].r = (unsigned char)((color[0].r * 5 + color[1].r * 3) >> 3);
			color[2].g = (unsigned char)((color[0].g * 5 + color[1].g * 3) >> 3);
			color[2].b = (unsigned char)((color[0].b * 5 + color[1].b * 3) >> 3);
			color[3].a = 255;
			color[3].r = (unsigned char)((color[0].r * 3 + color[1].r * 5) >> 3);
			color[3].g = (unsigned char)((color[0].g * 3 + color[1].g * 5) >> 3);
			color[3].b = (unsigned char)((color[0].b * 3 + color[1].b * 5) >> 3);
		} else {
			color[0].a = 255;
			color[0].r = (unsigned char)(((c0 & 31) * 255 + 16) / 31);
			color[0].g = (unsigned char)((((c0 >> 5) & 31) * 255 + 16) / 31);
			color[0].b = (unsigned char)((((c0 >> 10) & 31) * 255 + 16) / 31);
			color[1].a = 255;
			color[1].r = (unsigned char)(((c1 & 31) * 255 + 16) / 31);
			color[1].g = (unsigned char)((((c1 >> 5) & 31) * 255 + 16) / 31);
			color[1].b = (unsigned char)((((c1 >> 10) & 31) * 255 + 16) / 31);
			color[2].a = 255;
			color[2].r = (unsigned char)((color[0].r + color[1].r) >> 1);
			color[2].g = (unsigned char)((color[0].g + color[1].g) >> 1);
			color[2].b = (unsigned char)((color[0].b + color[1].b) >> 1);
			color[3].b = 0;
			color[3].g = 0;
			color[3].r = 0;
			color[3].a = 0;
		}
	} else {
		if (c0 > c1) {
			color[0].a = 255;
			color[0].r = (unsigned char)((((c0 >> 11) & 31) * 255 + 16) / 31);
			color[0].g = (unsigned char)((((c0 >> 5) & 63) * 255 + 32) / 63);
			color[0].b = (unsigned char)(((c0 & 31) * 255 + 16) / 31);
			color[1].a = 255;
			color[1].r = (unsigned char)((((c1 >> 11) & 31) * 255 + 16) / 31);
			color[1].g = (unsigned char)((((c1 >> 5) & 63) * 255 + 32) / 63);
			color[1].b = (unsigned char)(((c1 & 31) * 255 + 16) / 31);
			color[2].a = 255;
			color[2].r = (unsigned char)((color[0].r * 5 + color[1].r * 3) >> 3);
			color[2].g = (unsigned char)((color[0].g * 5 + color[1].g * 3) >> 3);
			color[2].b = (unsigned char)((color[0].b * 5 + color[1].b * 3) >> 3);
			color[3].a = 255;
			color[3].r = (unsigned char)((color[0].r * 3 + color[1].r * 5) >> 3);
			color[3].g = (unsigned char)((color[0].g * 3 + color[1].g * 5) >> 3);
			color[3].b = (unsigned char)((color[0].b * 3 + color[1].b * 5) >> 3);
		} else {
			color[0].a = 255;
			color[0].r = (unsigned char)((((c0 >> 11) & 31) * 255 + 16) / 31);
			color[0].g = (unsigned char)((((c0 >> 5) & 63) * 255 + 32) / 63);
			color[0].b = (unsigned char)(((c0 & 31) * 255 + 16) / 31);
			color[1].a = 255;
			color[1].r = (unsigned char)((((c1 >> 11) & 31) * 255 + 16) / 31);
			color[1].g = (unsigned char)((((c1 >> 5) & 63) * 255 + 32) / 63);
			color[1].b = (unsigned char)(((c1 & 31) * 255 + 16) / 31);
			color[2].a = 255;
			color[2].r = (unsigned char)((color[0].r + color[1].r) >> 1);
			color[2].g = (unsigned char)((color[0].g + color[1].g) >> 1);
			color[2].b = (unsigned char)((color[0].b + color[1].b) >> 1);
			color[3].b = 0;
			color[3].g = 0;
			color[3].r = 0;
			color[3].a = 0;
		}
	}
	if (!bigEndian) {
		for (y = 0; y < 4; y++) {
			((Pixel32 *)dst)[0] = color[src[4 + y] & 3];
			((Pixel32 *)dst)[1] = color[(src[4 + y] >> 2) & 3];
			((Pixel32 *)dst)[2] = color[(src[4 + y] >> 4) & 3];
			((Pixel32 *)dst)[3] = color[(src[4 + y] >> 6) & 3];
			dst += stride;
		}
	} else {
		for (y = 0; y < 4; y++) {
			((Pixel32 *)dst)[3] = color[src[4 + y] & 3];
			((Pixel32 *)dst)[2] = color[(src[4 + y] >> 2) & 3];
			((Pixel32 *)dst)[1] = color[(src[4 + y] >> 4) & 3];
			((Pixel32 *)dst)[0] = color[(src[4 + y] >> 6) & 3];
			dst += stride;
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
