// flags: icl
// Rearranges a 16-bit image stored in plain rows into 64x64 pages. In a page, a cell of 16x8 pixels holds
// its left and right 8 columns in turns, 2 bytes apart. Images narrower than 16 pixels have no pages.
#pragma code_seg(".text$00A2CB70")
int lib_A2CB70(unsigned char *src, unsigned char *dst, int width, int height)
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
			*(unsigned short *)(dst + (position >> 3)) = *(unsigned short *)(src + rowOffset + x * 2);
		}
	}
	return 1;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
