// flags: icl
struct Pixel32_00A419E0 { unsigned char blue, green, red, alpha; };
extern short lumaBlocks_BAF820_00A419E0[4][8][8];
extern short cbBlock_BAFA20_00A419E0[8][8];
extern short crBlock_BAFAA0_00A419E0[8][8];
extern unsigned char clamp8_BAFD40_00A419E0[];
#define CLAMP8(v) clamp8_BAFD40_00A419E0[(v) >> 16]
#pragma code_seg(".text$00A419E0")
void gimex_A419E0_00A419E0(Pixel32_00A419E0 *dst, int pitch, int alphaPitch, int block, int chromaRow, int chromaColumn, unsigned char *alpha)
{
	for (int y = 0; y < 8; y += 2) {
		Pixel32_00A419E0 *nextRow = dst + (pitch >> 2);
		unsigned char *nextAlpha = alpha + (alphaPitch >> 1);
		short *lumaRow = lumaBlocks_BAF820_00A419E0[block][y];
		for (int x = 0; x < 8; x += 2) {
			int cb = cbBlock_BAFA20_00A419E0[chromaRow + (y >> 1)][chromaColumn + (x >> 1)];
			int cr = crBlock_BAFAA0_00A419E0[chromaRow + (y >> 1)][chromaColumn + (x >> 1)];
			int red = cr * 0x19893;
			int greenCr = cr * 0xd021;
			int greenCb = cb * 0x6419;
			int blue = cb * 0x2049c;
			int luma = lumaRow[x] * 0x129fc + 0x7ff0;
			dst[x + 1].alpha = alpha[x >> 1] << 4;
			dst[x].red = CLAMP8(red + luma);
			dst[x].blue = CLAMP8(blue + luma);
			dst[x].green = CLAMP8(luma - greenCr - greenCb);
			luma = lumaRow[x + 1] * 0x129fc + 0x7ff0;
			dst[x].alpha = alpha[x >> 1] & 0xf0;
			dst[x + 1].red = CLAMP8(red + luma);
			dst[x + 1].blue = CLAMP8(blue + luma);
			dst[x + 1].green = CLAMP8(luma - greenCr - greenCb);
			luma = lumaRow[x + 8] * 0x129fc + 0x7ff0;
			nextRow[x + 1].alpha = nextAlpha[x >> 1] << 4;
			nextRow[x].red = CLAMP8(red + luma);
			nextRow[x].blue = CLAMP8(blue + luma);
			nextRow[x].green = CLAMP8(luma - greenCr - greenCb);
			luma = lumaRow[x + 9] * 0x129fc + 0x7ff0;
			nextRow[x].alpha = nextAlpha[x >> 1] & 0xf0;
			nextRow[x + 1].red = CLAMP8(red + luma);
			nextRow[x + 1].blue = CLAMP8(blue + luma);
			nextRow[x + 1].green = CLAMP8(luma - greenCr - greenCb);
		}
		alpha += (alphaPitch >> 1) * 2;
		dst += (pitch >> 2) * 2;
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
