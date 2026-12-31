// Cell filter: does the cell belong to a lot whose building has a high growth stage (7 or more, in an industrial zone 2 or more)?
// The answer for the last cell is cached.
#include "cRZAutoRefCount.h"
#include "cISC4Lot.h"
#include "cISC4LotConfiguration.h"
#include "cISC4LotManager.h"

extern cISC4LotManager *gLotManager_004E3A10;

class cHighGrowthStageFilter
{
public:
	virtual void vfn_0x0();
	virtual void vfn_0x4();
	virtual void vfn_0x8();
	virtual void vfn_0xc();
	virtual void vfn_0x10();
	virtual bool Matches(int cellX, int cellZ);

	int lastX;
	int lastZ;
	bool lastResult;
};

#pragma code_seg(".text$004E3A10")
bool cHighGrowthStageFilter::Matches(int cellX, int cellZ)
{
	if (cellX == lastX && cellZ == lastZ)
		return lastResult;

	cISC4Lot *lot = gLotManager_004E3A10->GetLot(cellX, cellZ, false);
	if (lot)
	{
		cRZAutoRefCount<cISC4LotConfiguration> configuration(lot->GetLotConfiguration());
		if (!configuration)
		{
			lastX = cellX;
			lastZ = cellZ;
			lastResult = false;
			return false;
		}

		unsigned char stage = configuration->GetGrowthStage();
		int zoneType = lot->GetZoneType();
		// zone types 7 to 9 are the industrial ones
		if ((zoneType == 7 || zoneType == 8 || zoneType == 9) && stage >= 2)
		{
			lastX = cellX;
			lastZ = cellZ;
			lastResult = true;
			return true;
		}
		if (stage >= 7)
		{
			lastX = cellX;
			lastZ = cellZ;
			lastResult = true;
			return true;
		}
	}

	lastX = cellX;
	lastZ = cellZ;
	lastResult = false;
	return false;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
