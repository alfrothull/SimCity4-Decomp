// flags: icl

// Scales a 5-bit colour value to 8 bits.
#define SCALE_5_TO_8(value) ((unsigned char)(((value) * 255 + 16) / 31))

#pragma code_seg(".text$00A25590")
// Unpacks a bottom-up image with rows padded to 4 bytes: up to 8 bits per pixel to one byte, more to BGRA. Returns 0 when
// the destination rows are too short or the pixel size is not known.
int lib_A25590_00A25590(unsigned char *dst, unsigned char *src, int width, int height, int bpp, int dstStride)
{
	int ok = 1;
	int srcStride;
	int x, y;

	if (dstStride < width)
		return 0;

	srcStride = ((width * bpp + 31) & ~31) / 8;
	for (y = 0; y < height; y++) {
		unsigned char *s = src + y * srcStride;
		unsigned char *d = dst + (height - 1 - y) * dstStride;

		switch (bpp) {
		case 1:
			for (x = 0; x < width; x++) {
				*d++ = (unsigned char)((*s >> (7 - (x & 7))) & 1);
				if ((x & 7) == 7)
					s++;
			}
			break;
		case 4:
			for (x = 0; x < width; x++) {
				if (x & 1) {
					*d = (unsigned char)(*s & 0x0f);
					s++;
				} else {
					*d = (unsigned char)((*s >> 4) & 0x0f);
				}
				d++;
			}
			break;
		case 8:
			for (x = 0; x < width; x++) {
				*d = *s;
				s++;
				d++;
			}
			break;
		case 16:
			for (x = 0; x < width; x++) {
				d[0] = SCALE_5_TO_8(s[0] & 0x1f);
				d[1] = SCALE_5_TO_8(((s[1] & 3) << 3) | ((s[0] >> 5) & 7));
				d[2] = SCALE_5_TO_8((s[1] >> 2) & 0x1f);
				d[3] = 0xff;
				s += 2;
				d += 4;
			}
			break;
		case 24:
			for (x = 0; x < width; x++) {
				d[0] = s[0];
				d[1] = s[1];
				d[2] = s[2];
				d[3] = 0xff;
				s += 3;
				d += 4;
			}
			break;
		case 32:
			// The original has this bug: it moves on by 5 bytes in the source and 8 in the destination.
			for (x = 0; x < width; x++) {
				*d++ = *s++;
				*d++ = *s++;
				*d++ = *s++;
				*d++ = *s++;
				s++;
				d += 4;
			}
			break;
		default:
			ok = 0;
			break;
		}
	}
	return ok;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
