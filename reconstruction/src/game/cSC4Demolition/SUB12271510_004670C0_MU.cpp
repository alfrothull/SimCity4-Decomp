// Cell region and cell map types as in 0x0072E6A0; other names inferred from use.
#include <list>
#include "cRZRect.h"
#include "cISC4Lot.h"
class cRZCellMapBool_004670C0
{
public:
	cRZCellMapBool_004670C0(uint32_t width, uint32_t height, const bool &fill);   // 0x004422A0
	virtual ~cRZCellMapBool_004670C0() { DestroyData_004670C0(); }
	void DestroyData_004670C0()                                                   // 0x00441A60
	{
		if (mColumns)
		{
			for (uint32_t i = 0; i < mWidth; i++)
				delete[] mColumns[i];
			delete[] mColumns;
		}
	}
	void SetValue(uint32_t x, uint32_t z, bool value)
	{
		uint32_t index = z >> 5;
		if (value)
			mColumns[x][index] |= 1 << (z & 31);
		else
			mColumns[x][index] &= ~(1 << (z & 31));
	}

	uint32_t mWidth, mHeight, mWordsPerColumn;
	uint32_t **mColumns;
};
class cSC4CellRegion_004670C0
{
public:
	// (right and bottom belong to the rectangle here, hence + 1)
	cSC4CellRegion_004670C0(const cRZRect &bounds, bool fill) : mBounds_004670C0(bounds), mCells_004670C0(bounds.Width() + 1, bounds.Height() + 1, fill) {}
	void SetCell(int x, int z, bool value)
	{
		uint32_t column = x - mBounds_004670C0.left, row = z - mBounds_004670C0.top;
		mCells_004670C0.SetValue(column, row, value);
	}

	cRZRect mBounds_004670C0;
	cRZCellMapBool_004670C0 mCells_004670C0;                                // +0x10
};
typedef std::list<cISC4Lot *> cLotList_004670C0;
class cISC4OccupantFilter_004670C0;
class cOccupantSet_004670C0;
class cSC4Demolition_004670C0
{
public:
	virtual void vfn_0x00_004670C0(); virtual void vfn_0x04_004670C0(); virtual void vfn_0x08_004670C0(); virtual void vfn_0x0c_004670C0();
	virtual void vfn_0x10_004670C0(); virtual void vfn_0x14_004670C0();
	virtual bool DemolishRegion_004670C0(bool apply, cSC4CellRegion_004670C0 *region, int mode, uint32_t flags, bool forceCells,
		cISC4OccupantFilter_004670C0 *extraFilter, __int64 *cost, cOccupantSet_004670C0 *occupants, cISC4Lot *focus, int, int);
	virtual bool DemolishLots(bool apply, cLotList_004670C0 *lots, int mode, uint32_t flags, bool forceCells,
		cISC4OccupantFilter_004670C0 *extraFilter, __int64 *cost, cOccupantSet_004670C0 *occupants);
};
#pragma code_seg(".text$004670C0")
bool cSC4Demolition_004670C0::DemolishLots(bool apply, cLotList_004670C0 *lots, int mode, uint32_t flags, bool forceCells,
	cISC4OccupantFilter_004670C0 *extraFilter, __int64 *cost, cOccupantSet_004670C0 *occupants)
{
	cLotList_004670C0::iterator it = lots->begin();
	if (it == lots->end())
		return true;
	cRZRect bounds;
	flags |= 0x2000;
	(*it)->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(bounds));
	for (it = lots->begin(); it != lots->end(); ++it)
	{
		cRZRect rect;
		(*it)->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(rect));
		if (bounds.left >= rect.left) bounds.left = rect.left;
		if (bounds.top >= rect.top) bounds.top = rect.top;
		if (bounds.right <= rect.right) bounds.right = rect.right;
		if (bounds.bottom <= rect.bottom) bounds.bottom = rect.bottom;
	}
	cSC4CellRegion_004670C0 region(bounds, false);
	for (it = lots->begin(); it != lots->end(); ++it)
	{
		cISC4Lot *lot = *it;
		if (lot->IsInDemolishableState())
		{
			cRZRect rect;
			lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(rect));
			for (int x = rect.left; x <= rect.right; ++x)
				for (int z = rect.top; z <= rect.bottom; ++z)
					region.SetCell(x, z, true);
		}
	}
	return DemolishRegion_004670C0(apply, &region, mode, flags, forceCells, extraFilter, cost, occupants, 0, 0, 0);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
