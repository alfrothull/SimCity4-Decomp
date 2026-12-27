// flags: icl
#include <string.h>
#pragma code_seg(".text$00A27820")
void untile8_A27820(int w, int h, int stride, unsigned char *src, unsigned char *dst)
{
	int x, y, r, bw, bh;
	for (y = 0; y < h; y += 4) {
		unsigned char *row;
		bh = h - y;
		if (bh > 4)
			bh = 4;
		row = dst + stride * y;
		for (x = 0; x < w; x += 4) {
			unsigned char *s;
			int tx, ty, bx, by, oddRow, block;
			bw = w - x;
			if (bw > 4)
				bw = 4;
			tx = x >> 2;
			ty = y >> 2;
			by = ty >> 1;
			oddRow = ty & 1;
			bx = tx >> 1;
			block = (tx & 1) + (bx + by * (((w >> 2) + 1) >> 1)) * 4;
			block += oddRow * 2;
			s = src + block * 64;
			for (r = 0; r < bh; r++) {
				memcpy(row + stride * r, s, bw * 4);
				s += 16;
			}
			row += 16;
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
