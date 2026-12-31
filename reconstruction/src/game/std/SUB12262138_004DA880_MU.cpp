// cSC4ViewInputControlZone_004DA880, flood fill: the cells of one kind that touch the start cell.
// Zone type 0 is the dezone tool: it takes zoned cells, every other tool takes unzoned ones.
#include <list>
#include <algorithm>
#include <stdlib.h>
#include "cISC4City.h"
#include "cISC4LotManager.h"
#include "cISC4ZoneManager.h"

struct tCell_004DA880
{
	int x, z;
	tCell_004DA880(int cellX, int cellZ) : x(cellX), z(cellZ) {}
	bool operator==(const tCell_004DA880 &other) const { return x == other.x && z == other.z; }
};
typedef std::list<tCell_004DA880> tCellList_004DA880;

struct tCellRect_004DA880
{
	int left, top, right, bottom;
	tCellRect_004DA880(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
	int Width() const { return right - left + 1; }
	int Height() const { return bottom - top + 1; }
};

// One bit per cell, a column of 32-bit words for each x.
class cRZCellMapBool_004DA880
{
public:
	cRZCellMapBool_004DA880(unsigned int width, unsigned int height, const bool &fill);   // 0x4422A0
	virtual ~cRZCellMapBool_004DA880();
	void SetValue(unsigned int x, unsigned int z, const bool &value)
	{
		unsigned int index = z >> 5;
		if (value)
			mColumns[x][index] |= 1 << (z & 31);
		else
			mColumns[x][index] &= ~(1 << (z & 31));
	}

	unsigned int mWidth, mHeight, mWordsPerColumn;
	unsigned int **mColumns;                          // +0x10
};
class cSC4CellRegion_004DA880
{
public:
	cSC4CellRegion_004DA880(const tCellRect_004DA880 &bounds, bool fill) : mBounds_004DA880(bounds), mCells_004DA880(bounds.Width(), bounds.Height(), fill) {}
	void SetCell(int x, int z, bool value)
	{
		unsigned int column = x - mBounds_004DA880.left, row = z - mBounds_004DA880.top;
		mCells_004DA880.SetValue(column, row, value);
	}

	tCellRect_004DA880 mBounds_004DA880;
	cRZCellMapBool_004DA880 mCells_004DA880;                            // +0x10
};

extern cISC4City *gCity_004DA880;                        // 0xB43CEC

struct cSC4ViewInputControlZone_004DA880
{
	char pad_0x00[0x30];
	cISC4ZoneManager *mZoneManager;                   // +0x30
	cISC4LotManager *mLotManager;                     // +0x34
	char pad_0x38[4];
	int mZoneType;                                    // +0x3c
	bool CanFillCell(const tCell_004DA880 &cell, const tCell_004DA880 &start, int maximumDistance, const tCellList_004DA880 &cells);
	cSC4CellRegion_004DA880 *FloodFillRegion(tCell_004DA880 start);
};

// A cell can be filled when its zone suits the tool, it is not in the list yet and it is less than
// maximumDistance cells from the start on both axes.
#pragma code_seg(".text$004DA880")
bool cSC4ViewInputControlZone_004DA880::CanFillCell(const tCell_004DA880 &cell, const tCell_004DA880 &start, int maximumDistance, const tCellList_004DA880 &cells)
{
	bool result = false;
	int type = mZoneManager->GetZoneType(cell.x, cell.z);
	if (mZoneType == 0)
	{
		if (type != 0 && type != 0xf && type != 0xb && type != 0xc)
		{
			if (std::find(cells.begin(), cells.end(), cell) == cells.end()
				&& abs(start.x - cell.x) < maximumDistance && abs(start.z - cell.z) < maximumDistance)
				result = true;
		}
	}
	else if (type == 0)
	{
		if (std::find(cells.begin(), cells.end(), cell) == cells.end()
			&& abs(start.x - cell.x) < maximumDistance && abs(start.z - cell.z) < maximumDistance
			&& mLotManager->CanCreateLot(cell.x, cell.z, 1, 1, 1, 0, 0) == 8)
			result = true;
	}
	return result;
}
#pragma code_seg()

// Region of the cells connected with the start cell, or 0 when the start cell itself cannot be filled.
// The caller owns the region.
#pragma code_seg(".text$004DAA20")
cSC4CellRegion_004DA880 *cSC4ViewInputControlZone_004DA880::FloodFillRegion(tCell_004DA880 start)
{
	cISC4City *city = gCity_004DA880;
	int lastX = city->CellCountX() - 1;
	int lastZ = city->CellCountZ() - 1;
	tCellList_004DA880 cells;
	if (CanFillCell(start, start, 8, cells))
		cells.push_back(start);

	tCellRect_004DA880 bounds(start.x, start.z, start.x, start.z);
	for (tCellList_004DA880::iterator it = cells.begin(); it != cells.end(); ++it)
	{
		if ((*it).x < bounds.left)
			bounds.left = (*it).x;
		if ((*it).x > bounds.right)
			bounds.right = (*it).x;
		if ((*it).z < bounds.top)
			bounds.top = (*it).z;
		if ((*it).z > bounds.bottom)
			bounds.bottom = (*it).z;
		if ((*it).z > 0)
		{
			tCell_004DA880 next((*it).x, (*it).z - 1);
			if (CanFillCell(next, start, 8, cells))
				cells.push_back(next);
		}
		if ((*it).z < lastZ)
		{
			tCell_004DA880 next((*it).x, (*it).z + 1);
			if (CanFillCell(next, start, 8, cells))
				cells.push_back(next);
		}
		if ((*it).x > 0)
		{
			tCell_004DA880 next((*it).x - 1, (*it).z);
			if (CanFillCell(next, start, 8, cells))
				cells.push_back(next);
		}
		if ((*it).x < lastX)
		{
			tCell_004DA880 next((*it).x + 1, (*it).z);
			if (CanFillCell(next, start, 8, cells))
				cells.push_back(next);
		}
	}
	if (!cells.empty())
	{
		cSC4CellRegion_004DA880 *region = new cSC4CellRegion_004DA880(bounds, false);
		for (tCellList_004DA880::iterator it = cells.begin(); it != cells.end(); ++it)
			region->SetCell((*it).x, (*it).z, true);
		return region;
	}
	return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
