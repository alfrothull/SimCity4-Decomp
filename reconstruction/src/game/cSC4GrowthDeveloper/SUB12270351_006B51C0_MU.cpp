#include <vector>
#include "cISC4Lot.h"
#include "cISC4LotConfiguration.h"

// Class and member names are inferred; offsets, slots and types are from the binary.
template <class T> struct SC4Rect_006B51C0 { T left, top, right, bottom; };

struct cRZRect
{
	int left, top, right, bottom;
	cRZRect(const SC4Rect_006B51C0<long> &rect) : left(rect.left), top(rect.top), right(rect.right), bottom(rect.bottom) {}
	bool Contains(int x, int z) const { return x >= left && z >= top && x <= right && z <= bottom; }
};

// walks the cells of a rectangle; same layout as the iterators of the integrated 0x700510 and 0x72E2B0
struct cCellIterator_006B51C0
{
	char state; // 0 before the first cell, 1 running, 2 finished
	int x, z;
	int step;
	cRZRect bounds;
	// codegen-only: __forceinline because the plain constructor stays a call (rel 0.416), the original expands it here
	__forceinline cCellIterator_006B51C0(const cRZRect &area) : step(1), bounds(area)
	{
		if (bounds.right < bounds.left)
			bounds.right = bounds.left;
		if (bounds.bottom < bounds.top)
			bounds.bottom = bounds.top;
		MoveTo(area.left, area.top);
	}
	void MoveTo(int newX, int newZ) // out of line copy at 0x60C860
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

typedef std::vector<std::vector<uint16_t> > tCellMap_006B51C0;
class cSC4DemandMap_006B51C0
{
public:
	virtual void vfn_0x00_006B51C0();
	virtual void vfn_0x04_006B51C0();
	virtual void vfn_0x08_006B51C0();
	virtual void vfn_0x0c();
	virtual void vfn_0x10_006B51C0();
	virtual void vfn_0x14_006B51C0();
	virtual void vfn_0x18_006B51C0();
	virtual void vfn_0x1c_006B51C0();
	virtual void vfn_0x20_006B51C0();
	virtual void vfn_0x24_006B51C0();
	virtual void vfn_0x28_006B51C0();
	virtual int GetCellShift();
	virtual void vfn_0x30_006B51C0();
	virtual void vfn_0x34_006B51C0();
	virtual void vfn_0x38_006B51C0();
	virtual void vfn_0x3c_006B51C0();
	virtual void vfn_0x40_006B51C0();
	virtual void vfn_0x44_006B51C0();
	virtual void vfn_0x48_006B51C0();
	virtual void vfn_0x4c_006B51C0();
	virtual void vfn_0x50_006B51C0();
	virtual void vfn_0x54_006B51C0();
	virtual void vfn_0x58_006B51C0();
	virtual void vfn_0x5c_006B51C0();
	virtual tCellMap_006B51C0 &GetCells();
};

class cISC4BuildingDevelopmentSimulator_006B51C0
{
public:
	virtual void vfn_0x00_006B51C0();
	virtual void vfn_0x04_006B51C0();
	virtual void vfn_0x08_006B51C0();
	virtual void vfn_0x0c();
	virtual void vfn_0x10_006B51C0();
	virtual void vfn_0x14_006B51C0();
	virtual void vfn_0x18_006B51C0();
	virtual void vfn_0x1c_006B51C0();
	virtual void vfn_0x20_006B51C0();
	virtual void vfn_0x24_006B51C0();
	virtual void vfn_0x28_006B51C0();
	virtual void vfn_0x2c_006B51C0();
	virtual void vfn_0x30_006B51C0();
	virtual void vfn_0x34_006B51C0();
	virtual void vfn_0x38_006B51C0();
	virtual void vfn_0x3c_006B51C0();
	virtual void vfn_0x40_006B51C0();
	virtual void vfn_0x44_006B51C0();
	virtual void vfn_0x48_006B51C0();
	virtual void vfn_0x4c_006B51C0();
	virtual void vfn_0x50_006B51C0();
	virtual void vfn_0x54_006B51C0();
	virtual void vfn_0x58_006B51C0();
	virtual void vfn_0x5c_006B51C0();
	virtual void vfn_0x60_006B51C0();
	virtual void vfn_0x64_006B51C0();
	virtual void vfn_0x68_006B51C0();
	virtual void vfn_0x6c_006B51C0();
	virtual void vfn_0x70_006B51C0();
	virtual void vfn_0x74_006B51C0();
	virtual void vfn_0x78_006B51C0();
	virtual void vfn_0x7c_006B51C0();
	virtual void vfn_0x80_006B51C0();
	virtual void vfn_0x84_006B51C0();
	virtual void vfn_0x88_006B51C0();
	virtual void vfn_0x8c_006B51C0();
	virtual void vfn_0x90_006B51C0();
	virtual void vfn_0x94_006B51C0();
	virtual void vfn_0x98_006B51C0();
	virtual int *vfn_0x9c(int kind);
};
extern cISC4BuildingDevelopmentSimulator_006B51C0 *DAT_00b43d68_006B51C0;

class cSC4GrowthDeveloper_006B51C0
{
public:
	void UpdateLotCells(cISC4Lot *lot, int kind, bool add);

	char pad_0x00[0x38];
	int field_0x38;
	char pad_0x3c[0xcc - 0x3c];
	int field_0xcc;
	char pad_0xd0[0x108 - 0xd0];
	int cellTotal; // +0x108
	char pad_0x10c[0x11c - 0x10c];
	cSC4DemandMap_006B51C0 *cellMap; // +0x11c
};

#pragma code_seg(".text$006B51C0")
void cSC4GrowthDeveloper_006B51C0::UpdateLotCells(cISC4Lot *lot, int kind, bool add)
{
	if (field_0x38 != *DAT_00b43d68_006B51C0->vfn_0x9c(kind))
		return;
	int value = lot->GetCapacity(field_0xcc, 1);
	int total = add ? value : -value;
	uint8_t width, depth;
	lot->GetSize(width, depth);
	int area = width * depth;
	int perCell = total / area;
	int remainder = total - perCell * area;
	SC4Rect_006B51C0<long> rect;
	lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(rect));
	cCellIterator_006B51C0 cell(rect);
	tCellMap_006B51C0 &cells = cellMap->GetCells();
	int shift = cellMap->GetCellShift();
	while (cell.GetNext())
	{
		int x = cell.x >> shift;
		int z = cell.z >> shift;
		if (cells[x][z] + perCell >= 0)
			cells[x][z] += perCell;
		else
		{
			cISC4LotConfiguration *building = lot->GetLotConfiguration();
			if (building)
				building->GetID();
			cells[x][z] = 0;
		}
	}
	// what the division leaves over goes to the lot's own location
	int lotX, lotZ;
	lot->GetLocation(lotX, lotZ);
	lotX >>= shift;
	lotZ >>= shift;
	if (cells[lotX][lotZ] + remainder >= 0)
		cells[lotX][lotZ] += remainder;
	else
	{
		cISC4LotConfiguration *building = lot->GetLotConfiguration();
		if (building)
			building->GetID();
		cells[lotX][lotZ] = 0;
	}
	cellTotal += total;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
