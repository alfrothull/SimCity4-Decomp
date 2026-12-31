// Cell filter: does the cell belong to a lot whose building has a low growth stage (0 to 2)?
// The answer for the last cell is cached.
#include "cRZAutoRefCount.h"
#include "cISC4Lot.h"
#include "cISC4LotConfiguration.h"
#include "cISC4LotManager.h"

extern cISC4LotManager *gLotManager_004E3840;

class cLowGrowthStageFilter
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

#pragma code_seg(".text$004E3840")
bool cLowGrowthStageFilter::Matches(int cellX, int cellZ)
{
	if (cellX == lastX && cellZ == lastZ)
		return lastResult;

	cISC4Lot *lot = gLotManager_004E3840->GetLot(cellX, cellZ, false);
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
		// zone types 7 to 9 are the industrial ones; the second test covers this case too
		// codegen-only: `stage < 1`, not `stage == 0`; known only from the bytes
		if ((zoneType == 7 || zoneType == 8 || zoneType == 9) && stage < 1)
		{
			lastX = cellX;
			lastZ = cellZ;
			lastResult = true;
			return true;
		}
		if (stage < 3)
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
