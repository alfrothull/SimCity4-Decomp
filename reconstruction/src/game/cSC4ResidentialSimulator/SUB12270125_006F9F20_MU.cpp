// cSC4ResidentialSimulator_006F9F20::GetSchoolSystemRating: students per resident, clamped to the maximum rating.
#include <list>
#include <vector>
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"

class cISC4Occupant_006F9F20;
struct SC4Percentage_006F9F20 { float v; SC4Percentage_006F9F20() : v(0) {} SC4Percentage_006F9F20(float value) : v(value) {} };
extern SC4Percentage_006F9F20 DAT_00b4af90_006F9F20;   // lowest rating
extern SC4Percentage_006F9F20 DAT_00b0d440_006F9F20;   // highest rating (1.0)

struct sBuildingQueryData_006F9F20         // filled by the two query virtuals (0x6F91C0, 0x6F7E80)
{
	cRZString name;
	uint32_t capacity;               // +0x14
	uint32_t students;               // +0x18
	uint32_t field_0x1c;
	uint32_t field_0x20;
	uint32_t field_0x24;
	SC4Percentage_006F9F20 rating;            // +0x28
	SC4Percentage_006F9F20 firstFactor;       // +0x2c (0x6F91C0 and 0x6F7E80 store the 100% rating here and at +0x34)
	int firstValue;                  // +0x30
	SC4Percentage_006F9F20 secondFactor;      // +0x34
	int secondValue;                 // +0x38
	int field_0x3c;
};
typedef std::list<cISC4Occupant_006F9F20 *> tOccupantList_006F9F20;

class cSC4ResidentialSimulator_006F9F20
{
public:
	virtual void vfn_0x00_006F9F20(); virtual void vfn_0x04_006F9F20(); virtual void vfn_0x08_006F9F20(); virtual void vfn_0x0c_006F9F20();
	virtual void vfn_0x10_006F9F20(); virtual void vfn_0x14_006F9F20(); virtual void vfn_0x18_006F9F20(); virtual void vfn_0x1c_006F9F20();
	virtual void vfn_0x20_006F9F20(); virtual void vfn_0x24_006F9F20(); virtual void vfn_0x28_006F9F20(); virtual void vfn_0x2c_006F9F20();
	virtual SC4Percentage_006F9F20 GetSchoolSystemRating();
	virtual SC4Percentage_006F9F20 GetHealthSystemRating_006F9F20();
	virtual void vfn_0x38_006F9F20(); virtual void vfn_0x3c_006F9F20();
	virtual int GetPopulation_006F9F20();
	virtual void vfn_0x44_006F9F20(); virtual void vfn_0x48_006F9F20(); virtual void vfn_0x4c_006F9F20(); virtual void vfn_0x50_006F9F20();
	virtual void vfn_0x54_006F9F20(); virtual void vfn_0x58_006F9F20(); virtual void vfn_0x5c_006F9F20(); virtual void vfn_0x60_006F9F20();
	virtual void vfn_0x64_006F9F20();
	virtual void GetSchoolQueryData_006F9F20(cISC4Occupant_006F9F20 *occupant, sBuildingQueryData_006F9F20 &data);
	virtual void GetHospitalQueryData_006F9F20(cISC4Occupant_006F9F20 *occupant, sBuildingQueryData_006F9F20 &data);

	char pad_0x04[0x1a4];
	std::vector<tOccupantList_006F9F20> schools;     // +0x1a8
	std::vector<tOccupantList_006F9F20> hospitals;   // +0x1b4
};

#pragma code_seg(".text$006F9F20")
SC4Percentage_006F9F20 cSC4ResidentialSimulator_006F9F20::GetSchoolSystemRating()
{
	uint32_t students = 0;
	sBuildingQueryData_006F9F20 data;
	for (uint32_t i = 0; i < schools.size(); ++i)
	{
		for (tOccupantList_006F9F20::iterator it = schools[i].begin(), last = schools[i].end(); it != last; ++it)
		{
			GetSchoolQueryData_006F9F20(*it, data);
			students += data.students;
		}
	}
	SC4Percentage_006F9F20 rating;
	if (students != 0)
	{
		if (GetPopulation_006F9F20() != 0)
			rating = SC4Percentage_006F9F20((float)students / (float)GetPopulation_006F9F20());
		else
			rating = DAT_00b0d440_006F9F20;
	}
	else
		rating = DAT_00b4af90_006F9F20;
	if (rating.v > DAT_00b0d440_006F9F20.v)
		rating = DAT_00b0d440_006F9F20;
	return rating;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
