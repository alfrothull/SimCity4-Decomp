// flags: icl
struct Pixel32_00A42260 { unsigned char blue, green, red, alpha; };
struct MacroblockHeader_00A42260 {
	unsigned int id;
	unsigned int size : 20;
	unsigned int alphaFormat : 2;
	unsigned int pad_0x04_22 : 10;
};
extern int tablesReady_BAFF40_00A42260;
extern unsigned char *bitStream_BAF000_00A42260;
extern int bitPosition_BAF004_00A42260;
extern int predictor_BAFB28_00A42260;
extern int predictor_BAFB24_00A42260;
extern int predictor_BAFB20_00A42260;
void initClampTables_A42110_00A42260(void);
void decodeMacroblock_A41F30_00A42260(int isLast, int flag2, int flag4);
void writeOpaque_A41790_00A42260(Pixel32_00A42260 *dst, int pitch, int alphaPitch, int block, int chromaRow, int chromaColumn);
void writeAlpha4_A419E0_00A42260(Pixel32_00A42260 *dst, int pitch, int alphaPitch, int block, int chromaRow, int chromaColumn, unsigned char *alpha);
void writeAlpha8_A41CA0_00A42260(Pixel32_00A42260 *dst, int pitch, int alphaPitch, int block, int chromaRow, int chromaColumn, unsigned char *alpha);
#pragma code_seg(".text$00A42260")
int gimex_A42260_00A42260(Pixel32_00A42260 *dst, int pitch, MacroblockHeader_00A42260 *header, int width, int height, int flags)
{
	unsigned char *alpha;
	int remaining, x, y;
	int hasAlpha;

	if (!tablesReady_BAFF40_00A42260) {
		initClampTables_A42110_00A42260();
		tablesReady_BAFF40_00A42260 = 1;
	}
	if (!header)
		return 0;
	hasAlpha = flags & 1;
	if (hasAlpha) {
		unsigned int alphaSize = width * height;
		if (header->alphaFormat == 1)
			alphaSize >>= 1;
		alpha = (unsigned char *)header + (header->size - alphaSize);
	}
	width = (width + 15) & ~15;
	height = (height + 15) & ~15;
	remaining = (height >> 4) * (width >> 4);
	bitStream_BAF000_00A42260 = (unsigned char *)(header + 1);
	bitPosition_BAF004_00A42260 = 0;
	predictor_BAFB28_00A42260 = 0;
	predictor_BAFB24_00A42260 = 0;
	predictor_BAFB20_00A42260 = 0;
	if (flags & 1) {
		for (y = 0; y < height; y += 16) {
			for (x = 0; x < width; x += 16) {
				Pixel32_00A42260 *pixels = dst + (pitch >> 2) * y + x;
				decodeMacroblock_A41F30_00A42260(remaining == 1, (flags & 2) ? 1 : 0, (flags & 4) ? 1 : 0);
				writeOpaque_A41790_00A42260(pixels, pitch, width, 0, 0, 0);
				writeOpaque_A41790_00A42260(pixels + 8, pitch, width, 1, 0, 4);
				writeOpaque_A41790_00A42260(pixels + (pitch >> 2) * 8, pitch, width, 2, 4, 0);
				writeOpaque_A41790_00A42260(pixels + (pitch >> 2) * 8 + 8, pitch, width, 3, 4, 4);
				remaining--;
			}
		}
	} else {
		for (x = 0; x < width; x += 16) {
			for (y = 0; y < height; y += 16) {
				Pixel32_00A42260 *pixels = dst + x + (pitch >> 2) * y;
				decodeMacroblock_A41F30_00A42260(remaining == 1, 0, 0);
				if (hasAlpha) {
					if (header->alphaFormat == 1) {
						unsigned char *alphaBlock = alpha + (x >> 1) + (width >> 1) * y;
						writeAlpha4_A419E0_00A42260(pixels, pitch, width, 0, 0, 0, alphaBlock);
						writeAlpha4_A419E0_00A42260(pixels + 8, pitch, width, 1, 0, 4, alphaBlock + 4);
						writeAlpha4_A419E0_00A42260(pixels + (pitch >> 2) * 8, pitch, width, 2, 4, 0, alphaBlock + (width >> 1) * 8);
						writeAlpha4_A419E0_00A42260(pixels + (pitch >> 2) * 8 + 8, pitch, width, 3, 4, 4, alphaBlock + (width >> 1) * 8 + 4);
					} else {
						unsigned char *alphaBlock = alpha + x + width * y;
						writeAlpha8_A41CA0_00A42260(pixels, pitch, width, 0, 0, 0, alphaBlock);
						writeAlpha8_A41CA0_00A42260(pixels + 8, pitch, width, 1, 0, 4, alphaBlock + 8);
						writeAlpha8_A41CA0_00A42260(pixels + (pitch >> 2) * 8, pitch, width, 2, 4, 0, alphaBlock + width * 8);
						writeAlpha8_A41CA0_00A42260(pixels + (pitch >> 2) * 8 + 8, pitch, width, 3, 4, 4, alphaBlock + width * 8 + 8);
					}
				} else {
					writeOpaque_A41790_00A42260(pixels, pitch, width, 0, 0, 0);
					writeOpaque_A41790_00A42260(pixels + 8, pitch, width, 1, 0, 4);
					writeOpaque_A41790_00A42260(pixels + (pitch >> 2) * 8, pitch, width, 2, 4, 0);
					writeOpaque_A41790_00A42260(pixels + (pitch >> 2) * 8 + 8, pitch, width, 3, 4, 4);
				}
				remaining--;
			}
		}
	}
	return 1;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A42260
