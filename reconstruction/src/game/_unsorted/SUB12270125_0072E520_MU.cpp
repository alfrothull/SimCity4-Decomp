#include <list>
#include <vector>
typedef unsigned int uint32_t;
void *AllocateObject_0072E520(uint32_t size); // 0x6BF430

class cISC4Lot_0072E520
{
public:
	virtual void vfn_0x00_0072E520();
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_0072E520();
	virtual void vfn_0x10_0072E520();
	virtual bool Init();
	virtual void vfn_0x18_0072E520();
	virtual void vfn_0x1c_0072E520();
	virtual void vfn_0x20_0072E520();
	virtual void vfn_0x24_0072E520();
	virtual void vfn_0x28_0072E520();
	virtual void vfn_0x2c_0072E520();
	virtual void vfn_0x30_0072E520();
	virtual void vfn_0x34_0072E520();
	virtual void vfn_0x38_0072E520();
	virtual void vfn_0x3c_0072E520();
	virtual void vfn_0x40_0072E520();
	virtual void vfn_0x44_0072E520();
	virtual void vfn_0x48_0072E520();
	virtual void vfn_0x4c_0072E520();
	virtual void vfn_0x50_0072E520();
	virtual void vfn_0x54_0072E520();
	virtual void vfn_0x58_0072E520();
	virtual void vfn_0x5c_0072E520();
	virtual void vfn_0x60_0072E520();
	virtual void vfn_0x64_0072E520();
	virtual void vfn_0x68_0072E520();
	virtual void vfn_0x6c_0072E520();
	virtual void vfn_0x70_0072E520();
	virtual void vfn_0x74_0072E520();
	virtual void vfn_0x78_0072E520();
	virtual void vfn_0x7c_0072E520();
	virtual void vfn_0x80_0072E520();
	virtual void vfn_0x84_0072E520();
	virtual void vfn_0x88(int, int, int);
};
class cSC4Lot_0072E520 : public cISC4Lot_0072E520
{
public:
	cSC4Lot_0072E520(int cellX, int cellZ, int width, int depth, uint32_t zoneType); // 0x6C1E50
	void *operator new(uint32_t size) { return AllocateObject_0072E520(size); }
	char pad_0x04[0x88];
};
class cLotIterator_0072E520 { public: void InsertLot(cISC4Lot_0072E520 *const *lot); }; // 0x72C810
class cISC4TrafficSimulator_0072E520
{
public:
	virtual void vfn_0x00_0072E520();
	virtual void vfn_0x04_0072E520();
	virtual void vfn_0x08_0072E520();
	virtual void vfn_0x0c_0072E520();
	virtual void vfn_0x10_0072E520();
	virtual void vfn_0x14_0072E520();
	virtual void vfn_0x18_0072E520();
	virtual void vfn_0x1c_0072E520();
	virtual void vfn_0x20_0072E520();
	virtual void vfn_0x24_0072E520();
	virtual void vfn_0x28_0072E520();
	virtual void vfn_0x2c_0072E520();
	virtual void vfn_0x30_0072E520();
	virtual void vfn_0x34_0072E520();
	virtual void vfn_0x38_0072E520();
	virtual void vfn_0x3c_0072E520();
	virtual void vfn_0x40_0072E520();
	virtual void vfn_0x44_0072E520();
	virtual void vfn_0x48_0072E520();
	virtual void vfn_0x4c_0072E520();
	virtual void vfn_0x50_0072E520();
	virtual void vfn_0x54_0072E520();
	virtual cLotIterator_0072E520 *GetDesiredLotInsertionPoint();
};
class cISC4LotDeveloper_0072E520
{
public:
	virtual void vfn_0x00_0072E520();
	virtual void vfn_0x04_0072E520();
	virtual void vfn_0x08_0072E520();
	virtual void vfn_0x0c_0072E520();
	virtual void vfn_0x10_0072E520();
	virtual void vfn_0x14_0072E520();
	virtual void vfn_0x18_0072E520();
	virtual void vfn_0x1c_0072E520();
	virtual void vfn_0x20_0072E520();
	virtual void vfn_0x24_0072E520();
	virtual void vfn_0x28_0072E520();
	virtual void vfn_0x2c_0072E520();
	virtual void vfn_0x30_0072E520();
	virtual void vfn_0x34_0072E520();
	virtual void vfn_0x38_0072E520();
	virtual void vfn_0x3c_0072E520();
	virtual void vfn_0x40_0072E520();
	virtual void vfn_0x44_0072E520();
	virtual void vfn_0x48_0072E520();
	virtual void vfn_0x4c_0072E520();
	virtual void vfn_0x50_0072E520();
	virtual void vfn_0x54_0072E520();
	virtual void vfn_0x58_0072E520();
	virtual void vfn_0x5c_0072E520();
	virtual void vfn_0x60_0072E520();
	virtual void vfn_0x64_0072E520();
	virtual void vfn_0x68_0072E520();
	virtual void vfn_0x6c_0072E520();
	virtual void vfn_0x70_0072E520();
	virtual void vfn_0x74_0072E520();
	virtual void vfn_0x78_0072E520();
	virtual void vfn_0x7c_0072E520();
	virtual void vfn_0x80_0072E520();
	virtual void vfn_0x84_0072E520();
	virtual void vfn_0x88();
	virtual void vfn_0x8c_0072E520();
	virtual void vfn_0x90_0072E520();
	virtual void vfn_0x94_0072E520();
	virtual void vfn_0x98_0072E520();
	virtual void vfn_0x9c_0072E520();
	virtual void vfn_0xa0_0072E520();
	virtual void vfn_0xa4_0072E520();
	virtual void vfn_0xa8_0072E520();
	virtual void SetEmptyLotBaseTexture(cISC4Lot_0072E520 *lot);
};
class cISC4BuildingDevelopmentSimulator_0072E520
{
public:
	virtual void vfn_0x00_0072E520();
	virtual void vfn_0x04_0072E520();
	virtual void vfn_0x08_0072E520();
	virtual void vfn_0x0c_0072E520();
	virtual void vfn_0x10_0072E520();
	virtual void vfn_0x14_0072E520();
	virtual void vfn_0x18_0072E520();
	virtual void vfn_0x1c_0072E520();
	virtual void vfn_0x20_0072E520();
	virtual void vfn_0x24_0072E520();
	virtual void vfn_0x28_0072E520();
	virtual void vfn_0x2c_0072E520();
	virtual void vfn_0x30_0072E520();
	virtual void vfn_0x34_0072E520();
	virtual void vfn_0x38_0072E520();
	virtual void vfn_0x3c_0072E520();
	virtual void vfn_0x40_0072E520();
	virtual void vfn_0x44_0072E520();
	virtual void vfn_0x48_0072E520();
	virtual void vfn_0x4c_0072E520();
	virtual void vfn_0x50_0072E520();
	virtual void vfn_0x54_0072E520();
	virtual void vfn_0x58_0072E520();
	virtual void vfn_0x5c_0072E520();
	virtual void vfn_0x60_0072E520();
	virtual void vfn_0x64_0072E520();
	virtual void vfn_0x68_0072E520();
	virtual void vfn_0x6c_0072E520();
	virtual void vfn_0x70_0072E520();
	virtual void vfn_0x74_0072E520();
	virtual void vfn_0x78_0072E520();
	virtual void vfn_0x7c_0072E520();
	virtual void vfn_0x80_0072E520();
	virtual void vfn_0x84_0072E520();
	virtual void vfn_0x88();
	virtual void vfn_0x8c_0072E520();
	virtual cISC4LotDeveloper_0072E520 *GetLotDeveloper();
};
extern cISC4TrafficSimulator_0072E520 *DAT_00b43da8_0072E520;
extern cISC4BuildingDevelopmentSimulator_0072E520 *DAT_00b43d68_0072E520;

struct cRZRect
{
	int left, top, right, bottom;
	cRZRect(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
	bool Contains(int x, int z) const { return x >= left && z >= top && x <= right && z <= bottom; }
};
// walks the cells of a rectangle; same layout as the iterators of the integrated 0x700510 and 0x72E2B0
struct cCellIterator_0072E520
{
	char state; // 0 before the first cell, 1 running, 2 finished
	int x, z;
	int step;
	cRZRect bounds;
	// codegen-only: __forceinline because the plain constructor stays a call (0.537), the original expands it here
	__forceinline cCellIterator_0072E520(const cRZRect &area, int startX, int startZ) : step(1), bounds(area)
	{
		if (bounds.right < bounds.left)
			bounds.right = bounds.left;
		if (bounds.bottom < bounds.top)
			bounds.bottom = bounds.top;
		x = startX;
		z = startZ;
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
// list of lots with its own element count
struct cLotList_0072E520
{
	std::list<cISC4Lot_0072E520 *> lots;
	int field_0x04;
	int count;
	void push_back(cISC4Lot_0072E520 *const &lot) { lots.push_back(lot); ++count; }
};
class cSC4LotManager_0072E520
{
public:
	bool CreateLot(int cellX, int cellZ, int width, int depth, uint32_t zoneType, cISC4Lot_0072E520 **lot);

	char pad_0x00[0x50];
	std::vector<std::vector<cISC4Lot_0072E520 *> > lotGrid; // +0x50
	cLotList_0072E520 lotList;                              // +0x5c
};

#pragma code_seg(".text$0072E520")
bool cSC4LotManager_0072E520::CreateLot(int cellX, int cellZ, int width, int depth, uint32_t zoneType, cISC4Lot_0072E520 **lot)
{
	*lot = new cSC4Lot_0072E520(cellX, cellZ, width, depth, zoneType);
	(*lot)->AddRef();
	(*lot)->Init();
	(*lot)->vfn_0x88(1, 0, 0);
	cCellIterator_0072E520 cell(cRZRect(cellX, cellZ, cellX + width - 1, cellZ + depth - 1), cellX, cellZ);
	(*lot)->AddRef();
	while (cell.GetNext())
		lotGrid[cell.x][cell.z] = *lot;
	cLotIterator_0072E520 *iterator = DAT_00b43da8_0072E520->GetDesiredLotInsertionPoint();
	if (iterator)
		iterator->InsertLot(lot);
	else
		lotList.push_back(*lot);
	DAT_00b43d68_0072E520->GetLotDeveloper()->SetEmptyLotBaseTexture(*lot);
	return *lot != 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
