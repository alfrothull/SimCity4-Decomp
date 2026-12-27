// flags: icl
// Origin: Gimex/codex, the EA image library that is linked into the game (macroblock codec).
struct Pixel32 { unsigned char blue, green, red, alpha; };
struct MacroblockHeader { // of the whole picture
	unsigned int id; // 'G', 'M', width / 16, height / 16
	unsigned int size : 20;
	unsigned int alphaFormat : 2; // 1: 4 bits per pixel, otherwise 8
	unsigned int pad_0x04_22 : 10;
};
extern int tablesReady_BAFF40;
extern unsigned char *bitStream_BAF000;
extern int bitPosition_BAF004;
extern int predictor_BAFB28;
extern int predictor_BAFB24;
extern int predictor_BAFB20;
void initClampTables_A42110(void);
void decodeMacroblock_A41F30(int isLast, int flag2, int flag4);
// Each writes one 8 x 8 block of the decoded macroblock. alphaPitch: image width; block: number of the luma block.
void writeOpaque_A41790(Pixel32 *dst, int pitch, int alphaPitch, int block, int chromaRow, int chromaColumn);
void writeAlpha4_A419E0(Pixel32 *dst, int pitch, int alphaPitch, int block, int chromaRow, int chromaColumn, unsigned char *alpha);
void writeAlpha8_A41CA0(Pixel32 *dst, int pitch, int alphaPitch, int block, int chromaRow, int chromaColumn, unsigned char *alpha);

#define FLAG_ALPHA 1

#pragma code_seg(".text$00A42260")
// Decodes a picture of 16 x 16 macroblocks to 32-bit pixels; pitch is in bytes. With FLAG_ALPHA an uncompressed alpha plane is
// located at the end of the stream, but that flag also selects the row-order loop, which writes opaque pixels only; the
// column-order loop tests the flag again, so its alpha calls never run (the original does the same). Returns 0 without a header.
int gimex_A42260(Pixel32 *dst, int pitch, MacroblockHeader *header, int width, int height, int flags)
{
	unsigned char *alpha;
	int remaining, x, y;

	if (!tablesReady_BAFF40) {
		initClampTables_A42110();
		tablesReady_BAFF40 = 1;
	}
	if (header) {
		if (flags & FLAG_ALPHA) {
			int streamSize = header->size;
			unsigned int alphaSize = width * height;
			if (header->alphaFormat == 1)
				alphaSize >>= 1;
			streamSize -= alphaSize;
			alpha = (unsigned char *)header + streamSize;
		}
		width = (width + 15) & ~15;
		height = (height + 15) & ~15;
		remaining = (height >> 4) * (width >> 4);
		bitStream_BAF000 = (unsigned char *)(header + 1);
		bitPosition_BAF004 = 0;
		predictor_BAFB28 = 0;
		predictor_BAFB24 = 0;
		predictor_BAFB20 = 0;
		if (flags & FLAG_ALPHA) {
			for (y = 0; y < height; y += 16) {
				for (x = 0; x < width; x += 16) {
					Pixel32 *pixels = dst + (pitch >> 2) * y + x;
					int isLast = remaining == 1;
					decodeMacroblock_A41F30(isLast, (flags & 2) ? 1 : 0, (flags & 4) ? 1 : 0);
					writeOpaque_A41790(pixels, pitch, width, 0, 0, 0);
					writeOpaque_A41790(pixels + 8, pitch, width, 1, 0, 4);
					writeOpaque_A41790(pixels + (pitch >> 2) * 8, pitch, width, 2, 4, 0);
					writeOpaque_A41790(pixels + (pitch >> 2) * 8 + 8, pitch, width, 3, 4, 4);
					remaining--;
				}
			}
		} else {
			for (x = 0; x < width; x += 16) {
				for (y = 0; y < height; y += 16) {
					Pixel32 *pixels = dst + x + (pitch >> 2) * y;
					int isLast = remaining == 1;
					decodeMacroblock_A41F30(isLast, 0, 0);
					if (!(flags & FLAG_ALPHA)) {
						writeOpaque_A41790(pixels, pitch, width, 0, 0, 0);
						writeOpaque_A41790(pixels + 8, pitch, width, 1, 0, 4);
						writeOpaque_A41790(pixels + (pitch >> 2) * 8, pitch, width, 2, 4, 0);
						writeOpaque_A41790(pixels + (pitch >> 2) * 8 + 8, pitch, width, 3, 4, 4);
					} else if (header->alphaFormat == 1) {
						unsigned char *alphaBlock = alpha + (x >> 1) + (width >> 1) * y;
						writeAlpha4_A419E0(pixels, pitch, width, 0, 0, 0, alphaBlock);
						writeAlpha4_A419E0(pixels + 8, pitch, width, 1, 0, 4, alphaBlock + 4);
						writeAlpha4_A419E0(pixels + (pitch >> 2) * 8, pitch, width, 2, 4, 0, alphaBlock + (width >> 1) * 8);
						writeAlpha4_A419E0(pixels + (pitch >> 2) * 8 + 8, pitch, width, 3, 4, 4, alphaBlock + (width >> 1) * 8 + 4);
					} else {
						unsigned char *alphaBlock = alpha + x + width * y;
						writeAlpha8_A41CA0(pixels, pitch, width, 0, 0, 0, alphaBlock);
						writeAlpha8_A41CA0(pixels + 8, pitch, width, 1, 0, 4, alphaBlock + 8);
						writeAlpha8_A41CA0(pixels + (pitch >> 2) * 8, pitch, width, 2, 4, 0, alphaBlock + width * 8);
						writeAlpha8_A41CA0(pixels + (pitch >> 2) * 8 + 8, pitch, width, 3, 4, 4, alphaBlock + width * 8 + 8);
					}
					remaining--;
				}
			}
		}
		return 1;
	}
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
