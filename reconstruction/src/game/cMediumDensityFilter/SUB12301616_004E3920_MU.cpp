// Cell filter: is there a lot of a medium growth stage on the cell?
// The answer for the last cell is cached.
#include "cRZAutoRefCount.h"
#include "cISC4Lot.h"
#include "cISC4LotConfiguration.h"
#include "cISC4LotManager.h"

extern cISC4LotManager *gLotManager_004E3920;

class cMediumGrowthStageFilter_004E3920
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

#pragma code_seg(".text$004E3920")
bool cMediumGrowthStageFilter_004E3920::Matches(int cellX, int cellZ)
{
	if (cellX == lastX && cellZ == lastZ)
		return lastResult;

	cISC4Lot *lot = gLotManager_004E3920->GetLot(cellX, cellZ, 0);
	if (lot)
	{
		cRZAutoRefCount<cISC4LotConfiguration> configuration(lot->GetLotConfiguration());
		// an exit of its own, as in the matched filter for the high growth stage (0x004E3A10)
		if (!configuration)
		{
			lastX = cellX;
			lastZ = cellZ;
			lastResult = false;
			return false;
		}

		unsigned char stage = configuration->GetGrowthStage();
		int zoneType = lot->GetZoneType();
		// zone types 7 to 9 are the industrial ones: there stage 1 is the medium one too
		if ((zoneType == 7 || zoneType == 8 || zoneType == 9) && stage >= 1 && stage < 2)
		{
			lastX = cellX;
			lastZ = cellZ;
			lastResult = true;
			return true;
		}
		if (stage >= 3 && stage < 7)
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
