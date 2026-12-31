#include <algorithm>
#include <list>
#include <map>
#include "cIGZVariant.h"
#include "cGZPersistResourceKey.h"
#include "cRZRandom.h"
#include "cRZAutoRefCount.h"
struct cRZRect
{
	int left, top, right, bottom;
	int CellsX() const { return right - left + 1; }
	int CellsZ() const { return bottom - top + 1; }
	bool Intersects(const cRZRect &other) const
	{
		return right >= other.left && left <= other.right && bottom >= other.top && top <= other.bottom;
	}
};
// TODO(layout): only the fields read here are known; the size comes from the stack frame.
struct cDevelopmentInfo_0070B640 { int kind; char pad_0x4[0xc]; unsigned char minValue, maxValue; char pad_0x12[0x24 - 0x12]; };
struct cBuildingClass_0070B640 { int purpose; int wealth; unsigned short capacity; };
class cISC4Lot_0070B640;
typedef std::list<cISC4Lot_0070B640 *> LotList_0070B640;
typedef std::list<cRZAutoRefCount<cISC4Lot_0070B640> > LotRefList_0070B640;
class cISC4Building_0070B640
{
public:
	virtual void vfn_0x00_0070B640(); virtual void vfn_0x04_0070B640(); virtual void vfn_0x08_0070B640(); virtual void vfn_0x0c_0070B640();
	virtual void vfn_0x10_0070B640(); virtual void vfn_0x14_0070B640(); virtual void vfn_0x18_0070B640(); virtual void vfn_0x1c_0070B640();
	virtual void vfn_0x20_0070B640(); virtual void vfn_0x24_0070B640(); virtual void vfn_0x28_0070B640();
	virtual unsigned char GetStage();   // +0x2C
};
class cISC4Lot_0070B640
{
public:
	virtual void vfn_0x00_0070B640(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c_0070B640();
	virtual void vfn_0x10_0070B640(); virtual void vfn_0x14_0070B640(); virtual void vfn_0x18_0070B640(); virtual void vfn_0x1c_0070B640();
	virtual void vfn_0x20_0070B640();
	virtual cISC4Building_0070B640 *GetLotConfiguration();   // +0x24
	virtual void vfn_0x28_0070B640(); virtual void vfn_0x2c_0070B640(); virtual void vfn_0x30_0070B640(); virtual void vfn_0x34_0070B640();
	virtual void GetBoundingRect(cRZRect *rect);   // +0x38
	virtual void vfn_0x3c_0070B640(); virtual void vfn_0x40_0070B640(); virtual void vfn_0x44_0070B640(); virtual void vfn_0x48_0070B640();
	virtual void vfn_0x4c_0070B640(); virtual void vfn_0x50_0070B640();
	virtual void GetLocation(int *x, int *z);   // +0x54
	virtual void vfn_0x58_0070B640();
	virtual int GetFacing_0070B640();   // +0x5C
	virtual void SetFacing(int tract);   // +0x60
	virtual void vfn_0x64_0070B640(); virtual void vfn_0x68_0070B640(); virtual void vfn_0x6c_0070B640();
	virtual bool vfn_0x70();   // +0x70
	virtual bool vfn_0x74(int kind);   // +0x74
	virtual void vfn_0x78_0070B640();
	virtual int GetZone();   // +0x7C
	virtual void vfn_0x80_0070B640();
	virtual int GetState();   // +0x84
	virtual void SetState(int state, int a, int b);   // +0x88
	virtual void vfn_0x8c_0070B640(); virtual void vfn_0x90_0070B640();
	virtual bool vfn_0x94();   // +0x94
	virtual bool vfn_0x98();   // +0x98
	virtual void vfn_0x9c_0070B640();
	virtual unsigned vfn_0xa0();   // +0xA0
	virtual void vfn_0xa4_0070B640(); virtual void vfn_0xa8_0070B640();
	virtual bool IsHistorical();   // +0xAC
	virtual void vfn_0xb0_0070B640(); virtual void vfn_0xb4_0070B640();
	virtual int GetBuildingType(int index);   // +0xB8
	virtual void vfn_0xbc_0070B640(); virtual void vfn_0xc0_0070B640(); virtual void vfn_0xc4_0070B640(); virtual void vfn_0xc8_0070B640();
	virtual void vfn_0xcc_0070B640(); virtual void vfn_0xd0_0070B640(); virtual void vfn_0xd4_0070B640(); virtual void vfn_0xd8_0070B640();
	virtual void SetPopulation(int purpose, int capacity);   // +0xDC
};
class cISC4LotDeveloper_0070B640
{
public:
	virtual void vfn_0x00_0070B640(); virtual void vfn_0x04_0070B640(); virtual void vfn_0x08_0070B640(); virtual void vfn_0x0c_0070B640();
	virtual void vfn_0x10_0070B640(); virtual void vfn_0x14_0070B640();
	virtual void DevelopLot(cISC4Lot_0070B640 *lot, int configuration, int building, int flag);   // +0x18
};
class cISC4LotConfigurationPicker_0070B640
{
public:
	virtual void vfn_0x00_0070B640(); virtual void vfn_0x04_0070B640(); virtual void vfn_0x08_0070B640(); virtual void vfn_0x0c_0070B640();
	virtual void vfn_0x10_0070B640(); virtual void vfn_0x14_0070B640(); virtual void vfn_0x18_0070B640(); virtual void vfn_0x1c_0070B640();
	virtual int GetConfiguration(int building);   // +0x20
};
class cISCProperty_0070B640
{
public:
	virtual void vfn_0x00_0070B640(); virtual void vfn_0x04_0070B640(); virtual void vfn_0x08_0070B640(); virtual void vfn_0x0c_0070B640();
	virtual void vfn_0x10_0070B640();
	virtual cIGZVariant *GetValue();   // +0x14
};
class cISCPropertyHolder_0070B640
{
public:
	virtual void vfn_0x00_0070B640(); virtual void vfn_0x04_0070B640(); virtual void vfn_0x08_0070B640(); virtual void vfn_0x0c_0070B640();
	virtual void vfn_0x10_0070B640(); virtual void vfn_0x14_0070B640(); virtual void vfn_0x18_0070B640(); virtual void vfn_0x1c_0070B640();
	virtual void vfn_0x20_0070B640();
	virtual cISCProperty_0070B640 *GetProperty(unsigned id);   // +0x24
};
class cISCResExemplar_0070B640
{
public:
	virtual void vfn_0x00_0070B640(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c_0070B640();
	virtual void vfn_0x10_0070B640(); virtual void vfn_0x14_0070B640(); virtual void vfn_0x18_0070B640();
	virtual cISCPropertyHolder_0070B640 *AsISCPropertyHolder();   // +0x1C
};
class cIGZPersistResourceManager_0070B640
{
public:
	virtual void vfn_0x00_0070B640(); virtual void vfn_0x04_0070B640(); virtual void vfn_0x08_0070B640();
	virtual bool GetResource(const cGZPersistResourceKey &key, unsigned iid, void **resource, int a, int b);   // +0x0C
};
extern cIGZPersistResourceManager_0070B640 *gResourceManager_0070B640;   // 0x00B43CA8
extern cRZRandom gRandom_0070B640;   // 0x00B4AFD8
class cISC4BuildingClassifier_0070B640
{
public:
	virtual void vfn_0x00_0070B640(); virtual void vfn_0x04_0070B640(); virtual void vfn_0x08_0070B640(); virtual void vfn_0x0c_0070B640();
	virtual void vfn_0x10_0070B640(); virtual void vfn_0x14_0070B640(); virtual void vfn_0x18_0070B640(); virtual void vfn_0x1c_0070B640();
	virtual void vfn_0x20_0070B640(); virtual void vfn_0x24_0070B640(); virtual void vfn_0x28_0070B640(); virtual void vfn_0x2c_0070B640();
	virtual void vfn_0x30_0070B640(); virtual void vfn_0x34_0070B640(); virtual void GetBuildingKey(int building, cGZPersistResourceKey &key); virtual void vfn_0x3c_0070B640();
	virtual void vfn_0x40_0070B640(); virtual void vfn_0x44_0070B640(); virtual void vfn_0x48_0070B640(); virtual void vfn_0x4c_0070B640();
	virtual void vfn_0x50_0070B640(); virtual void vfn_0x54_0070B640(); virtual void vfn_0x58_0070B640(); virtual void vfn_0x5c_0070B640();
	virtual void vfn_0x60_0070B640(); virtual void vfn_0x64_0070B640(); virtual void vfn_0x68_0070B640(); virtual void vfn_0x6c_0070B640();
	virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78_0070B640(); virtual void vfn_0x7c_0070B640();
	virtual void vfn_0x80_0070B640(); virtual void vfn_0x84_0070B640(); virtual void vfn_0x88_0070B640(); virtual void vfn_0x8c_0070B640();
	virtual void vfn_0x90_0070B640(); virtual void vfn_0x94(); virtual void vfn_0x98();
	virtual cBuildingClass_0070B640 *GetClass(int id);   // +0x9C
	virtual void vfn_0xa0();
	virtual void vfn_0xa4_0070B640();
	virtual void vfn_0xa8_0070B640();
	virtual void vfn_0xac_0070B640();
	virtual void vfn_0xb0_0070B640();
	virtual void vfn_0xb4_0070B640();
	virtual void vfn_0xb8_0070B640();
	virtual void vfn_0xbc_0070B640();
	virtual void vfn_0xc0_0070B640();
	virtual void vfn_0xc4_0070B640();
	virtual bool CanSpend(int amount);   // +0xC8
	virtual void Spend(int amount);   // +0xCC
};
class cISC4ValueMap_0070B640
{
public:
	virtual void vfn_0x00_0070B640(); virtual void vfn_0x04_0070B640(); virtual void vfn_0x08_0070B640(); virtual void vfn_0x0c_0070B640();
	virtual void vfn_0x10_0070B640(); virtual void vfn_0x14_0070B640();
	virtual unsigned char GetValue(int x, int z);   // +0x18
};
class cISC4LotManager_0070B640
{
public:
	virtual void vfn_0x00_0070B640(); virtual void vfn_0x04_0070B640(); virtual void vfn_0x08_0070B640(); virtual void vfn_0x0c_0070B640();
	virtual void vfn_0x10_0070B640(); virtual void vfn_0x14_0070B640();
	virtual cISC4Lot_0070B640 *GetLot_0070B640(int x, int z, bool flag);   // +0x18
	virtual void vfn_0x1c_0070B640(); virtual void vfn_0x20_0070B640();
	virtual void GetLotsSurroundingLot(cISC4Lot_0070B640 *lot, LotRefList_0070B640 &lots, int side);   // +0x24
	virtual void GetLotsSurroundingRect(const cRZRect &area, LotRefList_0070B640 &lots, int side);   // +0x28
	virtual void vfn_0x2c_0070B640(); virtual void vfn_0x30_0070B640(); virtual void vfn_0x34_0070B640(); virtual void vfn_0x38_0070B640();
	virtual void vfn_0x3c_0070B640(); virtual void vfn_0x40_0070B640(); virtual void vfn_0x44_0070B640(); virtual void vfn_0x48_0070B640();
	virtual void vfn_0x4c_0070B640();
	virtual int TestArea(int x, int z, int width, int depth, int a, int b, int c);   // +0x50
};
class cISC4ZoneManager_0070B640
{
public:
	virtual void vfn_0x00_0070B640(); virtual void vfn_0x04_0070B640(); virtual void vfn_0x08_0070B640(); virtual void vfn_0x0c_0070B640();
	virtual void vfn_0x10_0070B640(); virtual void vfn_0x14_0070B640(); virtual void vfn_0x18_0070B640(); virtual void vfn_0x1c_0070B640();
	virtual void vfn_0x20_0070B640(); virtual void vfn_0x24_0070B640(); virtual void vfn_0x28_0070B640(); virtual void vfn_0x2c_0070B640();
	virtual char GetZoneType(int x, int z);   // +0x30
};
class cISC4PowerMap_0070B640
{
public:
	virtual void vfn_0x00_0070B640(); virtual void vfn_0x04_0070B640(); virtual void vfn_0x08_0070B640(); virtual void vfn_0x0c_0070B640();
	virtual void vfn_0x10_0070B640(); virtual void vfn_0x14_0070B640(); virtual void vfn_0x18_0070B640();
	virtual bool IsServed(int x, int z);   // +0x1C
};
class cISC4UtilitySource_0070B640
{
public:
	virtual void vfn_0x00_0070B640(); virtual void vfn_0x04_0070B640(); virtual void vfn_0x08_0070B640(); virtual void vfn_0x0c_0070B640();
	virtual void vfn_0x10_0070B640(); virtual void vfn_0x14_0070B640(); virtual void vfn_0x18_0070B640(); virtual void vfn_0x1c_0070B640();
	virtual void vfn_0x20_0070B640(); virtual void vfn_0x24_0070B640(); virtual void vfn_0x28_0070B640(); virtual void vfn_0x2c_0070B640();
	virtual void vfn_0x30_0070B640();
	virtual cISC4PowerMap_0070B640 *GetMap();   // +0x34
};
class cISC4Demand_0070B640
{
public:
	virtual void vfn_0x00_0070B640(); virtual void vfn_0x04_0070B640(); virtual void vfn_0x08_0070B640(); virtual void vfn_0x0c_0070B640();
	virtual void vfn_0x10_0070B640(); virtual void vfn_0x14_0070B640(); virtual void vfn_0x18_0070B640();
	virtual int GetKind();   // +0x1C
	virtual void vfn_0x20_0070B640();
	virtual void GetInfo(cDevelopmentInfo_0070B640 *info);   // +0x24
};
typedef std::map<cISC4Lot_0070B640 *, int> LotResultMap_0070B640;
struct cTract_0070B640
{
	char pad_0x0[0x10];
	int facing;                                      // +0x10
	char pad_0x14[0x38 - 0x14];
	cRZRect area;                                    // +0x38
};
struct cStatisticsHolder_0070B640 { char pad_0x0[0x60]; int *lotResults; };
bool IsKindAllowedInZone_0070B640(int kind, int zone);        // 0x00695390
class cSC4TractDeveloper_0070B640
{
public:
	int BuildFarm(cTract_0070B640 *tract);
	int Build(cTract_0070B640 *tract);                        // 0x0070B440
	// codegen-only: inline copy of 0x00707A60 (visible there to the original compiler too); not byte-verified here
	int TestLot_0070B640(cISC4Lot_0070B640 *lot, bool useCache)
	{
		if (useCache)
		{
			LotResultMap_0070B640::iterator found = lotResults.find(lot);
			if (found != lotResults.end())
				return (*found).second;
		}
		int lotX, lotZ;
		cDevelopmentInfo_0070B640 info;
		int result = 0x1b;
		lot->GetLocation(&lotX, &lotZ);
		demand->GetInfo(&info);
		if (!IsKindAllowedInZone_0070B640(info.kind, zoneManager->GetZoneType(lotX, lotZ)))
			result = 6;
		if (result == 0x1b)
		{
			if (useCache && lot->vfn_0x94() && lot->vfn_0xa0() < 180)
				result = 0x13;
		}
		if (result == 0x1b)
		{
			if (info.minValue != 0 || info.maxValue != 0)
			{
				int value = valueMap->GetValue(lotX, lotZ);
				if (value < info.minValue || value > info.maxValue)
				{
					rejectedValue = value;
					result = 0x16;
				}
			}
		}
		if (result == 0x1b)
		{
			int state = lot->GetState();
			if (state == 2 || state >= 5)
				result = 4;
		}
		if (result == 0x1b)
		{
			cRZRect rect;
			lot->GetBoundingRect(&rect);
			int test = lotManager->TestArea(rect.left, rect.top, rect.CellsX(), rect.CellsZ(), 0, 0, 0);
			if (test != 8 && test != 7)
			switch (test)
			{
			case 0: result = 0; break;   // own entry in the jump table at 0x708BEC
			case 1: result = 4; break;
			case 2: result = 6; break;
			case 3: result = 3; break;
			default: result = 0; break;
			}
		}
		if (result == 0x1b)
		{
			if (lot->vfn_0x98())
			{
				int building = lot->GetBuildingType(0);
				if (building)
				{
					cBuildingClass_0070B640 *buildingClass = buildingClasses->GetClass(building);
					if (buildingClass->purpose == 5 || (buildingClass->purpose == 7 && purpose == 6))
						result = 0xf;
					else
					{
						if (useCache && !anyWealth && wealth != buildingClass->wealth)
							result = 0x10;
						if (useCache && result == 0x1b)
						{
							if (wealth < buildingClass->wealth || (buildingClass->purpose != purpose && wealth <= buildingClass->wealth))
								result = 0x10;
						}
						if (result == 0x1b)
						{
							if (lot->IsHistorical())
								result = 0x12;
						}
						if (result == 0x1b)
						{
							cISC4Building_0070B640 *occupant = lot->GetLotConfiguration();
							if (occupant)
							{
								unsigned char oldStage = occupant->GetStage();
								bool higher = buildingClass->wealth == wealth ? stage > oldStage : stage >= oldStage;
								if (!higher)
									result = 0x11;
							}
						}
					}
				}
				else
					result = 4;
			}
		}
		if (result == 0x1b)
		{
			int kind = demand->GetKind();
			if (kind != 1)
			{
				if (kind > 5 && kind <= 8)
				{
					if (!lot->vfn_0x74(kind))
						result = 0x15;
				}
				else
				{
					if (!lot->vfn_0x70())
						result = 0x15;
				}
			}
			else
			{
				if (!utilities->GetMap()->IsServed(lotX, lotZ))
					result = 0x15;
			}
		}
		if (useCache)
			lotResults[lot] = result;
		++statisticsHolder->lotResults[result];
		return result;
	}
	char pad_0x0[0x1c];
	cISC4BuildingClassifier_0070B640 *buildingClasses;        // +0x1c
	cISC4ValueMap_0070B640 *valueMap;                         // +0x20
	cISC4LotConfigurationPicker_0070B640 *configurations;     // +0x24
	cISC4LotDeveloper_0070B640 *lotDeveloper;                 // +0x28
	cISC4LotManager_0070B640 *lotManager;                     // +0x2c
	char pad_0x30[8];
	cISC4UtilitySource_0070B640 *utilities;                   // +0x38
	cISC4ZoneManager_0070B640 *zoneManager;                   // +0x3c
	char pad_0x40[0x6c - 0x40];
	bool anyWealth;                                  // +0x6c
	char pad_0x6d[0x80 - 0x6d];
	cISC4Demand_0070B640 *demand;                             // +0x80
	char pad_0x84[8];
	int stage;                                       // +0x8c
	char pad_0x90[8];
	int wealth;                                      // +0x98
	int purpose;                                     // +0x9c
	char pad_0xa0[0xf4 - 0xa0];
	int buildingID;                                  // +0xf4
	int rejectedValue;                               // +0xf8
	char pad_0xfc[0x10c - 0xfc];
	LotResultMap_0070B640 lotResults;                         // +0x10c
	char pad_0x118[0x170 - 0x118];
	cStatisticsHolder_0070B640 *statisticsHolder;             // +0x170
};
#pragma code_seg(".text$0070B640")
int cSC4TractDeveloper_0070B640::BuildFarm(cTract_0070B640 *tract)
{
	int result = 0;
	LotList_0070B640 farmLots;
	LotRefList_0070B640 lots;
	const cRZRect &area = tract->area;
	lotManager->GetLotsSurroundingRect(area, lots, 1);
	lotManager->GetLotsSurroundingRect(area, lots, 2);
	lotManager->GetLotsSurroundingRect(area, lots, 4);
	lotManager->GetLotsSurroundingRect(area, lots, 8);
	for (LotRefList_0070B640::iterator it = lots.begin(); it != lots.end(); ++it)
	{
		cISC4Lot_0070B640 *lot = *it;
		cRZRect rect;
		lot->GetBoundingRect(&rect);
		if (!rect.Intersects(area))
		{
			int test = TestLot_0070B640(lot, true);
			if (test == 0x1b || test == 0x15)
			{
				if (std::find(farmLots.begin(), farmLots.end(), lot) == farmLots.end())
				{
					farmLots.push_back(lot);
					lotManager->GetLotsSurroundingLot(lot, lots, 1);
					lotManager->GetLotsSurroundingLot(lot, lots, 2);
					lotManager->GetLotsSurroundingLot(lot, lots, 4);
					lotManager->GetLotsSurroundingLot(lot, lots, 8);
				}
			}
		}
	}
	int count = farmLots.size();
	if (count >= 15 && buildingClasses->CanSpend(count + 30))
	{
		buildingClasses->Spend(30);
		result = Build(tract);
		if (result == 0x1b)
		{
			cISCProperty_0070B640 *property = 0;
			cGZPersistResourceKey key;
			buildingClasses->GetBuildingKey(buildingID, key);
			cISCResExemplar_0070B640 *exemplar = 0;
			if (gResourceManager_0070B640->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0))
				property = exemplar->AsISCPropertyHolder()->GetProperty(0x29b55f73);
			int fieldID = 0;
			if (property)
			{
				cIGZVariant *value = property->GetValue();
				uint32_t *fieldIDs = value->RefUint32();
				int fieldCount = value->GetCount();
				fieldID = fieldIDs[gRandom_0070B640.RandomUint32Uniform(fieldCount)];
			}
			int capacity = buildingClasses->GetClass(fieldID)->capacity;
			int configuration = configurations->GetConfiguration(fieldID);
			if (configuration)
			{
				for (LotList_0070B640::iterator it = farmLots.begin(); it != farmLots.end(); ++it)
				{
					cISC4Lot_0070B640 *lot = *it;
					lot->SetFacing(tract->facing);
					lotDeveloper->DevelopLot(lot, configuration, fieldID, 0);
					LotResultMap_0070B640::iterator found = lotResults.find(lot);
					if (found != lotResults.end())
						lotResults.erase(found);
					lot->SetState(3, 0, 0);
					lot->SetPopulation(0x4100, capacity);
				}
			}
			else
				buildingClasses->Spend(count);
			if (exemplar)
				exemplar->Release();
		}
		else
			buildingClasses->Spend(count);
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
