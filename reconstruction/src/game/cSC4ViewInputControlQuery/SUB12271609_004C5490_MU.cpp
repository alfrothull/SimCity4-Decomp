#include "cS3DVector3.h"
#include "cISC4AuraSimulator.h"
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"

// cSC4ViewInputControlQuery_004C5490::GetMayorRatingPercent: average mayor rating of the lot under an occupant, as a percentage.
// plain cells: the frame holds two 8-byte locals (+0x08 and +0x10) beside the rectangle
struct SC4Cell_004C5490 { int x, z; };
struct SC4CellBounds_004C5490 { int firstX, firstZ, lastX, lastZ; };   // inclusive

extern cISC4City *gCity_004C5490;
extern cISC4LotManager *gLotManager_004C5490;
extern cISC4AuraSimulator *gAuraSimulator_004C5490;

class cSC4ViewInputControlQuery_004C5490 { public: static float GetMayorRatingPercent(cISC4Occupant *occupant); };

#pragma code_seg(".text$004C5490")
float cSC4ViewInputControlQuery_004C5490::GetMayorRatingPercent(cISC4Occupant *occupant)
{
	float percent = 0;
	cS3DVector3 position;
	int cellX, cellZ;
	occupant->GetPosition(&position);
	gCity_004C5490->PositionToCell(position.x, position.z, cellX, cellZ);
	cISC4Lot *lot = gLotManager_004C5490->GetLot(cellX, cellZ, false);
	if (lot)
	{
		SC4CellBounds_004C5490 bounds;
		lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(bounds));
		SC4Cell_004C5490 first = { bounds.firstX, bounds.firstZ };
		SC4Cell_004C5490 last = { bounds.lastX, bounds.lastZ };
		unsigned int sum = 0, count = 0;
		for (int x = first.x; x <= last.x; ++x)
		{
			for (int z = first.z; z <= last.z; ++z)
			{
				sum += gAuraSimulator_004C5490->GetAuraValue(x, z) + 128;
				++count;
			}
		}
		percent = (float)sum / (float)count * (100.0f / 255.0f);
	}
	return percent;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
