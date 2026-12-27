// flags: icl
#include <string.h>
#pragma code_seg(".text$00A1F530")
void tile8_A1F530(int w, int h, int srcW, int srcH, int pitch, unsigned char *src, unsigned char *dst)
{
	int x, y, j;
	for (y = 0; y < h; y += 4) {
		int rows;
		unsigned char *s;
		if (srcH < y + 4) {
			rows = srcH - y;
			if (rows > 4)
				rows = 4;
			else if (rows < 0)
				rows = 0;
		} else {
			rows = 4;
		}
		s = src + pitch * y;
		for (x = 0; x < w; x += 4) {
			int cols, padcols, tx, ty, bx, by, oddRow, block;
			unsigned char *d;
			if (srcW < x + 4) {
				cols = srcW - x;
				if (cols > 4)
					cols = 4;
				else if (cols < 0)
					cols = 0;
				padcols = 4 - cols;
			} else {
				cols = 4;
				padcols = 0;
			}
			tx = x >> 2;
			ty = y >> 2;
			by = ty >> 1;
			oddRow = ty & 1;
			bx = tx >> 1;
			block = (tx & 1) + (bx + by * (((w >> 2) + 1) >> 1)) * 4;
			block += oddRow * 2;
			d = dst + block * 64;
			for (j = 0; j < 4; j++) {
				if (j < rows) {
					memcpy(d, s + pitch * j, cols * 4);
					if (padcols == 4)
						memset(d, 0, 16);
					if (padcols)
						memset(d + cols * 4, *s, padcols * 4);
				} else if (rows) {
					memset(d, *s, 16);
				} else {
					memset(d, 0, 16);
				}
				d += 16;
			}
			s += 16;
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
