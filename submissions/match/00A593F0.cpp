// flags: icl
#pragma code_seg(".text$00A593F0")
void lib_A593F0(unsigned char *dst, int stride, unsigned char *src)
{
	int n = 0;
	unsigned char a0 = src[0];
	unsigned char a1 = src[1];
	unsigned char a2, a3, a4, a5, a6, a7;
	int half, row, col, code;
	unsigned int bits;

	src += 2;
	if (a0 > a1) {
		a2 = (unsigned char)((6 * a0 + 1 * a1 + 3) / 7);
		a3 = (unsigned char)((5 * a0 + 2 * a1 + 3) / 7);
		a4 = (unsigned char)((4 * a0 + 3 * a1 + 3) / 7);
		a5 = (unsigned char)((3 * a0 + 4 * a1 + 3) / 7);
		a6 = (unsigned char)((2 * a0 + 5 * a1 + 3) / 7);
		a7 = (unsigned char)((1 * a0 + 6 * a1 + 3) / 7);
	} else {
		a2 = (unsigned char)((4 * a0 + 1 * a1 + 2) / 5);
		a3 = (unsigned char)((3 * a0 + 2 * a1 + 2) / 5);
		a4 = (unsigned char)((2 * a0 + 3 * a1 + 2) / 5);
		a5 = (unsigned char)((1 * a0 + 4 * a1 + 2) / 5);
		a6 = 0;
		a7 = 255;
	}
	for (half = 0; half < 2; half++) {
		bits = *(unsigned int *)src;
		src += 3;
		for (row = 0; row < 2; row++) {
			for (col = 0; col < 4; col++) {
				code = bits & 7;
				bits >>= 3;
				switch (code) {
				case 0: dst[n * 4 + 3] = a0; break;
				case 1: dst[n * 4 + 3] = a1; break;
				case 2: dst[n * 4 + 3] = a2; break;
				case 3: dst[n * 4 + 3] = a3; break;
				case 4: dst[n * 4 + 3] = a4; break;
				case 5: dst[n * 4 + 3] = a5; break;
				case 6: dst[n * 4 + 3] = a6; break;
				case 7: dst[n * 4 + 3] = a7; break;
				}
				n++;
			}
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
