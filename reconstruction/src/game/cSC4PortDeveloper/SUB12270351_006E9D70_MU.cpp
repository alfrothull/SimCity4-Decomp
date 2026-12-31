#include <list>
#include "gzcom.h"
#include "cRZRect.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4ZoneManager.h"

class cRZCellMapBool_006E9D70
{
public:
	cRZCellMapBool_006E9D70(int width, int height, const bool &value);  // 0x004422A0
	virtual ~cRZCellMapBool_006E9D70() { DestroyData_006E9D70(); }
	void DestroyData_006E9D70();                                        // 0x00441A60

private:
	int field_0x4[4];
};

// Rectangle of cells_006E9D70 with one bool per cell; same steps as the constructor at 0x00442640.
struct cCellRegion_006E9D70
{
	cCellRegion_006E9D70(const cRZRect &rect, bool value)
		: bounds(rect), cells_006E9D70(rect.right - rect.left + 1, rect.bottom - rect.top + 1, value)
	{
	}

	cRZRect bounds;
	cRZCellMapBool_006E9D70 cells_006E9D70;  // +0x10
};

extern cISC4LotManager *g_b43d08_006E9D70;

class cISC4DemandSimulator_006E9D70
{
public:
	virtual void vfn_0x00_006E9D70();
	virtual void vfn_0x04_006E9D70();
	virtual void vfn_0x08_006E9D70();
	virtual void vfn_0x0C_006E9D70();
	virtual void vfn_0x10_006E9D70();
	virtual void vfn_0x14_006E9D70();
	virtual void vfn_0x18_006E9D70();
	virtual void vfn_0x1C(uint32_t owner, const uint32_t &itemId, const void *name);
};
extern cISC4DemandSimulator_006E9D70 *g_b43d74_006E9D70;
extern const char DAT_00b4a5a8_006E9D70[];

class cPortLot_006E9D70
{
public:
	virtual ~cPortLot_006E9D70();
	// Copy of 0x006E91C0, expanded here by the original; not byte-verified.
	cISC4Lot *GetLot()
	{
		if (mLotStale)
		{
			cISC4LotManager *lotManager = g_b43d08_006E9D70;
			lotManager->AddRef();
			mLot = lotManager->GetLot(mCellX, mCellZ, true);
			if (mLot)
				mLot->AddRef();
			lotManager->Release();
			mLotStale = false;
		}
		return mLot;
	}
	uint32_t GetBudgetItemId() const { return mBudgetItemId; }

	int field_0x04, field_0x08;
	bool mLotStale;            // +0x0C
	int16_t mCellX;
	int16_t mCellZ;
	float mEfficiency;         // +0x14
	bool field_0x18, field_0x19;
	uint32_t mBudgetItemId;    // +0x1C
	cISC4Lot *mLot;            // +0x20
	int field_0x24;
};

class cSC4PortDeveloper_006E9D70
{
public:
	virtual void vfn_0x00_006E9D70();
	virtual void vfn_0x04_006E9D70();
	virtual void vfn_0x08_006E9D70();
	virtual void vfn_0x0C_006E9D70();
	virtual void vfn_0x10_006E9D70();
	virtual void vfn_0x14_006E9D70();
	virtual void vfn_0x18_006E9D70();
	virtual void vfn_0x1C();
	virtual void vfn_0x20_006E9D70();
	virtual void vfn_0x24_006E9D70();
	virtual void vfn_0x28_006E9D70();
	virtual void vfn_0x2C_006E9D70();
	virtual void vfn_0x30_006E9D70();
	virtual void vfn_0x34_006E9D70();
	virtual void vfn_0x38_006E9D70();
	virtual void vfn_0x3C_006E9D70();
	virtual void vfn_0x40_006E9D70();
	virtual void UpdateBudget_006E9D70();
	void removeLot(cPortLot_006E9D70 *port);

private:
	uint8_t pad_0x04[0x1C];
	cISC4ZoneManager *mZoneManager;    // +0x20
	uint8_t pad_0x24[0x20];
	std::list<cPortLot_006E9D70 *> mPorts;    // +0x44
};

#pragma code_seg(".text$006E9D70")
void cSC4PortDeveloper_006E9D70::removeLot(cPortLot_006E9D70 *port)
{
	cISC4Lot *lot = port->GetLot();
	cISC4DemandSimulator_006E9D70 *departments = g_b43d74_006E9D70;
	departments->vfn_0x1C(lot->GetBuildingType(0), port->GetBudgetItemId(), DAT_00b4a5a8_006E9D70);
	port->mBudgetItemId = 0;

	cRZRect bounds;
	lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(bounds));
	{
		cCellRegion_006E9D70 region(bounds, true);
		mZoneManager->PlaceZone(reinterpret_cast<SC4CellRegion<int32_t> &>(region), 0, true, true, false, true, false, 0, 0, 0);
	}
	mPorts.remove(port);
	delete port;
	UpdateBudget_006E9D70();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
