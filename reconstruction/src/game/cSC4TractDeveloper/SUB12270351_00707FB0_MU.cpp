// flags: game
#include <vector>
#include <set>
#include <new>
#include <stdlib.h>
#include "cISC4LotManager.h"

struct cCellRect_00707FB0
{
	cCellRect_00707FB0() : left(0), top(0), right(0), bottom(0) {}
	cCellRect_00707FB0(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
	int left, top, right, bottom;
};

// Visits the cells of a rectangle in random order (as in 0x0075E820 and 0x00729900).
class cRandomCellIterator_00707FB0
{
public:
	cRandomCellIterator_00707FB0()
		: state(1), useStep_00707FB0(true), isRectChanged_00707FB0(true), cellCount_00707FB0(0), index(0), current(0), step(1)
	{
	}
	void SetArea(const cCellRect_00707FB0 &area)   // the body of 0x0049C820
	{
		rect = area;
		if (rect.right < rect.left)
			rect.right = rect.left;
		if (rect.bottom < rect.top)
			rect.bottom = rect.top;
		isRectChanged_00707FB0 = true;
	}
	void Reset(bool restart);         // 0x0049D1C0
	bool GetNextCell(int &x, int &z);   // 0x0049CB10

private:
	uint8_t state;                 // 2 = finished
	bool useStep_00707FB0;
	bool isRectChanged_00707FB0;
	cCellRect_00707FB0 rect;                // +0x04
	int cellCount_00707FB0;                 // +0x14
	std::vector<uint16_t> cells;   // +0x18
	int index;                     // +0x24
	int current;                   // +0x28
	int step;                      // +0x2C
};

class cSimGrid_00707FB0
{
public:
	virtual void vfn_0x0_00707FB0(); virtual void vfn_0x4_00707FB0(); virtual void vfn_0x8_00707FB0(); virtual void vfn_0xc_00707FB0(); virtual void vfn_0x10_00707FB0(); virtual void vfn_0x14_00707FB0(); virtual void vfn_0x18_00707FB0(); virtual void vfn_0x1c_00707FB0(); virtual void vfn_0x20_00707FB0(); virtual void vfn_0x24_00707FB0(); virtual void vfn_0x28_00707FB0();
	virtual int GetCellShift();   // +0x2c
};
class cGridOwner_00707FB0
{
public:
	virtual void vfn_0x0_00707FB0(); virtual void vfn_0x4_00707FB0(); virtual void vfn_0x8_00707FB0(); virtual void vfn_0xc_00707FB0(); virtual void vfn_0x10_00707FB0(); virtual void vfn_0x14_00707FB0(); virtual void vfn_0x18_00707FB0(); virtual void vfn_0x1c_00707FB0(); virtual void vfn_0x20_00707FB0(); virtual void vfn_0x24_00707FB0(); virtual void vfn_0x28_00707FB0(); virtual void vfn_0x2c_00707FB0(); virtual void vfn_0x30_00707FB0();
	virtual cSimGrid_00707FB0 *GetGrid();   // +0x34
};
class cISC4Lot;

class cLotCollector_00707FB0
{
public:
	void CollectLots();

private:
	char pad_0x00[0x2c];
	cISC4LotManager *lotManager;    // +0x2c
	char pad_0x30[0x80 - 0x30];
	cGridOwner_00707FB0 *gridOwner;          // +0x80
	int cellX, cellZ;               // +0x84
	char pad_0x8c[0xcc - 0x8c];
	std::set<cISC4Lot *> lots;      // +0xcc
};

// The original has a function-local `static cRandomCellIterator_00707FB0 iterator;`. It is spelled out here (guard,
// constructor, atexit) because the build binds the compiler's name _$E2 for the exit function elsewhere.
extern unsigned int DAT_00b4b0c8_00707FB0;             // guard, bit 0
extern cRandomCellIterator_00707FB0 DAT_00b4b098_00707FB0;
void __cdecl Dtor_00A7D290_00707FB0();                 // frees the cell list

// Collects the lots on the tiles of one simulation grid cell.
#pragma code_seg(".text$00707FB0")
void cLotCollector_00707FB0::CollectLots()
{
	if (!(DAT_00b4b0c8_00707FB0 & 1))
	{
		DAT_00b4b0c8_00707FB0 |= 1;
		new (&DAT_00b4b098_00707FB0) cRandomCellIterator_00707FB0;
		atexit(Dtor_00A7D290_00707FB0);
	}
	cRandomCellIterator_00707FB0 &iterator = DAT_00b4b098_00707FB0;
	int shift = gridOwner->GetGrid()->GetCellShift();
	iterator.SetArea(cCellRect_00707FB0(cellX << shift, cellZ << shift, ((cellX + 1) << shift) - 1, ((cellZ + 1) << shift) - 1));
	iterator.Reset(true);
	int x, z;
	while (iterator.GetNextCell(x, z))
	{
		cISC4Lot *lot = lotManager->GetLot(x, z, false);
		if (lot)
			lots.insert(lot);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
