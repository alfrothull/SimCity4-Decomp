#include <list>
#include <math.h>
#include "cRZRect.h"
#pragma intrinsic(atan)
#include "cS3DVector3.h"
#include "cRZAutoRefCount.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4Demolition.h"
#include "cISTETerrain.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
// Interfaces: slot numbers from the asm, names after how this function uses them.
struct cISC4Occupant_00698610
{
	V1 virtual unsigned AddRef(); virtual unsigned Release();
	V4 V4 V1 V1 V1
	virtual void GetCellBounds(cRZRect *bounds);                          // +0x38
	virtual void GetPosition(cS3DVector3 *position);                      // +0x3c
	V1 V1 V1
	virtual float GetAltitude();                                          // +0x4c
	V16 V1 V1 V1
	virtual bool IsDemolishable();                                        // +0x9c
};
typedef std::list<cRZAutoRefCount<cISC4Occupant_00698610> > OccupantList_00698610;
class cRZCellMapBool_00698610
{
public:
	virtual ~cRZCellMapBool_00698610() { DestroyData_00698610(); }
	void DestroyData_00698610();                                                    // 0x00441A60
	int field_0x4[4];
};
struct cCellRegion_00698610
{
	cRZRect bounds;
	cRZCellMapBool_00698610 cells;                                                  // +0x10
	cCellRegion_00698610(const cRZRect &rect, bool value);                          // 0x00442640
};
struct cISC4OccupantManager_00698610 { V4 V1 V1 V1 virtual void GetOccupants(OccupantList_00698610 &out, int left, int top, int right, int bottom, int filter); };   // +0x1c
struct cISC4LotManager_00698610
{
	V16 V4 V4 V4 V1 V1
	virtual float GetTargetAltitude(cISC4Occupant_00698610 *occupant, bool flag);    // +0x78
	V4 V1 V1
	virtual void Update(cISC4Occupant_00698610 *occupant, int kind);                 // +0x94
};
struct cISC4Demolition2_00698610 { V4 V4 V1 V1 V1 virtual void DemolishRegion(cCellRegion_00698610 &region, bool a, bool b, bool pay, int c, bool d, bool e, int f, int g, int h); };   // +0x2c
extern cISC4Demolition *g_b43d00_00698610;
extern cISC4BudgetSimulator *g_b43d64_00698610;
struct cLotLevelChecker_00698610
{
	char pad_0x0[0x1c];
	cISC4City *city;                         // +0x1c
	char pad_0x20[8];
	cISC4Demolition2_00698610 *regionDemolition;      // +0x28
	cISC4OccupantManager_00698610 *occupantManager;   // +0x2c
	char pad_0x30[8];
	cISTETerrain *terrain;                   // +0x38
	char pad_0x3c[0x6c - 0x3c];
	cISC4LotManager_00698610 *lotManager;             // +0x6c
	void UpdateOccupants(const cRZRect &area, int kind);
};
#pragma code_seg(".text$00698610")
void cLotLevelChecker_00698610::UpdateOccupants(const cRZRect &area, int kind)
{
	if (area.top > area.bottom || area.left > area.right)
		return;
	if (kind != 3 && kind != 1 && kind != 2)
	{
		OccupantList_00698610 occupants;
		occupantManager->GetOccupants(occupants, area.left, area.top, area.right, area.bottom, 0);
		for (OccupantList_00698610::iterator it = occupants.begin(); it != occupants.end(); ++it)
			lotManager->Update(*it, kind);
	}
	else
	{
		bool pay = kind == 1 || kind == 2;
		OccupantList_00698610 removed;
		OccupantList_00698610 occupants;
		occupantManager->GetOccupants(occupants, area.left, area.top, area.right, area.bottom, 0);
		cCellRegion_00698610 region(area, false);
		for (OccupantList_00698610::iterator it = occupants.begin(); it != occupants.end(); ++it)
		{
			cISC4Occupant_00698610 *occupant = *it;
			cS3DVector3 position;
			occupant->GetPosition(&position);
			float y = position.y;
			float ground = terrain->GetAltitude(position.x, position.z);
			float difference = ground - y;
			cRZRect bounds;
			occupant->GetCellBounds(&bounds);
			bool change = difference < -1.0f || difference > 2.0f;
			if (!change)
			{
				float altitude = occupant->GetAltitude();
				float target = lotManager->GetTargetAltitude(occupant, false);
				float scale = 1.0f / city->CellWidthX();
				change = (float)atan(target * scale) - (float)atan(scale * altitude) > 0.08726647f;
			}
			if (change)
			{
				if (occupant->IsDemolishable())
				{
					removed.push_back(cRZAutoRefCount<cISC4Occupant_00698610>(occupant));
				}
				else
				{
					cRZRect cells;
					occupant->GetCellBounds(&cells);
					cCellRegion_00698610 occupied_00698610(cells, true);
					regionDemolition->DemolishRegion(occupied_00698610, false, true, pay, 0, true, true, 0, 0, 0);
				}
			}
			else
				lotManager->Update(occupant, kind);
		}
		__int64 cost = 0;
		g_b43d00_00698610->DemolishLots(true, reinterpret_cast<const std::list<cISC4Lot *> &>(removed), 0, true, true, 0, &cost, 0);
		if (pay && cost > 0)
		{
			cISC4BudgetSimulator *budget = g_b43d64_00698610;
			__int64 funds = budget->GetTotalFunds() - cost;
			budget->SetTotalFunds(funds);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
