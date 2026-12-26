// flags: icl
#pragma code_seg(".text$00A2CC60")
// Rearranges a 16-bit image stored in 64x64 pages into plain rows. In a page, a cell of 16x8 pixels holds
// its left and right 8 columns in turns, 2 bytes apart. Images narrower than 16 pixels have no pages.
int UnpagePixels16_00A2CC60(unsigned char *src, unsigned char *dst, int width, int height)
{
	int x, y;
	int rowStart, rowOffset;
	int column, row, bit, position;
	int pageX, pageY, blockX, blockY;

	for (y = 0; y < height; y++) {
		rowStart = y * width;
		rowOffset = rowStart * 2;
		for (x = 0; x < width; x++) {
			column = x;
			row = y;
			bit = 0;
			if (width >= 16) {
				pageX = x & ~63;
				pageY = y >> 6;
				blockX = (x & 7) + (y & 0x38);
				blockY = ((x & 0x30) >> 1) + (y & 7);
				bit = (x & 8) * 2;
				column = pageX + blockX;
				row = pageY * 32 + blockY;
			}
			position = (column + row * width) * 32 + bit;
			*(unsigned short *)(dst + rowOffset + x * 2) = *(unsigned short *)(src + (position >> 3));
		}
	}
	return 1;
}
// submitted: alfrothull; model claude-opus-5-6
