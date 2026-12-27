// flags: icl
#define RED(p) ((unsigned char)((p) >> 16))
#define GREEN(p) ((unsigned char)((p) >> 8))
#define BLUE(p) ((unsigned char)(p))
extern float g_block[6][8][8];	// 0..3 luminance, 4 Cb, 5 Cr

// Converts 8x8 pixels (0xAARRGGBB, pitch in pixels) to YCbCr: the luminance goes to block `block`, the chrominance is averaged
// over 2x2 pixels and goes to the 4x4 quarter of the Cb and Cr blocks that starts at (chromaRow, chromaCol).
// Values are scaled to video range (219/256 and 224/256) and cast to int, so they are truncated toward zero: chrominance after adding
// 0.5, luminance after subtracting 111, which stores it around 0.
#pragma code_seg(".text$00A3CC60")
void lib_A3CC60(const unsigned *src, int pitch, int block, int chromaRow, int chromaCol)
{
	float cb[8][8];
	float cr[8][8];
	int row, col;
	for (row = 0; row < 8; row++) {
		for (col = 0; col < 8; col++) {
			unsigned pixel = src[col];
			float y = 0.299f * RED(pixel) + 0.587f * GREEN(pixel) + 0.114f * BLUE(pixel);
			float u = (BLUE(pixel) - y) * (0.5f / (1.0f - 0.114f));
			float v = (RED(pixel) - y) * (0.5f / (1.0f - 0.299f));
			int lumaLevel = (int)(y * (219.0f / 256.0f) - 111.0f);
			int cbLevel = (int)(u * (224.0f / 256.0f) + 0.5f);
			int crLevel = (int)(v * (224.0f / 256.0f) + 0.5f);
			g_block[block][row][col] = (float)lumaLevel;
			cb[row][col] = (float)cbLevel;
			cr[row][col] = (float)crLevel;
		}
		src += pitch;
	}
	for (row = 0; row < 4; row++) {
		for (col = 0; col < 4; col++) {
			float u = (cb[row * 2][col * 2] + cb[row * 2][col * 2 + 1]
				+ cb[row * 2 + 1][col * 2] + cb[row * 2 + 1][col * 2 + 1]) * 0.25f;
			float v = (cr[row * 2][col * 2] + cr[row * 2][col * 2 + 1]
				+ cr[row * 2 + 1][col * 2] + cr[row * 2 + 1][col * 2 + 1]) * 0.25f;
			g_block[4][chromaRow + row][chromaCol + col] = u;
			g_block[5][chromaRow + row][chromaCol + col] = v;
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
