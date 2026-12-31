#include "cISC4BuildingOccupant.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
// returns the building of the first lot found on a spiral from the centre of an area (class and method names inferred from the use)
#include "cRZRect.h"

class SpiralIterator_00440920
{
public:
	SpiralIterator_00440920() : range(0x80000000, 0x80000000, 0x7fffffff, 0x7fffffff), clockwise_00440920(true), steps(0)
	{
		Reset(0, 0);
	}
	void SetBounds(int left, int top, int right, int bottom)
	{
		range = cRZRect(left, top, right, bottom);
		if (range.right < range.left)
			range.right = range.left;
		if (range.bottom < range.top)
			range.bottom = range.top;
	}
	void Reset(int x, int z);              // 0x0043FE10
	bool GetNext(int &cellX, int &cellZ);  // 0x00440850
private:
	int x, z;
	int ringX, ringZ;
	cRZRect range;                  // +0x10
	bool clockwise_00440920;                 // +0x20
	bool boundsChanged;             // +0x21
	int direction;                  // +0x24
	char state, alongX, finished;   // +0x28
	int steps;                      // +0x2c
};
extern cISC4LotManager *gLotManager_00440920;   // 0x00B43D08
class cFinder_00440920
{
public:
	int FindNearestBuilding(const cRZRect &area);
};
#pragma code_seg(".text$00440920")
int cFinder_00440920::FindNearestBuilding(const cRZRect &area)
{
	int left = area.left, top = area.top;
	int right = area.right, bottom = area.bottom;
	SpiralIterator_00440920 spiral;
	spiral.SetBounds(left, top, right, bottom);
	spiral.Reset((right + left) / 2, (bottom + top) / 2);
	int cellX, cellZ;
	while (spiral.GetNext(cellX, cellZ))
	{
		cISC4Lot *lot = gLotManager_00440920->GetLot(cellX, cellZ, 0);
		if (lot)
		{
			lot->AddRef();
			int building = reinterpret_cast<int>(lot->GetBuilding());
			lot->Release();
			if (building)
				return building;
		}
	}
	return 0;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
