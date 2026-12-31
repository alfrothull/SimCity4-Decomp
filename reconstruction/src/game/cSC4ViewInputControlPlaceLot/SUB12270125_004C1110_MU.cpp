#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cS3DVector3.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4LotDeveloper.h"

class cSLString_004C1110 : public cRZString
{
public:
	cSLString_004C1110();                                                // 0x00603000
	cSLString_004C1110(uint32_t group, uint32_t instance, bool load);    // 0x00603580
	virtual ~cSLString_004C1110();                                       // 0x00414250, the code of ~cRZString
	bool ConvertTokens_004C1110(bool param1, bool param2);               // 0x00602FB0
	uint32_t key[3];
};

struct tCellRect_004C1110
{
	int left, top, right, bottom;
	bool Contains(int x, int y) const { return x >= left && y >= top && x <= right && y <= bottom; }
};
class cISC4LotConfiguration_004C1110;
class cISC4LotConfigurationManager_004C1110
{
public:
	virtual void vfn_0x00_004C1110(); virtual void vfn_0x04_004C1110(); virtual void vfn_0x08_004C1110(); virtual void vfn_0x0C_004C1110();
	virtual void vfn_0x10_004C1110(); virtual void vfn_0x14_004C1110(); virtual void vfn_0x18_004C1110(); virtual void vfn_0x1C_004C1110();
	virtual cISC4LotConfiguration_004C1110 *GetLotConfiguration(uint32_t lotID);   // +0x20
};
// (names inferred: the simulator that prices the cells a lot would cover)
class cISC4LotManager_004C1110
{
public:
	virtual void vfn_0x00_004C1110(); virtual void vfn_0x04_004C1110(); virtual void vfn_0x08_004C1110(); virtual void vfn_0x0C_004C1110();
	virtual void vfn_0x10_004C1110(); virtual void vfn_0x14_004C1110(); virtual void vfn_0x18_004C1110(); virtual void vfn_0x1C_004C1110();
	virtual void vfn_0x20_004C1110(); virtual void vfn_0x24_004C1110(); virtual void vfn_0x28_004C1110(); virtual void vfn_0x2C_004C1110();
	virtual void vfn_0x30_004C1110(); virtual void vfn_0x34_004C1110(); virtual void vfn_0x38_004C1110(); virtual void vfn_0x3C_004C1110();
	virtual void vfn_0x40_004C1110(); virtual void vfn_0x44_004C1110(); virtual void vfn_0x48_004C1110(); virtual void vfn_0x4C_004C1110();
	virtual void vfn_0x50_004C1110();
	virtual int CanCreatePloppedLot(tCellRect_004C1110 cells, int orientation, cISC4LotConfiguration_004C1110 *configuration);   // +0x54
};
extern cISC4BuildingDevelopmentSimulator *gpBuildingDevelopmentSimulator_004C1110;   // 0x00B43D68
extern cISC4LotManager_004C1110 *gpLotManager_004C1110;       // 0x00B43D08

// member names and offsets as in PlaceLot (0x004C1740)
class cSC4ViewInputControlPlaceLot_004C1110
{
public:
	bool CanPlaceLot(const cS3DVector3 &position, int orientation, tCellRect_004C1110 &cells, bool &covered, int64_t &cost, int &reason, cRZString &message);
private:
	bool GetLotCenterAndCellCoverage_004C1110(int orientation, float x, float z, float *centerX, float *centerZ, tCellRect_004C1110 &cells);   // 0x004BE750
	bool CanDemolishLot_004C1110(cISC4LotConfiguration_004C1110 *configuration, const cS3DVector3 &position, int orientation, const tCellRect_004C1110 &cells, int64_t &cost);   // 0x004BEAB0

	char pad_0x00[0x30];
	uint32_t mLotID;                                      // +0x30
	char pad_0x34[0x18];
	cISC4LotConfigurationManager_004C1110 *mpLotConfigurations;    // +0x4C
	char pad_0x50[0x28];
	tCellRect_004C1110 mHoverCells;                                // +0x78
	char pad_0x88[0xA0];
	int64_t mLotCost;                                     // +0x128
};
#pragma code_seg(".text$004C1110")
bool cSC4ViewInputControlPlaceLot_004C1110::CanPlaceLot(const cS3DVector3 &position, int orientation, tCellRect_004C1110 &cells, bool &covered, int64_t &cost, int &reason, cRZString &message)
{
	bool canPlace = false;
	cells.left = -1;
	cells.top = -1;
	cells.right = -1;
	cells.bottom = -1;
	covered = false;
	cost = 0;
	reason = 0;
	message.clear();
	cISC4LotConfiguration_004C1110 *configuration = mpLotConfigurations->GetLotConfiguration(mLotID);
	if (configuration)
	{
		int cellX;
		int cellZ;
		{
			cS3DVector3 center;   // (shares its slot with demolitionCost below, so it ends here)
			center.x = position.x;
			center.z = position.z;
			covered = GetLotCenterAndCellCoverage_004C1110(orientation, center.x, center.z, &center.x, &center.z, cells);
			if (covered)
			{
				cellZ = (int)center.z;
				cellX = (int)center.x;
			}
		}
		if (covered && !mHoverCells.Contains(cellX, cellZ))
		{
			cISC4BuildingDevelopmentSimulator *simulators = gpBuildingDevelopmentSimulator_004C1110;
			cost = mLotCost != 0 ? simulators->GetLotDeveloper()->GetLotDevelopmentCost(reinterpret_cast<const SC4Rect<int32_t> &>(cells)) + mLotCost : 0;
			cISC4LotManager_004C1110 *lotManager = gpLotManager_004C1110;
			reason = lotManager->CanCreatePloppedLot(cells, orientation, configuration);
			if (reason == 8)
			{
				int64_t demolitionCost;
				if (CanDemolishLot_004C1110(configuration, position, orientation, cells, demolitionCost))
				{
					cost += demolitionCost;
					canPlace = true;
				}
				else
					message = cSLString_004C1110(0x0A419226, 0x6A711969, true);
			}
			else
			{
				uint32_t instance = 0;
				switch (reason)
				{
				case 0: instance = 0xCA711914; break;
				case 2: instance = 0xAA711938; break;
				case 3: instance = 0x6A71193F; break;
				case 7: instance = 0x6A711944; break;
				case 1: instance = 0xAA71194E; break;
				case 5: instance = 0x6A711955; break;
				case 6: instance = 0xAA71195C; break;
				case 4: instance = 0xCABC118F; break;
				}
				if (instance)
					message = cSLString_004C1110(0x0A419226, instance, true);
			}
		}
	}
	return canPlace;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
