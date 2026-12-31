#include "cISC4Occupant.h"
#include "gzcom.h"
#include "cS3DVector3.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4Lot.h"

struct cCellRect_006C5210
{
	int left, top, right, bottom;
};

class cISC4Occupant;

class cISC4BuildingDevelopmentSimulator_006C5210
{
public:
	virtual void vfn_0x00_006C5210();
	virtual void vfn_0x04_006C5210();
	virtual void vfn_0x08_006C5210();
	virtual void vfn_0x0C_006C5210();
	virtual void vfn_0x10_006C5210();
	virtual void vfn_0x14_006C5210();
	virtual void vfn_0x18_006C5210();
	virtual cISC4BuildingOccupant *CreateBuilding(uint32_t buildingType, const cS3DVector3 &position, int orientation);
};

class cSC4LotDeveloper_006C5210
{
public:
	virtual void vfn_0x00_006C5210();
	virtual void vfn_0x04_006C5210();
	virtual void vfn_0x08_006C5210();
	virtual void vfn_0x0C_006C5210();
	virtual void vfn_0x10_006C5210();
	virtual void vfn_0x14_006C5210();
	virtual void vfn_0x18_006C5210();
	virtual void vfn_0x1C_006C5210();
	virtual void vfn_0x20_006C5210();
	virtual void vfn_0x24_006C5210();
	virtual void ChangeBuilding(cISC4Lot *lot, uint32_t buildingType);
	virtual void vfn_0x2C_006C5210();
	virtual void vfn_0x30_006C5210();
	virtual void vfn_0x34_006C5210();
	virtual void vfn_0x38();
	virtual void vfn_0x3C_006C5210();
	virtual void vfn_0x40_006C5210();
	virtual void vfn_0x44_006C5210();
	virtual void vfn_0x48_006C5210();
	virtual void vfn_0x4C_006C5210();
	virtual void vfn_0x50_006C5210();
	virtual int AttemptAreaLevelling_006C5210(const cCellRect_006C5210 &cells, float maxSlope, int mode, uint8_t slopeMode, int maxCost, cISC4Lot *lot);
	virtual void GetOccupantCellCoverage_006C5210(cISC4Occupant *occupant, cCellRect_006C5210 &cells);
	virtual void vfn_0x5C_006C5210();
	virtual void vfn_0x60_006C5210();
	virtual void vfn_0x64_006C5210();
	virtual void vfn_0x68_006C5210();
	virtual void vfn_0x6C_006C5210();
	virtual void vfn_0x70_006C5210();
	virtual void vfn_0x74_006C5210();
	virtual void vfn_0x78_006C5210();
	virtual float GetOccupantSlope_006C5210(cISC4Occupant *occupant, uint8_t slopeMode);
	virtual void vfn_0x80_006C5210();
	virtual void vfn_0x84_006C5210();
	virtual void vfn_0x88_006C5210();
	virtual void vfn_0x8C_006C5210();
	virtual void vfn_0x90_006C5210();
	virtual void vfn_0x94_006C5210();
	virtual void vfn_0x98_006C5210();
	virtual void vfn_0x9C_006C5210();
	virtual void GetPositionForBuilding_006C5210(cISC4Lot *lot, cS3DVector3 &position, int &orientation);
	virtual void vfn_0xA4_006C5210();
	virtual void vfn_0xA8_006C5210();
	virtual void vfn_0xAC_006C5210();
	virtual void vfn_0xB0_006C5210();
	virtual void vfn_0xB4_006C5210();
	virtual void vfn_0xB8_006C5210();
	virtual void vfn_0xBC_006C5210();
	virtual void vfn_0xC0_006C5210();
	virtual void vfn_0xC4_006C5210();
	virtual void vfn_0xC8_006C5210();
	virtual void vfn_0xCC_006C5210();
	virtual void vfn_0xD0_006C5210();
	virtual void vfn_0xD4_006C5210();
	virtual void vfn_0xD8_006C5210();
	virtual void vfn_0xDC_006C5210();
	virtual void vfn_0xE0_006C5210();
	virtual void vfn_0xE4_006C5210();
	virtual void AddBuildingFoundation_006C5210(cISC4BuildingOccupant *building, cISC4BuildingOccupant *oldBuilding);
	virtual void vfn_0xEC_006C5210();
	virtual void vfn_0xF0_006C5210();
	virtual void vfn_0xF4_006C5210();
	virtual void vfn_0xF8_006C5210();
	virtual void vfn_0xFC_006C5210();
	virtual void vfn_0x100_006C5210();
	virtual void vfn_0x104_006C5210();

	void ClearLotBuildings_006C5210(cISC4Lot *lot, int state, bool removeFoundation, int flags);  // 0x006C3C50

private:
	uint8_t pad_0x04[0x14];
	cISC4BuildingDevelopmentSimulator_006C5210 *mBuildingDevelopment;  // +0x18
	uint8_t pad_0x1C[0xB8];
	float mMaxBuildingSlope;                                  // +0xD4
	uint8_t pad_0xD8[0x10];
	int mMaxLevellingCost;                                    // +0xE8
};

#pragma code_seg(".text$006C5210")
void cSC4LotDeveloper_006C5210::ChangeBuilding(cISC4Lot *lot, uint32_t buildingType)
{
	cISC4BuildingOccupant *oldBuilding = reinterpret_cast<cISC4BuildingOccupant *>(lot->GetLotConfiguration());
	if (!oldBuilding)
		return;

	ClearLotBuildings_006C5210(lot, 1, true, 0);
	int orientation = 0;
	cS3DVector3 position;
	GetPositionForBuilding_006C5210(lot, position, orientation);
	cISC4BuildingOccupant *building = mBuildingDevelopment->CreateBuilding(buildingType, position, orientation);
	if (building)
	{
		bool noLevelling = (lot->GetFlags() & 3) != 0;
		uint8_t slopeMode = oldBuilding->GetOrientation();
		if (!noLevelling)
		{
			float slope = GetOccupantSlope_006C5210(building->AsOccupant(), slopeMode);
			if (slope > mMaxBuildingSlope)
			{
				cCellRect_006C5210 cells;
				GetOccupantCellCoverage_006C5210(building->AsOccupant(), cells);
				if (AttemptAreaLevelling_006C5210(cells, mMaxBuildingSlope, 1, slopeMode, mMaxLevellingCost, lot))
					slope = GetOccupantSlope_006C5210(building->AsOccupant(), slopeMode);
				if (slope > mMaxBuildingSlope)
					AddBuildingFoundation_006C5210(building, oldBuilding);
			}
		}
	}
	lot->SetState(3, 0, 0);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
