#include <algorithm>
#include "cISTETerrain.h"
#include "SC4DrawContext.h"

struct cTerrainVertex_00754F10
{
	float x;
	float y;
	float z;
	float pad_0x0C[5];
};

struct cCellRect_00754F10
{
	int left;
	int top;
	int right;
	int bottom;
};

extern int DAT_00b4c74c_00754F10;                // vertices per row
extern int DAT_00b4c750_00754F10;                // number of rows
extern cTerrainVertex_00754F10 *DAT_00b4c758_00754F10;    // terrain vertices
extern cTerrainVertex_00754F10 *DAT_00b4c75c_00754F10;    // lowest allowed vertices
extern bool *DAT_00b4c6c0_00754F10;              // per-row flags, meaning unknown
extern bool *DAT_00b4c6bc_00754F10;              // per-row flags, meaning unknown
extern int *DAT_00b4c6d8_00754F10;               // first column of each row
extern int *DAT_00b4c6d4_00754F10;               // end column of each row
extern unsigned short DAT_00b4c6dc_00754F10[];          // quad indices, one diagonal
extern unsigned short DAT_00b4c6e8_00754F10[];          // quad indices, the other diagonal

// (not std::min: the original tests a < b)
template <class T> inline const T &Min_00754F10(const T &a, const T &b) { return a < b ? a : b; }

inline int GetRowCount_00754F10() { return DAT_00b4c750_00754F10; }
inline int GetFirstColumn_00754F10(int row) { return DAT_00b4c6d8_00754F10[row]; }
inline int GetEndColumn_00754F10(int row) { return DAT_00b4c6d4_00754F10[row]; }

inline void GetClampedVertex_00754F10(cTerrainVertex_00754F10 &vertex, const cTerrainVertex_00754F10 *vertices, int index)
{
	vertex = vertices[index];
	vertex.y = std::max(vertex.y, DAT_00b4c75c_00754F10[index].y);
}

class cSTETerrainView3D_00754F10
{
public:
	void DrawCells(const cCellRect_00754F10 &cells, SC4DrawContext *drawContext);

	uint8_t pad_0x00[0x20];
	cISTETerrain *mTerrain;   // +0x20
	uint8_t pad_0x24[0x98];
	uint32_t mFirstRow;       // +0xBC
	uint32_t mEndRow;         // +0xC0
};

#pragma code_seg(".text$00754F10")
void cSTETerrainView3D_00754F10::DrawCells(const cCellRect_00754F10 &cells, SC4DrawContext *drawContext)
{
	int cornerOffsets[4] = { 0, 1, DAT_00b4c74c_00754F10, DAT_00b4c74c_00754F10 + 1 };
	cTerrainVertex_00754F10 corners[4];
	drawContext->SetVertexBuffer(11, 4, corners);

	int firstRow = std::max(0, cells.top);
	int endRow = Min_00754F10<int>(cells.bottom, GetRowCount_00754F10());
	firstRow = std::max<int>(firstRow, mFirstRow);
	endRow = Min_00754F10<int>(mEndRow, endRow);
	for (int row = firstRow; row < endRow - 1; ++row)
	{
		if (DAT_00b4c6c0_00754F10[row] || DAT_00b4c6c0_00754F10[row + 1] || DAT_00b4c6bc_00754F10[row] || DAT_00b4c6bc_00754F10[row + 1])
		{
			int column = std::max<int>(cells.left, GetFirstColumn_00754F10(row));
			int endColumn = Min_00754F10<int>(GetEndColumn_00754F10(row), cells.right);
			for (; column < endColumn; ++column)
			{
				int rowStart = DAT_00b4c74c_00754F10 * row;
				const cTerrainVertex_00754F10 *vertices = DAT_00b4c758_00754F10;
				for (int i = 0; i < 4; ++i)
					GetClampedVertex_00754F10(corners[i], vertices, rowStart + column + cornerOffsets[i]);
				drawContext->SetIndexBuffer(6, mTerrain->IsTriangulationFlipped(column, row) ? DAT_00b4c6dc_00754F10 : DAT_00b4c6e8_00754F10);
				drawContext->DrawPrimsIndexed(0, 0, 6);
			}
		}
	}
}
#pragma code_seg()


// submitted: noratheexplora; model Claude Opus 5.6
