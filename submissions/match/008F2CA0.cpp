// Rasterizer line setup: vertices in 1/16 pixel, computed in 1/32, depth in 16.16 with 64-bit math. Clips the line
// to the clip rectangle on both axes (swapped when the line is steep), computes the error term and
// calls one of four walkers. Names inferred.
#include <stdlib.h>
#pragma intrinsic(abs)
extern int *gRastBuf32;     // 0xB5C598 32-bit plane
extern short *gRastBuf16;   // 0xB5C59C 16-bit plane
extern int gRastPitch32;    // 0xB5C5A0 bytes
extern int gRastPitch16;    // 0xB5C5A4 bytes

struct RastVtx { int x, y, z; };

void RastWalkA(int *dst32, short *dst16, int z, int zStep, int colStep32, int rowStep32, int colStep16, int rowStep16, int minorStep, int majorStep, int count, int a12, int error);   // 0x8F2AC0
void RastWalkB(int *dst32, short *dst16, int z, int zStep, int colStep32, int rowStep32, int colStep16, int rowStep16, int minorStep, int majorStep, int count, int a12, int error);   // 0x8F2B40
void RastWalkC(int *dst32, short *dst16, int z, int zStep, int colStep32, int rowStep32, int colStep16, int rowStep16, int minorStep, int majorStep, int count, int a12, int error);   // 0x8F2B90
void RastWalkD(int *dst32, short *dst16, int z, int zStep, int colStep32, int rowStep32, int colStep16, int rowStep16, int minorStep, int majorStep, int count, int a12, int error);   // 0x8F2C10

__forceinline void Swap(int &a, int &b)
{
	int old = a;
	a = b;
	b = old;
}

struct RastCtx {
	char pad_0x00[0xbc];
	int clipX, clipY, clipW, clipH;   // +0xBC
	void SetupLine(RastVtx *a, RastVtx *b, int unused, bool a4, bool a5, int a6);
};

#pragma code_seg(".text$008F2CA0")
void RastCtx::SetupLine(RastVtx *a, RastVtx *b, int unused, bool a4, bool a5, int a6)
{
	// p runs along the long axis (x unless the line is steep), q along the other one
	int p0 = a->x * 2 + 1;
	int q0 = a->y * 2 + 1;
	int p1 = b->x * 2 + 1;
	int q1 = b->y * 2 + 1;
	int major = abs(p1 - p0);
	int minor = abs(q1 - q0);
	bool steep = false;
	if (minor > major) {
		steep = true;
		Swap(major, minor);
	}

	int clipP0 = clipX;
	int clipP1 = clipW + clipX - 1;
	int clipQ0 = clipY;
	int clipQ1 = clipH + clipY - 1;
	bool reversed = false;
	if (p0 > p1)
		Swap(clipP0, clipP1);
	if (q0 > q1)
		Swap(clipQ0, clipQ1);
	if (steep) {
		Swap(clipP0, clipQ0);
		Swap(clipP1, clipQ1);
		Swap(p0, q0);
		Swap(p1, q1);
	}
	if (clipP0 > clipP1) {
		Swap(clipP0, clipP1);
		Swap(clipQ0, clipQ1);
		Swap(p0, p1);
		Swap(q0, q1);
		reversed = true;
	}

	int side = (q0 <= q1) ? 1 : -1;
	int col = p0 >> 5;
	int row = q0 >> 5;
	int lastCol = p1 >> 5;
	int lastRow = q1 >> 5;

	// does the line cover the first and the last pixel?
	bool drawFirst, drawLast;
	if (reversed) {
		drawFirst = !(p0 & 0x10) && abs((q0 & 0x1f) - 0x10) + abs((p0 & 0x1f) - 0x10) > 0x10;
		drawLast = (p1 & 0x10) || abs((q1 & 0x1f) - 0x10) + abs((p1 & 0x1f) - 0x10) <= 0x10;
	} else {
		drawFirst = !(p0 & 0x10) || abs((q0 & 0x1f) - 0x10) + abs((p0 & 0x1f) - 0x10) <= 0x10;
		drawLast = (p1 & 0x10) && abs((q1 & 0x1f) - 0x10) + abs((p1 & 0x1f) - 0x10) > 0x10;
	}

	int minorStep = -minor * 2;
	int majorStep = major * 2;
	int subPixel = (col << 5) - p0 + 0x10;
	int error = ((row << 5) - q0 + 0x10) * majorStep * side + subPixel * minorStep;
	error = (error >> 5) + (majorStep >> 1);
	if (!drawFirst) {
		col++;
		error += minorStep;
		if (error < 0) {
			error += majorStep;
			row += side;
		}
	}
	if (!drawLast)
		lastCol--;
	if (error < 0) {
		row += side;
		error += majorStep;
	}
	if (error >= majorStep) {
		row -= side;
		error -= majorStep;
	}

	if (col < clipP0) {
		error += (clipP0 - col) * minorStep;
		while (error < 0) {
			error += majorStep;
			row += side;
		}
		col = clipP0;
	}
	if (lastCol > clipP1)
		lastCol = clipP1;
	if (col > lastCol)
		return;

	if (clipQ0 <= clipQ1) {
		if (row < clipQ0) {
			if (lastRow < clipQ0)
				return;
			error += (clipQ0 - row) * majorStep;
			row = clipQ0;
			if (error >= majorStep) {
				int skip = 1 - (error - majorStep) / minorStep;
				col += skip;
				error += skip * minorStep;
			}
		}
		if (lastRow > clipQ1) {
			if (row > clipQ1)
				return;
			int last = col - ((clipQ1 - row) * majorStep + error) / minorStep;
			if (lastCol > last)
				lastCol = last;
		}
	}
	if (clipQ0 >= clipQ1) {
		if (row > clipQ0) {
			if (lastRow > clipQ0)
				return;
			error += (row - clipQ0) * majorStep;
			row = clipQ0;
			if (error >= majorStep) {
				int skip = 1 - (error - majorStep) / minorStep;
				col += skip;
				error += skip * minorStep;
			}
		}
		if (lastRow < clipQ1) {
			if (row < clipQ1)
				return;
			int last = col - ((row - clipQ1) * majorStep + error) / minorStep;
			if (lastCol > last)
				lastCol = last;
		}
	}
	if (col > lastCol)
		return;

	int count = lastCol - col + 1;
	int z, zStep;
	if (reversed) {
		z = b->z << 16;
		zStep = (int)(((__int64)a->z - (__int64)b->z) * 0x200000 / (p1 - p0));
	} else {
		z = a->z << 16;
		zStep = (int)(((__int64)b->z - (__int64)a->z) * 0x200000 / (p1 - p0));
	}
	__int64 zOffset = (__int64)zStep * subPixel;
	if (zOffset < 0)
		z -= (int)(-zOffset >> 5);
	else
		z += (int)(zOffset >> 5);

	int index32, index16, colStep32, rowStep32, colStep16, rowStep16;
	if (steep) {
		int pitch32 = gRastPitch32 >> 2;
		index32 = pitch32 * col + row;
		colStep32 = pitch32;
		rowStep32 = side;
		int pitch16 = gRastPitch16 >> 1;
		index16 = pitch16 * col + row;
		colStep16 = pitch16;
		rowStep16 = side;
	} else {
		colStep32 = 1;
		colStep16 = 1;
		int pitch32 = gRastPitch32 >> 2;
		index32 = pitch32 * row + col;
		rowStep32 = pitch32 * side;
		int pitch16 = gRastPitch16 >> 1;
		index16 = pitch16 * row + col;
		rowStep16 = pitch16 * side;
	}

	int *dst32 = gRastBuf32 + index32;
	short *dst16 = gRastBuf16 + index16;
	if (a4) {
		if (a5)
			RastWalkC(dst32, dst16, z, zStep, colStep32, rowStep32, colStep16, rowStep16, minorStep, majorStep, count, a6, error);
		else
			RastWalkD(dst32, dst16, z, zStep, colStep32, rowStep32, colStep16, rowStep16, minorStep, majorStep, count, a6, error);
	} else {
		if (a5)
			RastWalkA(dst32, dst16, z, zStep, colStep32, rowStep32, colStep16, rowStep16, minorStep, majorStep, count, a6, error);
		else
			RastWalkB(dst32, dst16, z, zStep, colStep32, rowStep32, colStep16, rowStep16, minorStep, majorStep, count, a6, error);
	}
}
#pragma code_seg()
// submitted: alfrothull; model Claude Opus 5.6
