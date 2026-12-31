//@@block 00707A60
#include <vector>
#include <map>
#include "cISC4Lot.h"
#include "cISC4LotConfiguration.h"

struct tZoneInfo_00707A60
{
	int zoneType;
	int i0x04, i0x08, i0x0c;
	uint8_t minimumLevel, maximumLevel;               // +0x10
	char pad_0x12[0x12];
};
struct tCellRect_00707A60
{
	int left, top, right, bottom;
	int Width() const { return right - left + 1; }
	int Height() const { return bottom - top + 1; }
};
struct cISC4ZoneDeveloper_00707A60
{
	virtual void vfn_0x00_00707A60(); virtual void vfn_0x04_00707A60(); virtual void vfn_0x08_00707A60(); virtual void vfn_0x0c_00707A60(); virtual void vfn_0x10_00707A60();
	virtual void vfn_0x14_00707A60(); virtual void vfn_0x18_00707A60();
	virtual int GetZoneType();                        // +0x1c
	virtual void vfn_0x20_00707A60();
	virtual void GetZoneInfo(tZoneInfo_00707A60 *out);         // +0x24
};
struct cISC4ZoneManager_00707A60
{
	virtual void vfn_0x00_00707A60(); virtual void vfn_0x04_00707A60(); virtual void vfn_0x08_00707A60(); virtual void vfn_0x0c_00707A60(); virtual void vfn_0x10_00707A60();
	virtual void vfn_0x14_00707A60(); virtual void vfn_0x18_00707A60(); virtual void vfn_0x1c(); virtual void vfn_0x20_00707A60(); virtual void vfn_0x24_00707A60();
	virtual void vfn_0x28_00707A60(); virtual void vfn_0x2c_00707A60();
	virtual char GetZoneType(int x, int z);           // +0x30
};
struct cISC4LevelMap_00707A60
{
	virtual void vfn_0x00_00707A60(); virtual void vfn_0x04_00707A60(); virtual void vfn_0x08_00707A60(); virtual void vfn_0x0c_00707A60(); virtual void vfn_0x10_00707A60();
	virtual void vfn_0x14_00707A60();
	virtual uint8_t GetValue(int x, int z);           // +0x18
};
struct cISC4LotPlacement_0x2c_00707A60
{
	virtual void vfn_0x00_00707A60(); virtual void vfn_0x04_00707A60(); virtual void vfn_0x08_00707A60(); virtual void vfn_0x0c_00707A60(); virtual void vfn_0x10_00707A60();
	virtual void vfn_0x14_00707A60(); virtual void vfn_0x18_00707A60(); virtual void vfn_0x1c(); virtual void vfn_0x20_00707A60(); virtual void vfn_0x24_00707A60();
	virtual void vfn_0x28_00707A60(); virtual void vfn_0x2c_00707A60(); virtual void vfn_0x30_00707A60(); virtual void vfn_0x34_00707A60(); virtual void vfn_0x38_00707A60();
	virtual void vfn_0x3c_00707A60(); virtual void vfn_0x40_00707A60(); virtual void vfn_0x44_00707A60(); virtual void vfn_0x48_00707A60(); virtual void vfn_0x4c_00707A60();
	virtual int vfn_0x50(int left, int top, int width, int height, int a, int b, int c);   // +0x50
};
struct tBuildingInfo_00707A60 { int purpose; int wealth; };
struct cISC4BuildingManager_00707A60
{
	virtual void vfn_0x00_00707A60(); virtual void vfn_0x04_00707A60(); virtual void vfn_0x08_00707A60(); virtual void vfn_0x0c_00707A60(); virtual void vfn_0x10_00707A60();
	virtual void vfn_0x14_00707A60(); virtual void vfn_0x18_00707A60(); virtual void vfn_0x1c(); virtual void vfn_0x20_00707A60(); virtual void vfn_0x24_00707A60();
	virtual void vfn_0x28_00707A60(); virtual void vfn_0x2c_00707A60(); virtual void vfn_0x30_00707A60(); virtual void vfn_0x34_00707A60(); virtual void vfn_0x38_00707A60();
	virtual void vfn_0x3c_00707A60(); virtual void vfn_0x40_00707A60(); virtual void vfn_0x44_00707A60(); virtual void vfn_0x48_00707A60(); virtual void vfn_0x4c_00707A60();
	virtual void vfn_0x50(); virtual void vfn_0x54_00707A60(); virtual void vfn_0x58_00707A60(); virtual void vfn_0x5c_00707A60(); virtual void vfn_0x60_00707A60();
	virtual void vfn_0x64_00707A60(); virtual void vfn_0x68_00707A60(); virtual void vfn_0x6c_00707A60(); virtual void vfn_0x70(); virtual void vfn_0x74();
	virtual void vfn_0x78_00707A60(); virtual void vfn_0x7c_00707A60(); virtual void vfn_0x80_00707A60(); virtual void vfn_0x84(); virtual void vfn_0x88_00707A60();
	virtual void vfn_0x8c_00707A60(); virtual void vfn_0x90_00707A60(); virtual void vfn_0x94(); virtual void vfn_0x98();
	virtual const tBuildingInfo_00707A60 *GetBuildingInfo(int buildingType);   // +0x9c
};
struct cISC4CellFilter_00707A60
{
	virtual void vfn_0x00_00707A60(); virtual void vfn_0x04_00707A60(); virtual void vfn_0x08_00707A60(); virtual void vfn_0x0c_00707A60(); virtual void vfn_0x10_00707A60();
	virtual void vfn_0x14_00707A60(); virtual void vfn_0x18_00707A60();
	virtual bool vfn_0x1c(int x, int z);
};
struct cISC4FilterProvider_00707A60
{
	virtual void vfn_0x00_00707A60(); virtual void vfn_0x04_00707A60(); virtual void vfn_0x08_00707A60(); virtual void vfn_0x0c_00707A60(); virtual void vfn_0x10_00707A60();
	virtual void vfn_0x14_00707A60(); virtual void vfn_0x18_00707A60(); virtual void vfn_0x1c(); virtual void vfn_0x20_00707A60(); virtual void vfn_0x24_00707A60();
	virtual void vfn_0x28_00707A60(); virtual void vfn_0x2c_00707A60(); virtual void vfn_0x30_00707A60();
	virtual cISC4CellFilter_00707A60 *GetFilter();             // +0x34
};
struct tDeveloperStatistics_00707A60
{
	char pad_0x00[0x60];
	std::vector<int> resultCounts;                    // +0x60
};
bool ZoneTypesMatch_00707A60(int first, int second);           // 0x695390

struct cSC4TractDeveloper_00707A60
{
	char pad_0x00[0x1c];
	cISC4BuildingManager_00707A60 *buildingManager;            // +0x1c
	cISC4LevelMap_00707A60 *levelMap;                          // +0x20
	char pad_0x24[8];
	cISC4LotPlacement_0x2c_00707A60 *lotPlacement;                  // +0x2c
	char pad_0x30[8];
	cISC4FilterProvider_00707A60 *filterProvider;              // +0x38
	cISC4ZoneManager_00707A60 *zoneManager;                    // +0x3c
	char pad_0x40[0x2c];
	bool b0x6c;
	char pad_0x6d[0x13];
	cISC4ZoneDeveloper_00707A60 *zoneDeveloper;                // +0x80
	char pad_0x84[8];
	int i0x8c;
	char pad_0x90[8];
	int wealth;                                       // +0x98
	int purpose;                                      // +0x9c
	char pad_0xa0[0x58];
	int rejectedLevel;                                // +0xf8
	char pad_0xfc[0x10];
	std::map<cISC4Lot *, int> lotResults;             // +0x10c
	char pad_0x118[0x170 - 0x118];
	tDeveloperStatistics_00707A60 *statistics;                 // +0x170

	int IsLotSuitable(cISC4Lot *lot, bool useCache);
};

#pragma code_seg(".text$00707A60")
int cSC4TractDeveloper_00707A60::IsLotSuitable(cISC4Lot *lot, bool useCache)
{
	if (useCache)
	{
		std::map<cISC4Lot *, int>::iterator cached = lotResults.find(lot);
		if (cached != lotResults.end())
			return (*cached).second;
	}
	int x, z;
	tZoneInfo_00707A60 info;
	int result = 0x1b;
	lot->GetLocation(x, z);
	zoneDeveloper->GetZoneInfo(&info);
	if (!ZoneTypesMatch_00707A60(info.zoneType, zoneManager->GetZoneType(x, z)))
		result = 6;
	if (result == 0x1b)
	{
		if (useCache && lot->IsInLivableState() && lot->GetDaysSinceLastStateChange() < 180)
			result = 0x13;
	}
	if (result == 0x1b)
	{
		if (info.minimumLevel || info.maximumLevel)
		{
			int value = levelMap->GetValue(x, z);
			if (value < info.minimumLevel || value > info.maximumLevel)
			{
				rejectedLevel = value;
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
		tCellRect_00707A60 bounds;
		lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(bounds));
		int test = lotPlacement->vfn_0x50(bounds.left, bounds.top, bounds.Width(), bounds.Height(), 0, 0, 0);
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
		int building = lot->GetBuildingType(0);
		if (building)
		{
			const tBuildingInfo_00707A60 *type = buildingManager->GetBuildingInfo(building);
			if (type->purpose == 5 || (type->purpose == 7 && purpose == 6))
				result = 0xf;
			else
			{
				if (useCache)
				{
					if (!b0x6c && wealth != type->wealth)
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
					cISC4LotConfiguration *occupant = lot->GetLotConfiguration();
					if (occupant)
					{
						unsigned char oldStage = occupant->GetGrowthStage();
						bool higher = type->wealth == wealth ? i0x8c > oldStage : i0x8c >= oldStage;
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
		int kind = zoneDeveloper->GetZoneType();
		bool served;
		if (kind != 1)
		{
			if (kind > 5 && kind <= 8)
				served = lot->HasOrganicRoadAccess(kind);
			else
			served = lot->HasRoadAccess();
		}
		else
		served = filterProvider->GetFilter()->vfn_0x1c(x, z);
		if (!served)
			result = 0x15;

	}
	if (useCache)
		lotResults[lot] = result;
	++statistics->resultCounts[result];
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
