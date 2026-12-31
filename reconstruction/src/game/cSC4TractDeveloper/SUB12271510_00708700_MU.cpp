// cSC4TractDeveloper_00708700: tests whether the lots under a tract may be merged into one
#include <vector>
#include <map>
#include <set>
#include "cISC4City.h"
#include "cISC4GrowthDeveloper.h"
#include "cISC4LandValueSimulator.h"

struct SC4Rect_00708700
{
	int left, top, right, bottom;
	int Width() const { return right - left + 1; }
	int Height() const { return bottom - top + 1; }
};
// cISC4BuildingDevelopmentSimulator_00708700::ConstructionProfile_00708700; only the fields read here are known, the size comes from the frame
struct ConstructionProfile_00708700
{
	int purpose;
	char pad_0x04[0xc];
	uint8_t minLandValue, maxLandValue;               // +0x10
	char pad_0x12[0x24 - 0x12];
};
struct BuildingClass_00708700 { int purpose; int wealth; };
class cISC4LotConfiguration_00708700
{
public:
	virtual void vfn_0x00_00708700(); virtual void vfn_0x04_00708700(); virtual void vfn_0x08_00708700(); virtual void vfn_0x0c_00708700(); virtual void vfn_0x10_00708700();
	virtual void vfn_0x14_00708700(); virtual void vfn_0x18_00708700(); virtual void vfn_0x1c(); virtual void vfn_0x20_00708700(); virtual void vfn_0x24_00708700();
	virtual void vfn_0x28_00708700();
	virtual uint8_t GetGrowthStage();   // +0x2c
};
class cISC4Lot_00708700
{
public:
	virtual void vfn_0x00_00708700(); virtual void vfn_0x04_00708700(); virtual void vfn_0x08_00708700(); virtual void vfn_0x0c_00708700(); virtual void vfn_0x10_00708700();
	virtual void vfn_0x14_00708700(); virtual void vfn_0x18_00708700(); virtual void vfn_0x1c(); virtual void vfn_0x20_00708700();
	virtual cISC4LotConfiguration_00708700 *GetLotConfiguration();   // +0x24
	virtual void vfn_0x28_00708700(); virtual void vfn_0x2c_00708700(); virtual void vfn_0x30_00708700(); virtual void vfn_0x34();
	virtual bool GetBoundingRect(SC4Rect_00708700 &rect);   // +0x38
	virtual void vfn_0x3c_00708700(); virtual void vfn_0x40_00708700(); virtual void vfn_0x44_00708700(); virtual void vfn_0x48_00708700(); virtual void vfn_0x4c_00708700();
	virtual void vfn_0x50();
	virtual bool GetLocation(int &x, int &z);   // +0x54
	virtual void vfn_0x58_00708700();
	virtual int GetFacing();   // +0x5c
	virtual void vfn_0x60_00708700(); virtual void vfn_0x64_00708700(); virtual void vfn_0x68_00708700(); virtual void vfn_0x6c_00708700();
	virtual bool HasRoadAccess();   // +0x70
	virtual bool HasOrganicRoadAccess(int purpose);   // +0x74
	virtual void vfn_0x78_00708700();
	virtual int GetZoneType();   // +0x7c
	virtual void vfn_0x80_00708700();
	virtual int GetState();   // +0x84
	virtual void vfn_0x88_00708700(); virtual void vfn_0x8c_00708700(); virtual void vfn_0x90_00708700();
	virtual bool IsInLivableState();   // +0x94
	virtual bool HasCapacity();   // +0x98
	virtual void vfn_0x9c();
	virtual uint32_t GetDaysSinceLastStateChange();   // +0xa0
	virtual void vfn_0xa4_00708700(); virtual void vfn_0xa8_00708700();
	virtual bool IsHistorical();   // +0xac
	virtual void vfn_0xb0_00708700(); virtual void vfn_0xb4_00708700();
	virtual uint32_t GetBuildingType(bool flag);   // +0xb8
};
class cISC4BuildingDevelopmentSimulator_00708700
{
public:
	virtual void vfn_0x00_00708700(); virtual void vfn_0x04_00708700(); virtual void vfn_0x08_00708700(); virtual void vfn_0x0c_00708700(); virtual void vfn_0x10_00708700();
	virtual void vfn_0x14_00708700(); virtual void vfn_0x18_00708700(); virtual void vfn_0x1c(); virtual void vfn_0x20_00708700(); virtual void vfn_0x24_00708700();
	virtual void vfn_0x28_00708700(); virtual void vfn_0x2c_00708700(); virtual void vfn_0x30_00708700(); virtual void vfn_0x34(); virtual void vfn_0x38_00708700();
	virtual void vfn_0x3c_00708700(); virtual void vfn_0x40_00708700(); virtual void vfn_0x44_00708700(); virtual void vfn_0x48_00708700(); virtual void vfn_0x4c_00708700();
	virtual void vfn_0x50(); virtual void vfn_0x54_00708700(); virtual void vfn_0x58_00708700(); virtual void vfn_0x5c_00708700(); virtual void vfn_0x60_00708700();
	virtual void vfn_0x64_00708700(); virtual void vfn_0x68_00708700(); virtual void vfn_0x6c_00708700(); virtual void vfn_0x70_00708700(); virtual void vfn_0x74_00708700();
	virtual void vfn_0x78_00708700(); virtual void vfn_0x7c_00708700(); virtual void vfn_0x80_00708700(); virtual void vfn_0x84_00708700(); virtual void vfn_0x88_00708700();
	virtual void vfn_0x8c_00708700(); virtual void vfn_0x90_00708700(); virtual void vfn_0x94_00708700(); virtual void vfn_0x98_00708700();
	virtual const BuildingClass_00708700 *vfn_0x9c(uint32_t buildingType);   // +0x9c
};
class cISC4LotManager_00708700
{
public:
	virtual void vfn_0x00_00708700(); virtual void vfn_0x04_00708700(); virtual void vfn_0x08_00708700(); virtual void vfn_0x0c_00708700(); virtual void vfn_0x10_00708700();
	virtual void vfn_0x14_00708700();
	virtual cISC4Lot_00708700 *GetLot(int x, int z, bool flag);   // +0x18
	virtual void vfn_0x1c(); virtual void vfn_0x20_00708700(); virtual void vfn_0x24_00708700(); virtual void vfn_0x28_00708700(); virtual void vfn_0x2c_00708700();
	virtual void vfn_0x30_00708700(); virtual void vfn_0x34(); virtual void vfn_0x38_00708700(); virtual void vfn_0x3c_00708700(); virtual void vfn_0x40_00708700();
	virtual void vfn_0x44_00708700(); virtual void vfn_0x48_00708700(); virtual void vfn_0x4c_00708700();
	virtual int vfn_0x50(int x, int z, int width, int depth, int a, int b, int c);   // +0x50
};
class cISC4ZoneManager_00708700
{
public:
	virtual void vfn_0x00_00708700(); virtual void vfn_0x04_00708700(); virtual void vfn_0x08_00708700(); virtual void vfn_0x0c_00708700(); virtual void vfn_0x10_00708700();
	virtual void vfn_0x14_00708700(); virtual void vfn_0x18_00708700(); virtual void vfn_0x1c(); virtual void vfn_0x20_00708700(); virtual void vfn_0x24_00708700();
	virtual void vfn_0x28_00708700(); virtual void vfn_0x2c_00708700();
	virtual int GetZoneType(int x, int z);   // +0x30
};
// result of slot 0x34 of the traffic simulator
class cTrafficCellMap_00708700
{
public:
	virtual void vfn_0x00_00708700(); virtual void vfn_0x04_00708700(); virtual void vfn_0x08_00708700(); virtual void vfn_0x0c_00708700(); virtual void vfn_0x10_00708700();
	virtual void vfn_0x14_00708700(); virtual void vfn_0x18_00708700();
	virtual bool vfn_0x1c(int x, int z);   // +0x1c
};
class cISC4TrafficSimulator_00708700
{
public:
	virtual void vfn_0x00_00708700(); virtual void vfn_0x04_00708700(); virtual void vfn_0x08_00708700(); virtual void vfn_0x0c_00708700(); virtual void vfn_0x10_00708700();
	virtual void vfn_0x14_00708700(); virtual void vfn_0x18_00708700(); virtual void vfn_0x1c(); virtual void vfn_0x20_00708700(); virtual void vfn_0x24_00708700();
	virtual void vfn_0x28_00708700(); virtual void vfn_0x2c_00708700(); virtual void vfn_0x30_00708700();
	virtual cTrafficCellMap_00708700 *vfn_0x34();   // +0x34
};
typedef std::set<cISC4Lot_00708700 *> LotSet_00708700;
struct cTract_00708700
{
	char pad_0x00[0x10];
	int facing;                                       // +0x10
	int field_0x14;
	LotSet_00708700 lots;                                      // +0x18
	char pad_0x24[0x38 - 0x24];
	SC4Rect_00708700 area;                                     // +0x38
};
struct cAggregationStatistics_00708700
{
	char pad_0x00[0xc];
	int wrongShape;                                   // +0x0c
	char pad_0x10[8];
	int mixedZones;                                   // +0x18
	char pad_0x1c[0x54 - 0x1c];
	int noLotFacing;                                  // +0x54
	char pad_0x58[0x6c - 0x58];
	int accepted;                                     // +0x6c
};
struct cDeveloperStatistics_00708700
{
	char pad_0x00[0x60];
	std::vector<int> lotResults;                      // +0x60
	cAggregationStatistics_00708700 *aggregation;              // +0x6c
};
bool PurposeMatchesZone_00708700(int purpose, int zone);           // 0x00695390
class cSC4TractDeveloper_00708700
{
public:
	bool IsAggregationLegal(cTract_00708700 *tract);
	int IsLotSuitable(cISC4Lot_00708700 *lot, bool useCache);  // 0x00707A60
	void UpdateBounds_00708700(cTract_00708700 *tract);                 // 0x00704630

	char pad_0x00[0x18];
	cISC4City *city;                                  // +0x18
	cISC4BuildingDevelopmentSimulator_00708700 *buildingDevelopmentSim;   // +0x1c
	cISC4LandValueSimulator *landValueSim;            // +0x20
	char pad_0x24[8];
	cISC4LotManager_00708700 *lotManager;                      // +0x2c
	char pad_0x30[8];
	cISC4TrafficSimulator_00708700 *trafficSim;                // +0x38
	cISC4ZoneManager_00708700 *zoneManager;                    // +0x3c
	char pad_0x40[0x6c - 0x40];
	bool anyWealth;                                   // +0x6c
	char pad_0x6d[0x80 - 0x6d];
	cISC4GrowthDeveloper *growthDeveloper;            // +0x80
	char pad_0x84[8];
	int stage;                                        // +0x8c
	char pad_0x90[8];
	int wealth;                                       // +0x98
	int purpose;                                      // +0x9c
	char pad_0xa0[0xf8 - 0xa0];
	int rejectedLandValue;                            // +0xf8
	char pad_0xfc[0x10c - 0xfc];
	std::map<cISC4Lot_00708700 *, int> lotResults;             // +0x10c
	char pad_0x118[0x170 - 0x118];
	cDeveloperStatistics_00708700 *statistics;                 // +0x170
};
// body of 0x00707A60, matched out of line with the same statements; GetZoneType returns an int here (0x00708C00 passes it on
// unextended), so the sign extension of its low byte shows the int8_t local
inline int cSC4TractDeveloper_00708700::IsLotSuitable(cISC4Lot_00708700 *lot, bool useCache)
{
	if (useCache)
	{
		std::map<cISC4Lot_00708700 *, int>::iterator cached = lotResults.find(lot);
		if (cached != lotResults.end())
			return (*cached).second;
	}
	int x, z;
	ConstructionProfile_00708700 profile;
	int result = 0x1b;
	lot->GetLocation(x, z);
	growthDeveloper->GetConstructionInfo(reinterpret_cast<cISC4BuildingDevelopmentSimulator::ConstructionProfile &>(profile));
	int8_t zone = zoneManager->GetZoneType(x, z);
	if (!PurposeMatchesZone_00708700(profile.purpose, zone))
		result = 6;
	if (result == 0x1b)
	{
		if (useCache && lot->IsInLivableState() && lot->GetDaysSinceLastStateChange() < 180)
			result = 0x13;
	}
	if (result == 0x1b)
	{
		if (profile.minLandValue || profile.maxLandValue)
		{
			int value = landValueSim->GetLandValue(x, z);
			if (value < profile.minLandValue || value > profile.maxLandValue)
			{
				rejectedLandValue = value;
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
		SC4Rect_00708700 bounds;
		lot->GetBoundingRect(bounds);
		int test = lotManager->vfn_0x50(bounds.left, bounds.top, bounds.Width(), bounds.Height(), 0, 0, 0);
		if (test != 8 && test != 7)
		{
			switch (test)
			{
			case 0: result = 0; break;
			case 1: result = 4; break;
			case 2: result = 6; break;
			case 3: result = 3; break;
			default: result = 0; break;
			}
		}
	}
	if (result == 0x1b && lot->HasCapacity())
	{
		uint32_t building = lot->GetBuildingType(false);
		if (building)
		{
			const BuildingClass_00708700 *type = buildingDevelopmentSim->vfn_0x9c(building);
			if (type->purpose == 5 || (type->purpose == 7 && purpose == 6))
				result = 0xf;
			else
			{
				if (useCache)
				{
					if (!anyWealth && wealth != type->wealth)
						result = 0x10;
					if (result == 0x1b)
					{
						if (wealth < type->wealth || (type->purpose != purpose && wealth <= type->wealth))
							result = 0x10;
					}
				}
				if (result == 0x1b)
				{
					if (lot->IsHistorical())
						result = 0x12;
				}
				if (result == 0x1b)
				{
					cISC4LotConfiguration_00708700 *configuration = lot->GetLotConfiguration();
					if (configuration)
					{
						uint8_t oldStage = configuration->GetGrowthStage();
						bool higher = type->wealth == wealth ? stage > oldStage : stage >= oldStage;
						if (!higher)
							result = 0x11;
					}
				}
			}
		}
		else
			result = 4;
	}
	if (result == 0x1b)
	{
		int lotPurpose = growthDeveloper->GetPurpose();
		bool accessible;
		if (lotPurpose != 1)
		{
			if (lotPurpose > 5 && lotPurpose <= 8)
				accessible = lot->HasOrganicRoadAccess(lotPurpose);
			else
				accessible = lot->HasRoadAccess();
		}
		else
			accessible = trafficSim->vfn_0x34()->vfn_0x1c(x, z);
		if (!accessible)
			result = 0x15;
	}
	if (useCache)
		lotResults[lot] = result;
	++statistics->lotResults[result];
	return result;
}
#pragma code_seg(".text$00708700")
bool cSC4TractDeveloper_00708700::IsAggregationLegal(cTract_00708700 *tract)
{
	int tractZone = 0;
	bool facesStreet = false;
	UpdateBounds_00708700(tract);
	if (tract->area.left >= 0 && tract->area.top >= 0 && tract->area.right < city->CellCountX() && tract->area.bottom < city->CellCountZ())
	{
		for (int x = tract->area.left; x <= tract->area.right; ++x)
		{
			for (int z = tract->area.top; z <= tract->area.bottom; ++z)
			{
				cISC4Lot_00708700 *lot = lotManager->GetLot(x, z, false);
				if (!lot)
					return false;
				int result = IsLotSuitable(lot, true);
				if (result == 0x1b)
				{
					if (lot->GetFacing() == tract->facing)
						facesStreet = true;
				}
				else if (result != 0x15)
					return false;
				if (!tractZone)
					tractZone = lot->GetZoneType();
				if (lot->GetZoneType() != tractZone)
				{
					++statistics->aggregation->mixedZones;
					return false;
				}
				tract->lots.insert(lot);
			}
		}
		if (!facesStreet)
		{
			++statistics->aggregation->noLotFacing;
			return false;
		}
		if (tract->lots.size() < 2)
		{
			++statistics->aggregation->wrongShape;
			return false;
		}
		for (LotSet_00708700::iterator it = tract->lots.begin(); it != tract->lots.end(); ++it)
		{
			SC4Rect_00708700 rect;
			(*it)->GetBoundingRect(rect);
			if (rect.top < tract->area.top || rect.bottom > tract->area.bottom || rect.left < tract->area.left || rect.right > tract->area.right)
			{
				++statistics->aggregation->wrongShape;
				return false;
			}
		}
		++statistics->aggregation->accepted;
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
