// flags: icl
// Index in the plain w * h image of the pixel stored at (x, y) of the bit-interleaved one: the bits of y * w + x are dealt
// in turns to the new column and the new row, as long as each still has bits to receive.
#pragma code_seg(".text$00A2CD40")
int lib_A2CD40(int x, int y, int w, int h)
{
	int column = 0, row = 0;
	int columnBit = 0, rowBit = 0;
	int size = 1;
	int index = y * w + x;

	for (; size < w || size < h; size += size) {
		if (size < w) {
			column |= (index & 1) << columnBit;
			columnBit++;
			index >>= 1;
		}
		if (size < h) {
			row |= (index & 1) << rowBit;
			rowBit++;
			index >>= 1;
		}
	}
	return column + row * w;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
