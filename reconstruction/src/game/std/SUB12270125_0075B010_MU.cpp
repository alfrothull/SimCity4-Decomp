#include <vector>
#include <list>
typedef unsigned int uint32_t;

struct cCellRange_0075B010
{
	int mFirst;
	int mLast;
};

struct cCellRow_0075B010
{
	uint32_t mRow;
	std::list<cCellRange_0075B010> mRanges;
};

struct cTextureRun_0075B010
{
	uint32_t mTextureID;
	std::list<cCellRange_0075B010> mColumns;
};

inline int Max(int a, int b) { return b > a ? b : a; }
inline int Min_0075B010(int a, int b) { return a < b ? a : b; }

extern int *DAT_00b4c6d4_0075B010;   // one past the last visible column of each row
extern int *DAT_00b4c6d8_0075B010;   // first visible column of each row

class cSTETerrainView3D_0075B010
{
public:
	bool FUN_0075b010(uint32_t row, const cTextureRun_0075B010 &run, std::vector<cCellRow_0075B010> &cellRows);
};

#pragma code_seg(".text$0075B010")
// Adds the visible part of a texture run to the cell rows; returns whether any of it is visible.
bool cSTETerrainView3D_0075B010::FUN_0075b010(uint32_t row, const cTextureRun_0075B010 &run, std::vector<cCellRow_0075B010> &cellRows)
{
	cCellRow_0075B010 *cellRow = 0;
	for (std::list<cCellRange_0075B010>::const_iterator it = run.mColumns.begin(), last = run.mColumns.end(); it != last; ++it)
	{
		cCellRange_0075B010 visible;
		visible.mFirst = Max(DAT_00b4c6d8_0075B010[row], it->mFirst);
		visible.mLast = Min_0075B010(it->mLast, DAT_00b4c6d4_0075B010[row] - 1);
		if (visible.mFirst <= visible.mLast)
		{
			if (!cellRow)
			{
				cellRows.push_back(cCellRow_0075B010());
				cellRow = &cellRows.back();
				cellRow->mRow = row;
				cellRow->mRanges.push_back(visible);
			}
			else
			{
				cellRow->mRanges.push_back(visible);
			}
		}
	}
	return cellRow != 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
