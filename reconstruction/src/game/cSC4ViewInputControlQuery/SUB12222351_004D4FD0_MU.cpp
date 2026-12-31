//@@block 004D4FD0
// cSC4ViewInputControlQuery::GetLotHeadlines_004D4FD0
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <map>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cS3DVector3.h"
#include "cISC4City.h"
#include "cISC4ZoneManager.h"

// A localised string, read from a text resource.
class cSLString_004D4FD0 : public cRZString
{
public:
	cSLString_004D4FD0(uint32_t group, uint32_t instance, int load);      // 0x00603580
private:
	uint32_t mType, mGroup, mInstance;                           // +0x14
};

class cISCPropertyHolder_004D4FD0;
class cISC4Developer_004D4FD0;

class cISC4Lot_004D4FD0 : public cIGZUnknown
{
public:
	virtual cISCPropertyHolder_004D4FD0 *AsPropertyHolder();              // +0x0c
	virtual void vfn_0x10_004D4FD0(); virtual void vfn_0x14_004D4FD0(); virtual void vfn_0x18_004D4FD0(); virtual void vfn_0x1c_004D4FD0(); virtual void vfn_0x20_004D4FD0(); virtual void vfn_0x24_004D4FD0();
	virtual void vfn_0x28_004D4FD0(); virtual void vfn_0x2c_004D4FD0(); virtual void vfn_0x30_004D4FD0(); virtual void vfn_0x34_004D4FD0(); virtual void vfn_0x38_004D4FD0();
	virtual void GetCenter(cS3DVector3 &position);             // +0x3c
	virtual void vfn_0x40_004D4FD0(); virtual void vfn_0x44_004D4FD0(); virtual void vfn_0x48_004D4FD0(); virtual void vfn_0x4c_004D4FD0(); virtual void vfn_0x50_004D4FD0(); virtual void vfn_0x54_004D4FD0();
	virtual void vfn_0x58_004D4FD0(); virtual void vfn_0x5c_004D4FD0(); virtual void vfn_0x60_004D4FD0(); virtual void vfn_0x64_004D4FD0(); virtual void vfn_0x68_004D4FD0(); virtual void vfn_0x6c_004D4FD0();
	virtual void vfn_0x70_004D4FD0(); virtual void vfn_0x74_004D4FD0(); virtual void vfn_0x78_004D4FD0(); virtual void vfn_0x7c_004D4FD0(); virtual void vfn_0x80_004D4FD0();
	virtual int vfn_0x84();                                      // +0x84
	virtual void vfn_0x88_004D4FD0(); virtual void vfn_0x8c_004D4FD0(); virtual void vfn_0x90_004D4FD0(); virtual void vfn_0x94_004D4FD0(); virtual void vfn_0x98_004D4FD0(); virtual void vfn_0x9c_004D4FD0();
	virtual void vfn_0xa0_004D4FD0();
	virtual int vfn_0xa4();                                      // +0xa4
	virtual void vfn_0xa8_004D4FD0(); virtual void vfn_0xac_004D4FD0(); virtual void vfn_0xb0_004D4FD0();
	virtual int vfn_0xb4();                                      // +0xb4
	virtual int vfn_0xb8(int kind);                              // +0xb8
	virtual void vfn_0xbc_004D4FD0(); virtual void vfn_0xc0_004D4FD0(); virtual void vfn_0xc4_004D4FD0(); virtual void vfn_0xc8_004D4FD0(); virtual void vfn_0xcc_004D4FD0(); virtual void vfn_0xd0_004D4FD0();
	virtual void vfn_0xd4_004D4FD0(); virtual void vfn_0xd8_004D4FD0(); virtual void vfn_0xdc_004D4FD0(); virtual void vfn_0xe0_004D4FD0(); virtual void vfn_0xe4_004D4FD0(); virtual void vfn_0xe8_004D4FD0();
	virtual void vfn_0xec_004D4FD0(); virtual void vfn_0xf0_004D4FD0(); virtual void vfn_0xf4_004D4FD0(); virtual void vfn_0xf8_004D4FD0(); virtual void vfn_0xfc_004D4FD0(); virtual void vfn_0x100_004D4FD0();
	virtual bool vfn_0x104();                                    // +0x104
	virtual bool vfn_0x108();                                    // +0x108
};
extern cISC4City *gCity_004D4FD0;                                         // 0x00B43CEC
extern cISC4ZoneManager *gZoneManager_004D4FD0;                           // 0x00B43D14

cISC4Developer_004D4FD0 *FindBestDeveloper_004D4FD0(cISC4Lot_004D4FD0 *lot);            // 0x004D32D0
int GetBuildingWealth_004D4FD0(cISC4Lot_004D4FD0 *lot);                               // 0x004D3260
bool GetProperty_004D4FD0(cISCPropertyHolder_004D4FD0 *holder, uint32_t id, uint32_t &value);   // 0x005FD480
// Each rates one aspect of the developer or its cell.
int GetSubjectiveHospitalGrade_004D4FD0(cISC4Developer_004D4FD0 *developer, int cellX, int cellZ, long *rating);      // 0x004C5C90
int RateSubjective_004C5D70_004D4FD0(cISC4Developer_004D4FD0 *developer, int cellX, int cellZ, long *rating);
int GetSubjectiveSchoolGrade_004D4FD0(cISC4Developer_004D4FD0 *developer, int cellX, int cellZ, int *rating);
int GetSubjectiveCrimeLevel_004D4FD0(cISC4Developer_004D4FD0 *developer, int cellX, int cellZ, int *rating);
int GetSubjectiveTrafficLevel_004D4FD0(cISC4Developer_004D4FD0 *developer, int cellX, int cellZ, int *rating);
int GetSubjectiveTripLength_004D4FD0(cISC4Developer_004D4FD0 *developer, int cellX, int cellZ, int *rating);
int RateSubjective_004C4A30_004D4FD0(cISC4Developer_004D4FD0 *developer, int cellX, int cellZ, int *rating);
enum { kRatingBad = 0, kRatingGood = 2 };

typedef std::multimap<long, cRZString> tHeadlines_004D4FD0;               // by score
const uint32_t kHeadlineGroup = 0xea5524eb;

#pragma code_seg(".text$004D4FD0")
void GetLotHeadlines_004D4FD0(cISC4Lot_004D4FD0 *lot, tHeadlines_004D4FD0 &headlines)
{
	bool unoccupied = lot->vfn_0x104();
	cS3DVector3 position;
	lot->GetCenter(position);
	int cellX, cellZ;
	gCity_004D4FD0->PositionToCell(position.x, position.z, cellX, cellZ);
	int developerType = lot->vfn_0xb8(0);
	int wealth = 0;
	cISC4Developer_004D4FD0 *developer = FindBestDeveloper_004D4FD0(lot);
	int zone = gZoneManager_004D4FD0->GetZoneType(cellX, cellZ);
	if (!developer)
		return;

	if (developerType)
		wealth = GetBuildingWealth_004D4FD0(lot);
	else
		unoccupied = true;

	uint32_t value;
	if (GetProperty_004D4FD0(lot->AsPropertyHolder(), 0x8999b20b, value) && value > 0)
		headlines.insert(tHeadlines_004D4FD0::value_type(90, cSLString_004D4FD0(kHeadlineGroup, 0x0a5bba2a, 1)));
	if (unoccupied && !lot->vfn_0x108())
		headlines.insert(tHeadlines_004D4FD0::value_type(100, cSLString_004D4FD0(kHeadlineGroup, 0x6a5bbba0, 1)));

	// Two blocks: the binary keeps grade, rating and the constant keys in one slot (+0x14), which cl shares only between
	// scopes that do not overlap. grade is long because the binary uses it as the key directly; rating is converted first.
	{
		long grade;
		if (GetSubjectiveHospitalGrade_004D4FD0(developer, cellX, cellZ, &grade) == kRatingGood)
			headlines.insert(tHeadlines_004D4FD0::value_type(grade, cSLString_004D4FD0(kHeadlineGroup, 0x8a5bbbf1, 1)));
		if (RateSubjective_004C5D70_004D4FD0(developer, cellX, cellZ, &grade) == kRatingGood)
			headlines.insert(tHeadlines_004D4FD0::value_type(grade, cSLString_004D4FD0(kHeadlineGroup, 0x0a82439f, 1)));
	}

	{
		int rating;
		switch (GetSubjectiveSchoolGrade_004D4FD0(developer, cellX, cellZ, &rating))
		{
		case kRatingGood:
			headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0x2a5bbc39, 1)));
			break;
		case kRatingBad:
			headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0xca5bbc43, 1)));
			break;
		}
		switch (GetSubjectiveCrimeLevel_004D4FD0(developer, cellX, cellZ, &rating))
		{
		case kRatingGood:
			headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0x6a5bbc57, 1)));
			break;
		case kRatingBad:
			headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0x2a5bbc4d, 1)));
			break;
		}
		switch (GetSubjectiveTrafficLevel_004D4FD0(developer, cellX, cellZ, &rating))
		{
		case kRatingGood:
			headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0x6a5bbc73, 1)));
			break;
		case kRatingBad:
			headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0x4a5bbc61, 1)));
			break;
		}

		switch (zone)
		{
		case 1:
		case 2:
		case 3:
			switch (GetSubjectiveTripLength_004D4FD0(developer, cellX, cellZ, &rating))
			{
			case kRatingGood:
				headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0x6a5bbc80, 1)));
				break;
			case kRatingBad:
				headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0x2a5bbc91, 1)));
				break;
			}
			switch (RateSubjective_004C4A30_004D4FD0(developer, cellX, cellZ, &rating))
			{
			case kRatingGood:
				headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0xaa5bbc97, 1)));
				break;
			case kRatingBad:
				if (lot->vfn_0x84() == 4 && lot->vfn_0xb4() == 4)
					headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0xaa5bbc97, 1)));
				else
					headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0xaa5bbc9f, 1)));
				break;
			}
			break;
		case 4:
		case 5:
		case 6:
			switch (GetSubjectiveTripLength_004D4FD0(developer, cellX, cellZ, &rating))
			{
			case kRatingGood:
				headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0x0aa87852, 1)));
				break;
			case kRatingBad:
				headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0x6aa87825, 1)));
				break;
			}
			switch (RateSubjective_004C4A30_004D4FD0(developer, cellX, cellZ, &rating))
			{
			case kRatingGood:
				headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0x2aa8786b, 1)));
				break;
			case kRatingBad:
				headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0xcaa8785c, 1)));
				break;
			}
			break;
		case 7:
		case 8:
		case 9:
			switch (GetSubjectiveTripLength_004D4FD0(developer, cellX, cellZ, &rating))
			{
			case kRatingGood:
				headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0x6a5bbc80, 1)));
				break;
			case kRatingBad:
				headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0x2a5bbc91, 1)));
				break;
			}
			switch (RateSubjective_004C4A30_004D4FD0(developer, cellX, cellZ, &rating))
			{
			case kRatingGood:
				headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0x2aa8786b, 1)));
				break;
			case kRatingBad:
				headlines.insert(tHeadlines_004D4FD0::value_type(rating, cSLString_004D4FD0(kHeadlineGroup, 0xcaa8785c, 1)));
				break;
			}
			break;
		}
	}

	switch (lot->vfn_0x84())
	{
	case 4:
		headlines.insert(tHeadlines_004D4FD0::value_type(0, cSLString_004D4FD0(kHeadlineGroup, 0x0a5fbdf2, 1)));
		break;
	case 2:
		headlines.insert(tHeadlines_004D4FD0::value_type(0, cSLString_004D4FD0(kHeadlineGroup, 0x4a5fbdc4, 1)));
		break;
	}
	if (lot->vfn_0xa4() < wealth)
		headlines.insert(tHeadlines_004D4FD0::value_type(1, cSLString_004D4FD0(kHeadlineGroup, 0x6a5fbed8, 1)));
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
