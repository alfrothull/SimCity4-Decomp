#include <set>
#include "cRZAutoRefCount.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4Lot.h"
#include "cISC4Occupant.h"

extern char PTR_FUN_00a86364_004DAD40;
void G84L_DelArr_005E5620_004DAD40(void *block);

// A width x height grid of bits: one heap block per column.
struct cCellBitmap_004DAD40
{
	void *vtable;
	unsigned int width, height, wordsPerColumn;
	unsigned int **columns;
	cCellBitmap_004DAD40(unsigned int width, unsigned int height, const bool &fill);   // 0x4422A0
	~cCellBitmap_004DAD40()
	{
		vtable = &PTR_FUN_00a86364_004DAD40;
		if (columns)
		{
			for (unsigned int i = 0; i < width; ++i)
				G84L_DelArr_005E5620_004DAD40(columns[i]);
			G84L_DelArr_005E5620_004DAD40(columns);
		}
	}
};
struct tCell_004DAD40
{
	int x, z;
	tCell_004DAD40(int cellX, int cellZ) : x(cellX), z(cellZ) {}
};
struct tCellRect_004DAD40
{
	int left, top, right, bottom;
	tCellRect_004DAD40(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
};
struct cCellRegion_004DAD40
{
	tCellRect_004DAD40 bounds;
	cCellBitmap_004DAD40 cells_004DAD40;
	cCellRegion_004DAD40(const tCellRect_004DAD40 &rect, bool fill) : bounds(rect), cells_004DAD40(1, 1, fill) {}
};
class cISC43DRender
{
public:
	virtual void vfn_0x00_004DAD40(); virtual void vfn_0x04_004DAD40(); virtual void vfn_0x08_004DAD40(); virtual void vfn_0x0c_004DAD40(); virtual void vfn_0x10_004DAD40();
	virtual void SetHighlightedCells(const cCellRegion_004DAD40 &region, unsigned int highlightId, int a, int b);
};
extern cISC43DRender *DAT_00b43db0_004DAD40;

class cSC4ViewInputControlZone_004DAD40
{
public:
	char pad_0x00[0x3c];               // TODO(layout): base class
	unsigned int mHighlightId;         // +0x3c
	char pad_0x40[0x44];               // TODO(layout): not used here
	std::set<cRZAutoRefCount<cISC4Lot> > mHighlightedLots;   // +0x84
	void ClearHighlights();
};
#pragma code_seg(".text$004DAD40")
void cSC4ViewInputControlZone_004DAD40::ClearHighlights()
{
	for (std::set<cRZAutoRefCount<cISC4Lot> >::iterator it = mHighlightedLots.begin(); it != mHighlightedLots.end(); ++it)
	{
		cISC4BuildingOccupant *occupant = it->p->GetBuilding();
		if (occupant)
			occupant->AsOccupant()->SetHighlight(0, 0);
	}
	mHighlightedLots.clear();
	cCellRegion_004DAD40 region(tCellRect_004DAD40(0, 0, 0, 0), false);
	DAT_00b43db0_004DAD40->SetHighlightedCells(region, mHighlightId, 0, 0);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
