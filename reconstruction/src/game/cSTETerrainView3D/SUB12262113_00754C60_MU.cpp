#include <algorithm>
#include "cISTETerrain.h"
#include "SC4DrawContext.h"

struct cTerrainVertex_00754C60
{
	float x;
	float y;
	float z;
	float pad_0x0C[5];
};

struct cCellRect_00754C60
{
	int left;
	int top;
	int right;
	int bottom;
};

extern int DAT_00b4c74c_00754C60;                // vertices per row
extern int DAT_00b4c750_00754C60;                // number of rows
extern cTerrainVertex_00754C60 *DAT_00b4c758_00754C60;    // terrain vertices
extern cTerrainVertex_00754C60 *DAT_00b4c75c_00754C60;    // lowest allowed vertices
extern bool *DAT_00b4c6d0_00754C60;              // per-row flags, meaning unknown
extern bool *DAT_00b4c6cc_00754C60;              // per-row flags, meaning unknown
extern int *DAT_00b4c6d8_00754C60;               // first column of each row
extern int *DAT_00b4c6d4_00754C60;               // end column of each row
extern unsigned short DAT_00b4c6dc_00754C60[];          // quad indices, one diagonal
extern unsigned short DAT_00b4c6e8_00754C60[];          // quad indices, the other diagonal

// (not std::min: the original tests a < b)
template <class T> inline const T &Min_00754C60(const T &a, const T &b) { return a < b ? a : b; }

inline int GetRowCount_00754C60() { return DAT_00b4c750_00754C60; }
inline int GetFirstColumn_00754C60(int row) { return DAT_00b4c6d8_00754C60[row]; }
inline int GetEndColumn_00754C60(int row) { return DAT_00b4c6d4_00754C60[row]; }

inline void GetClampedVertex_00754C60(cTerrainVertex_00754C60 &vertex, const cTerrainVertex_00754C60 *vertices, int index)
{
	vertex = vertices[index];
	vertex.y = std::max(vertex.y, DAT_00b4c75c_00754C60[index].y);
}

class cSTETerrainView3D_00754C60
{
public:
	void DrawCells(const cCellRect_00754C60 &cells, SC4DrawContext *drawContext);

	uint8_t pad_0x00[0x20];
	cISTETerrain *mTerrain;   // +0x20
	uint8_t pad_0x24[0x68];
	uint32_t mFirstRow;       // +0x8C
	uint32_t mEndRow;         // +0x90
};

#pragma code_seg(".text$00754C60")
void cSTETerrainView3D_00754C60::DrawCells(const cCellRect_00754C60 &cells, SC4DrawContext *drawContext)
{
	int cornerOffsets[4] = { 0, 1, DAT_00b4c74c_00754C60, DAT_00b4c74c_00754C60 + 1 };
	cTerrainVertex_00754C60 corners[4];
	drawContext->SetVertexBuffer(11, 4, corners);

	int firstRow = std::max(0, cells.top);
	int endRow = Min_00754C60<int>(cells.bottom, GetRowCount_00754C60());
	firstRow = std::max<int>(firstRow, mFirstRow);
	endRow = Min_00754C60<int>(mEndRow, endRow);
	for (int row = firstRow; row < endRow - 1; ++row)
	{
		if (DAT_00b4c6d0_00754C60[row] || DAT_00b4c6d0_00754C60[row + 1] || DAT_00b4c6cc_00754C60[row] || DAT_00b4c6cc_00754C60[row + 1])
		{
			int column = std::max<int>(cells.left, GetFirstColumn_00754C60(row));
			int endColumn = Min_00754C60<int>(GetEndColumn_00754C60(row), cells.right);
			for (; column < endColumn; ++column)
			{
				int rowStart = DAT_00b4c74c_00754C60 * row;
				const cTerrainVertex_00754C60 *vertices = DAT_00b4c758_00754C60;
				for (int i = 0; i < 4; ++i)
					GetClampedVertex_00754C60(corners[i], vertices, rowStart + column + cornerOffsets[i]);
				drawContext->SetIndexBuffer(6, mTerrain->IsTriangulationFlipped(column, row) ? DAT_00b4c6dc_00754C60 : DAT_00b4c6e8_00754C60);
				drawContext->DrawPrimsIndexed(0, 0, 6);
			}
		}
	}
}
#pragma code_seg()


// submitted: noratheexplora; model Claude Opus 5.6
