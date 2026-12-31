#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cISC4FireProtectionSimulator.h"
#include "cISC4Occupant.h"
#include "cISC4PoliceSimulator.h"
#include "cISC4PowerSimulator.h"
#include "cISC4ResidentialSimulator.h"

// a fraction kept as a float
struct SC4Percentage
{
	float value;
	SC4Percentage() : value(0) {}
	SC4Percentage(float newValue) : value(newValue) {}
};

struct cSC4FundingInfo_0077BC90
{
	cSC4FundingInfo_0077BC90();    // 0x00414210
	~cSC4FundingInfo_0077BC90();   // 0x00414250

	cRZString mName;
	uint8_t pad_0x14[0x18];
	SC4Percentage mStaffFunding;       // +0x2C
	SC4Percentage field_0x30;
	SC4Percentage mEquipmentFunding;   // +0x34
	uint8_t pad_0x38[8];
};

extern cISC4PoliceSimulator *DAT_00b43d98_0077BC90;
extern cISC4PowerSimulator *DAT_00b43da0_0077BC90;
extern cISC4FireProtectionSimulator *DAT_00b43d78_0077BC90;
extern cISC4ResidentialSimulator *DAT_00b43da4_0077BC90;

class cSC4SubBudgetWindow_0077BC90
{
public:
	bool SetOccupantFundingLevel(cIGZUnknown *occupant, bool setEquipment, float percent);

	uint8_t pad_0x000[0x134];
	uint32_t mBudgetGroup;   // +0x134
};

// Sets the funding of the selected building (percent, 0 to 100) in the
// simulator that belongs to the budget group shown in the window.
#pragma code_seg(".text$0077BC90")
bool cSC4SubBudgetWindow_0077BC90::SetOccupantFundingLevel(cIGZUnknown *occupant, bool setEquipment, float percent)
{
	cRZAutoRefCount<cISC4Occupant> building;
	if (!occupant->QueryInterface(0x26BB767E, building.AsPPVoid()))
		return false;

	switch (mBudgetGroup)
	{
	case 0xCA565486:
		if (!building)
			return false;
		{
			cSC4FundingInfo_0077BC90 info;
			if (DAT_00b43da4_0077BC90->GetHospitalQueryData(building, reinterpret_cast<void *>(&info)))
			{
				if (setEquipment)
					info.mEquipmentFunding = percent * 0.01f;
				else
					info.mStaffFunding = percent * 0.01f;
				DAT_00b43da4_0077BC90->SetOccupantFundingPercentages(building, info.mStaffFunding, info.mEquipmentFunding, false);
				return true;
			}
		}
		break;
	case 0x0A567BAA:
		if (!building)
			return false;
		if (setEquipment)
			return false;
		DAT_00b43d98_0077BC90->SetStationFunding(building, percent * 0.01f);
		return true;
	case 0xEA567BC3:
		if (!building)
			return false;
		if (setEquipment)
			return false;
		DAT_00b43d78_0077BC90->SetStationFunding(building, percent * 0.01f);
		return true;
	case 0xCA58E540:
		if (!building)
			return false;
		if (setEquipment)
			return false;
		DAT_00b43da0_0077BC90->SetPowerPlantFundingPercentage(building, percent * 0.01f);
		return true;
	case 0xEA5654B6:
		if (!building)
			return false;
		{
			cSC4FundingInfo_0077BC90 info;
			if (DAT_00b43da4_0077BC90->GetSchoolQueryData(building, reinterpret_cast<void *>(&info)))
			{
				if (setEquipment)
					info.mEquipmentFunding = percent * 0.01f;
				else
					info.mStaffFunding = percent * 0.01f;
				DAT_00b43da4_0077BC90->SetOccupantFundingPercentages(building, info.mStaffFunding, info.mEquipmentFunding, true);
				return true;
			}
		}
		break;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
