#include <vector>
#include <list>
#include "cRZAutoRefCount.h"
#include "cRZRandom.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"

typedef std::list<cRZAutoRefCount<cISC4Lot> > LotList_006CB260;

struct cISC4BusinessUnit                                    // lots developed together
{
	cISC4BusinessUnit();                                    // 0x6C0800
	virtual void vfn_0x00_006CB260(); virtual void vfn_0x04_006CB260(); virtual void vfn_0x08_006CB260();
	virtual void AddLot(cISC4Lot *lot);               // +0x0c
	virtual void vfn_0x10_006CB260();
	virtual LotList_006CB260 *GetLots();         // +0x14
	char data[0x1c];
};
struct tBuildingInfo_006CB260 { int purpose; };
struct cISC4BuildingManager_006CB260
{
	virtual void vfn_0x00_006CB260(); virtual void vfn_0x04_006CB260(); virtual void vfn_0x08_006CB260(); virtual void vfn_0x0c_006CB260(); virtual void vfn_0x10_006CB260();
	virtual void vfn_0x14_006CB260(); virtual void vfn_0x18_006CB260(); virtual void vfn_0x1c_006CB260(); virtual void vfn_0x20_006CB260(); virtual void vfn_0x24_006CB260();
	virtual void vfn_0x28_006CB260(); virtual void vfn_0x2c_006CB260(); virtual void vfn_0x30_006CB260(); virtual void vfn_0x34_006CB260(); virtual void vfn_0x38_006CB260();
	virtual void vfn_0x3c_006CB260(); virtual void vfn_0x40_006CB260(); virtual void vfn_0x44_006CB260(); virtual void vfn_0x48_006CB260(); virtual void vfn_0x4c_006CB260();
	virtual void vfn_0x50_006CB260(); virtual void vfn_0x54_006CB260(); virtual void vfn_0x58_006CB260(); virtual void vfn_0x5c_006CB260(); virtual void vfn_0x60_006CB260();
	virtual void vfn_0x64_006CB260(); virtual void vfn_0x68_006CB260(); virtual void vfn_0x6c_006CB260(); virtual void vfn_0x70(); virtual void vfn_0x74_006CB260();
	virtual void vfn_0x78_006CB260(); virtual void vfn_0x7c_006CB260(); virtual void vfn_0x80_006CB260(); virtual void vfn_0x84(); virtual void vfn_0x88_006CB260();
	virtual void vfn_0x8c_006CB260(); virtual void vfn_0x90_006CB260(); virtual void vfn_0x94_006CB260(); virtual void vfn_0x98_006CB260();
	virtual const tBuildingInfo_006CB260 *GetBuildingInfo(uint32_t buildingType);   // +0x9c
};
extern cRZRandom gRandom_006CB260;                             // 0xB49AF0

struct cSC4LotDeveloper_006CB260
{
	char pad_0x00[0x18];
	cISC4BuildingManager_006CB260 *buildingManager;            // +0x18
	char pad_0x1c[8];
	cISC4LotManager *lotManager;                      // +0x24
	char pad_0x28[0x5e - 0x28];
	bool field_0x5e;
	void PickUnitToJoin(cISC4Lot *lot);
};

#pragma code_seg(".text$006CB260")
void cSC4LotDeveloper_006CB260::PickUnitToJoin(cISC4Lot *lot)
{
	int x, z;
	lot->GetLocation(x, z);
	if (lot->GetUnit())
		return;
	uint32_t buildingType = lot->GetBuildingType(1);
	if (!buildingType)
		return;
	const tBuildingInfo_006CB260 *info = buildingManager->GetBuildingInfo(buildingType);
	if (info->purpose < 5 || info->purpose > 8)
		return;

	LotList_006CB260 neighbours;
	lotManager->GetLotsSurroundingLot(lot, reinterpret_cast<std::list<cISC4Lot *> &>(neighbours), 1);
	lotManager->GetLotsSurroundingLot(lot, reinterpret_cast<std::list<cISC4Lot *> &>(neighbours), 2);
	lotManager->GetLotsSurroundingLot(lot, reinterpret_cast<std::list<cISC4Lot *> &>(neighbours), 4);
	lotManager->GetLotsSurroundingLot(lot, reinterpret_cast<std::list<cISC4Lot *> &>(neighbours), 8);

	std::vector<cRZAutoRefCount<cISC4Lot> > candidates;
	for (LotList_006CB260::iterator it = neighbours.begin(); it != neighbours.end(); ++it)
	{
		cISC4Lot *other = *it;
		uint32_t otherType = other->GetBuildingType(1);
		if (otherType && (other->GetState() > 1 || other->GetUnit())
			&& buildingManager->GetBuildingInfo(otherType)->purpose == info->purpose)
		{
			if (info->purpose == 5)
			{
				if (other->GetBuilding())
				{
					cRZAutoRefCount<cISC4Lot> reference(other);
					candidates.push_back(reference);
				}
			}
			else
			{
				bool joinable = other->HasRoadAccess();
				if (!joinable)
				{
					cISC4Lot *joined = other->GetTravelDesignate();
					joinable = joined && joined->HasRoadAccess();
				}
				if (joinable)
				{
					cRZAutoRefCount<cISC4Lot> reference(other);
					candidates.push_back(reference);
				}
			}
		}
	}

	int count = candidates.size();
	if (count > 0)
	{
		cISC4Lot *picked = candidates[gRandom_006CB260.RandomUint32Uniform(count)];
		cISC4BusinessUnit *unit = picked->GetUnit();
		if (!unit)
		{
			unit = new cISC4BusinessUnit;
			unit->AddLot(picked);
		}
		unit->AddLot(lot);
		if (info->purpose == 5)
			lot->SetTravelDesignate(unit->GetLots()->front());
		else
			field_0x5e = true;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
