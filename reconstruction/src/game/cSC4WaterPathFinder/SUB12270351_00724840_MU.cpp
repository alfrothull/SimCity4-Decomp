#include <vector>
#include <algorithm>
#include "cISC4City.h"
struct tCellRect_00724840
{
	int left, top, right, bottom;
	tCellRect_00724840() {}
	tCellRect_00724840(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
	bool Contains(int x, int z) const { return x >= left && z >= top && x <= right && z <= bottom; }
};
// walks the cells of a rectangle, as in 0x72E520
struct cCellIterator_00724840
{
	char state; // 0 before the first cell, 1 running, 2 finished
	int x, z;
	int step;
	tCellRect_00724840 bounds;
	cCellIterator_00724840() : step(1) {}
	void SetBounds(int left, int top, int right, int bottom)
	{
		bounds = tCellRect_00724840(left, top, right, bottom);
		if (bounds.right < bounds.left)
			bounds.right = bounds.left;
		if (bounds.bottom < bounds.top)
			bounds.bottom = bounds.top;
	}
	void SetPosition(int newX, int newZ)
	{
		x = newX;
		z = newZ;
		state = 0;
		if (!bounds.Contains(x, z))
			state = 2;
	}
	bool GetNext()
	{
		if (state == 2)
			return false;
		if (state == 0)
		{
			state = 1;
			return true;
		}
		if (++x > bounds.right)
		{
			x = bounds.left;
			if (++z > bounds.bottom)
			{
				state = 2;
				return false;
			}
		}
		return true;
	}
};
typedef std::vector<std::vector<unsigned char> > tDepthMap_00724840;
class cIWaterMeshOwner_00724840   // the class names of these three interfaces are not known
{
public:
	virtual void vfn_0x00_00724840();
	virtual void vfn_0x04_00724840();
	virtual void vfn_0x08_00724840();
	virtual void vfn_0x0c_00724840();
	virtual void vfn_0x10_00724840();
	virtual void vfn_0x14_00724840();
	virtual void vfn_0x18_00724840();
	virtual void vfn_0x1c_00724840();
	virtual void vfn_0x20_00724840();
	virtual void vfn_0x24_00724840();
	virtual void vfn_0x28_00724840();
	virtual void vfn_0x2c_00724840();
	virtual void vfn_0x30_00724840();
	virtual void vfn_0x34_00724840();
	virtual void vfn_0x38_00724840();
	virtual void vfn_0x3c_00724840();
	virtual void vfn_0x40_00724840();
	virtual void vfn_0x44_00724840();
	virtual void vfn_0x48_00724840();
	virtual void vfn_0x4c_00724840();
	virtual void vfn_0x50_00724840();
	virtual void vfn_0x54_00724840();
	virtual void vfn_0x58_00724840();
	virtual void vfn_0x5c_00724840();
	virtual tDepthMap_00724840 *GetDepthMap();   // +0x60
};
class cIWaterDepth_00724840
{
public:
	virtual void vfn_0x00_00724840();
	virtual void vfn_0x04_00724840();
	virtual void vfn_0x08_00724840();
	virtual void vfn_0x0c_00724840();
	virtual void vfn_0x10_00724840();
	virtual void vfn_0x14_00724840();
	virtual float GetDepth(int x, int z);   // +0x18
	virtual void vfn_0x1c_00724840();
	virtual bool IsWater(int x, int z, int, int);   // +0x20
};
extern cISC4City *DAT_00b43cec_00724840;
extern cIWaterDepth_00724840 *DAT_00b43cf0_00724840;
extern const float DAT_00ab34f0_00724840;
inline int RoundUp_00724840(float value)
{
	float shifted = (0.5f + value) + 12582912.0f;
	int rounded = reinterpret_cast<int &>(shifted) - 0x4b400000;
	if (value == static_cast<float>(rounded - 1))
		rounded--;
	return rounded;
}
// codegen-only: __forceinline, plain inline stays a call
__forceinline int DepthToByte_00724840(float depth)
{
	if (depth > 0.0f)
		return static_cast<unsigned char>(RoundUp_00724840(std::min(depth, DAT_00ab34f0_00724840) * 5.0f));
	return 0;
}
class cSC4WaterPathFinder_00724840   // as in the integrated 0x007249D0
{
public:
	void RebuildDirtyCells();

	char pad_0x0000[0x3044];
	cIWaterMeshOwner_00724840 *field_0x3044;
	tCellRect_00724840 dirtyCells;   // +0x3048
	bool dirty;
};
#pragma code_seg(".text$00724840")
// Stores the water depth of every cell in the dirty area as a byte.
void cSC4WaterPathFinder_00724840::RebuildDirtyCells()
{
	cIWaterDepth_00724840 *water = DAT_00b43cf0_00724840;
	tDepthMap_00724840 *depthMap = field_0x3044->GetDepthMap();
	DAT_00b43cec_00724840->CellCountX();
	cCellIterator_00724840 cell;
	cell.SetBounds(dirtyCells.left, dirtyCells.top, dirtyCells.right, dirtyCells.bottom);
	cell.SetPosition(dirtyCells.left, dirtyCells.top);
	while (cell.GetNext())
	{
		if (water->IsWater(cell.x, cell.z, 0, 0))
			(*depthMap)[cell.x][cell.z] = DepthToByte_00724840(water->GetDepth(cell.x, cell.z));
		else
			(*depthMap)[cell.x][cell.z] = 0;
	}
	dirty = false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
