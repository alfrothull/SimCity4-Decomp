// cSC4ResidentialSimulator_006F9DD0::GetHealthSystemRating: patients treated per resident, clamped to the maximum rating.
#include <list>
#include <vector>
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"

class cISC4Occupant_006F9DD0;
struct SC4Percentage_006F9DD0 { float v; SC4Percentage_006F9DD0() : v(0) {} SC4Percentage_006F9DD0(float value) : v(value) {} };
extern SC4Percentage_006F9DD0 DAT_00b4af90_006F9DD0;   // lowest rating
extern SC4Percentage_006F9DD0 DAT_00b0d440_006F9DD0;   // highest rating (1.0)

struct sBuildingQueryData_006F9DD0         // filled by the two query virtuals (0x6F91C0, 0x6F7E80)
{
	cRZString name;
	uint32_t capacity;               // +0x14
	uint32_t patients;               // +0x18
	uint32_t field_0x1c;
	uint32_t field_0x20;
	uint32_t field_0x24;
	SC4Percentage_006F9DD0 rating;            // +0x28
	SC4Percentage_006F9DD0 firstFactor;       // +0x2c (0x6F91C0 and 0x6F7E80 store the 100% rating here and at +0x34)
	int firstValue;                  // +0x30
	SC4Percentage_006F9DD0 secondFactor;      // +0x34
	int secondValue;                 // +0x38
	int field_0x3c;
};
typedef std::list<cISC4Occupant_006F9DD0 *> tOccupantList_006F9DD0;

class cSC4ResidentialSimulator_006F9DD0
{
public:
	virtual void vfn_0x00_006F9DD0(); virtual void vfn_0x04_006F9DD0(); virtual void vfn_0x08_006F9DD0(); virtual void vfn_0x0c_006F9DD0();
	virtual void vfn_0x10_006F9DD0(); virtual void vfn_0x14_006F9DD0(); virtual void vfn_0x18_006F9DD0(); virtual void vfn_0x1c_006F9DD0();
	virtual void vfn_0x20_006F9DD0(); virtual void vfn_0x24_006F9DD0(); virtual void vfn_0x28_006F9DD0(); virtual void vfn_0x2c_006F9DD0();
	virtual SC4Percentage_006F9DD0 GetSchoolSystemRating_006F9DD0();
	virtual SC4Percentage_006F9DD0 GetHealthSystemRating();
	virtual void vfn_0x38_006F9DD0(); virtual void vfn_0x3c_006F9DD0();
	virtual int GetPopulation_006F9DD0();
	virtual void vfn_0x44_006F9DD0(); virtual void vfn_0x48_006F9DD0(); virtual void vfn_0x4c_006F9DD0(); virtual void vfn_0x50_006F9DD0();
	virtual void vfn_0x54_006F9DD0(); virtual void vfn_0x58_006F9DD0(); virtual void vfn_0x5c_006F9DD0(); virtual void vfn_0x60_006F9DD0();
	virtual void vfn_0x64_006F9DD0();
	virtual void GetSchoolQueryData_006F9DD0(cISC4Occupant_006F9DD0 *occupant, sBuildingQueryData_006F9DD0 &data);
	virtual void GetHospitalQueryData_006F9DD0(cISC4Occupant_006F9DD0 *occupant, sBuildingQueryData_006F9DD0 &data);

	char pad_0x04[0x1a4];
	std::vector<tOccupantList_006F9DD0> schools;     // +0x1a8
	std::vector<tOccupantList_006F9DD0> hospitals;   // +0x1b4
};

#pragma code_seg(".text$006F9DD0")
SC4Percentage_006F9DD0 cSC4ResidentialSimulator_006F9DD0::GetHealthSystemRating()
{
	uint32_t patients = 0;
	sBuildingQueryData_006F9DD0 data;
	for (uint32_t i = 0; i < hospitals.size(); ++i)
	{
		for (tOccupantList_006F9DD0::iterator it = hospitals[i].begin(), last = hospitals[i].end(); it != last; ++it)
		{
			GetHospitalQueryData_006F9DD0(*it, data);
			patients += data.patients;
		}
	}
	SC4Percentage_006F9DD0 rating;
	if (patients != 0)
	{
		if (GetPopulation_006F9DD0() != 0)
			rating = SC4Percentage_006F9DD0((float)patients / (float)GetPopulation_006F9DD0());
		else
			rating = DAT_00b0d440_006F9DD0;
	}
	else
		rating = DAT_00b4af90_006F9DD0;
	if (rating.v > DAT_00b0d440_006F9DD0.v)
		rating = DAT_00b0d440_006F9DD0;
	return rating;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
