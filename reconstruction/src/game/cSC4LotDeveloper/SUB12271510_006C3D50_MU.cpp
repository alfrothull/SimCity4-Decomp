#include "cIGZVariant.h"
#include "cISC4Lot.h"
#include "cISCPropertyHolder.h"

class cISCProperty
{
public:
	virtual void vfn_0x0_006C3D50(); virtual void vfn_0x4_006C3D50(); virtual void vfn_0x8_006C3D50(); virtual void vfn_0xc_006C3D50(); virtual void vfn_0x10_006C3D50();
	virtual cIGZVariant *GetPropertyValue();   // +0x14
};

struct SC4BuildingInfo_006C3D50
{
	int purpose;
	int wealth;
};

class cISC4BuildingDevelopmentSimulator_006C3D50
{
public:
	virtual void vfn_0x0_006C3D50(); virtual void vfn_0x4_006C3D50(); virtual void vfn_0x8_006C3D50(); virtual void vfn_0xc_006C3D50(); virtual void vfn_0x10_006C3D50(); virtual void vfn_0x14_006C3D50();
	virtual void vfn_0x18_006C3D50(); virtual void vfn_0x1c_006C3D50(); virtual void vfn_0x20_006C3D50(); virtual void vfn_0x24_006C3D50(); virtual void vfn_0x28_006C3D50(); virtual void vfn_0x2c_006C3D50();
	virtual void vfn_0x30_006C3D50(); virtual void vfn_0x34_006C3D50(); virtual void vfn_0x38_006C3D50(); virtual void vfn_0x3c_006C3D50(); virtual void vfn_0x40_006C3D50(); virtual void vfn_0x44_006C3D50();
	virtual void vfn_0x48_006C3D50(); virtual void vfn_0x4c_006C3D50(); virtual void vfn_0x50_006C3D50(); virtual void vfn_0x54_006C3D50(); virtual void vfn_0x58_006C3D50(); virtual void vfn_0x5c_006C3D50();
	virtual void vfn_0x60_006C3D50(); virtual void vfn_0x64_006C3D50(); virtual void vfn_0x68_006C3D50(); virtual void vfn_0x6c_006C3D50(); virtual void vfn_0x70_006C3D50(); virtual void vfn_0x74_006C3D50();
	virtual void vfn_0x78_006C3D50();
	virtual int GetWealthType(int developerType);   // +0x7c
	virtual void vfn_0x80_006C3D50(); virtual void vfn_0x84_006C3D50(); virtual void vfn_0x88_006C3D50(); virtual void vfn_0x8c_006C3D50(); virtual void vfn_0x90_006C3D50(); virtual void vfn_0x94_006C3D50();
	virtual void vfn_0x98_006C3D50();
	virtual SC4BuildingInfo_006C3D50 *GetBuildingProfile(int buildingType);   // +0x9c
};

class cSC4LotDeveloper_006C3D50
{
public:
	void ReoccupyBuilding(cISC4Lot *lot, int developerType);

	char pad_0x00[0x18];
	cISC4BuildingDevelopmentSimulator_006C3D50 *buildingDevelopmentSimulator;   // +0x18
};

#pragma code_seg(".text$006C3D50")
void cSC4LotDeveloper_006C3D50::ReoccupyBuilding(cISC4Lot *lot, int developerType)
{
	int buildingType = lot->GetBuildingType(false);
	SC4BuildingInfo_006C3D50 *info = buildingDevelopmentSimulator->GetBuildingProfile(buildingType);
	int wealth = buildingDevelopmentSimulator->GetWealthType(developerType);
	int wealthDrop = info->wealth - wealth;

	int condition;
	cISCProperty *property = lot->AsPropertyHolder()->GetProperty(0xe999b11f);
	if (property && property->GetPropertyValue()->AsUint32() != 0)
		condition = 1;
	else
		condition = 0;

	switch (wealthDrop)
	{
	case 1:
		condition = 2;
		break;
	case 2:
		condition = 3;
		break;
	}

	lot->SetState(3, wealth, 0);
	lot->SetCondition(condition);
	unsigned short capacity = lot->GetAvailableCapacity(developerType, false);
	lot->SetPopulation(developerType, capacity);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
