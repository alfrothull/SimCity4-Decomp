#include <vector>
#include "gzcom.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"

struct cRect_006D7E50
{
	cRect_006D7E50() {}
	cRect_006D7E50(int32_t l, int32_t t, int32_t r, int32_t b) : left(l), top(t), right(r), bottom(b) {}
	cRect_006D7E50(const cRect_006D7E50 &other) : left(other.left), top(other.top), right(other.right), bottom(other.bottom) {}
	void Set(int32_t l, int32_t t, int32_t r, int32_t b) { left = l; top = t; right = r; bottom = b; }
	bool Contains(int32_t x, int32_t z) const { return x >= left && z >= top && x <= right && z <= bottom; }

	// How far the cell is from the rectangle, counted along the two axes.
	int32_t DistanceTo(int32_t x, int32_t z) const
	{
		int32_t distanceX = x < left ? left - x : x > right ? x - right : 0;
		int32_t distanceZ = z < top ? top - z : z > bottom ? z - bottom : 0;
		return distanceZ + distanceX;
	}

	int32_t left, top, right, bottom;
};

struct cCell_006D7E50
{
	cCell_006D7E50(int16_t cellX, int16_t cellZ) : x(cellX), z(cellZ) {}
	cCell_006D7E50(const cCell_006D7E50 &other) : x(other.x), z(other.z) {}
	int16_t x, z;
};

extern cISC4LotManager *gLotManager_006D7E50;   // 0x00B43D08

class cPathNodeMap_006D7E50
{
public:
	uint8_t pad_0x0[0x4c];
	std::vector<std::vector<uint8_t> > modes;   // +0x4C, travel modes per cell, with a border of one cell
	uint8_t pad_0x58[0x1b0 - 0x58];
	uint32_t nodeCounts[4];                     // +0x1B0, per travel mode
};

class cSC4PathFinder_006D7E50
{
public:
	bool RecalculateNodeScores();
private:
	bool IsUsable_006D7E50(int32_t x, int32_t z) const
	{
		return (mTravelModes & mNodeMap->modes[x + 1][z + 1]) != 0;
	}

	// same method as in 0x006D7070
	bool IsInCity_006D7E50(int32_t x, int32_t z) const { return (uint32_t)x < mCityWidth && (uint32_t)z < mCityHeight; }

	uint8_t pad_0x0[0x0c];
	cPathNodeMap_006D7E50 *mNodeMap;       // +0x0C
	uint8_t pad_0x10[0x18 - 0x10];
	cRect_006D7E50 mSource;                // +0x18
	cRect_006D7E50 mTarget;                // +0x28
	uint8_t pad_0x38[0x48 - 0x38];
	cRect_006D7E50 mExcluded;              // +0x48
	uint8_t pad_0x58[0x84 - 0x58];
	uint8_t mTravelModes;         // +0x84
	uint8_t pad_0x85[0xb8 - 0x85];
	uint32_t mCityWidth;          // +0xB8
	uint32_t mCityHeight;         // +0xBC
};

#pragma code_seg(".text$006D7E50")
bool cSC4PathFinder_006D7E50::RecalculateNodeScores()
{
	bool hasNodes = false;
	for (int32_t mode = 0; mode < 4; mode++)
	{
		if ((mTravelModes & (1 << mode)) && mNodeMap->nodeCounts[mode] > 0)
		{
			hasNodes = true;
			break;
		}
	}
	if (!hasNodes)
		return false;

	// A source that lies outside the city on one side may only be left through that side.
	cRect_006D7E50 limit(-1, -1, mCityWidth, mCityHeight);
	if (mSource.left < 0)
	{
		limit.left = 0;
		mExcluded.Set(-1, -1, -1, mCityHeight);
	}
	else if (mSource.right == mCityWidth)
	{
		limit.right = mCityWidth - 1;
		mExcluded.Set(mCityWidth, -1, mCityWidth, mCityHeight);
	}
	else if (mSource.top < 0)
	{
		limit.top = 0;
		mExcluded.Set(-1, -1, mCityWidth, -1);
	}
	else if (mSource.bottom == mCityHeight)
	{
		limit.bottom = mCityHeight - 1;
		mExcluded.Set(-1, mCityHeight, mCityWidth, mCityHeight);
	}

	// Grow the source one ring at a time until a ring has usable cells.
	std::vector<cCell_006D7E50> cells;
	cRect_006D7E50 ring = mSource;
	int32_t x, z;
	bool growing[4] = { true, true, true, true };   // left, top, right, bottom
	while (cells.empty())
	{
		if (ring.left > limit.left)
			ring.left--;
		else
			growing[0] = false;
		if (ring.right < limit.right)
			ring.right++;
		else
			growing[2] = false;
		if (ring.top > limit.top)
			ring.top--;
		else
			growing[1] = false;
		if (ring.bottom < limit.bottom)
			ring.bottom++;
		else
			growing[3] = false;
		if (!growing[0] && !growing[1] && !growing[2] && !growing[3])
			return false;

		if (growing[0])
		{
			for (z = ring.top; z <= ring.bottom; z++)
				if (IsUsable_006D7E50(ring.left, z) && !mExcluded.Contains(ring.left, z))
					cells.push_back(cCell_006D7E50(ring.left, z));
		}
		if (growing[2])
		{
			for (z = ring.top; z <= ring.bottom; z++)
				if (IsUsable_006D7E50(ring.right, z) && !mExcluded.Contains(ring.right, z))
					cells.push_back(cCell_006D7E50(ring.right, z));
		}
		if (growing[1])
		{
			for (x = ring.left; x <= ring.right; x++)
				if (IsUsable_006D7E50(x, ring.top) && !mExcluded.Contains(x, ring.top))
					cells.push_back(cCell_006D7E50(x, ring.top));
		}
		if (growing[3])
		{
			for (x = ring.left; x <= ring.right; x++)
				if (IsUsable_006D7E50(x, ring.bottom) && !mExcluded.Contains(x, ring.bottom))
					cells.push_back(cCell_006D7E50(x, ring.bottom));
		}
	}

	// Prefer cells inside the city.
	// begin() is read before candidates is set up: 0x006D8464 stores it ahead of the first zero pointer
	std::vector<cCell_006D7E50>::iterator it = cells.begin();
	std::vector<cCell_006D7E50> candidates;
	for (; it != cells.end(); ++it)
	{
		cCell_006D7E50 cell = *it;
		if (IsInCity_006D7E50(cell.x, cell.z))
			candidates.push_back(cell);
	}
	if (candidates.empty())
		candidates.swap(cells);

	cCell_006D7E50 best = candidates.front();
	int32_t bestDistance = mSource.DistanceTo(best.x, best.z);
	for (it = candidates.begin() + 1; it != candidates.end(); ++it)
	{
		cCell_006D7E50 cell = *it;
		int32_t distance = mSource.DistanceTo(cell.x, cell.z);
		if (distance < bestDistance)
		{
			best = cell;
			bestDistance = distance;
		}
	}

	if (IsInCity_006D7E50(best.x, best.z))
	{
		cISC4Lot *lot = gLotManager_006D7E50->GetLot(best.x, best.z, 0);
		if (lot)
			lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(mTarget));
		else
			return false;
	}
	else
		mTarget.Set(best.x, best.z, best.x, best.z);
	return true;
}
#pragma code_seg()


// submitted: noratheexplora; model Claude Opus 5.6
