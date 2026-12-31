#include "cRZString.h"
#include "cRZRandom.h"
#include "cIGZDate.h"
#include "cISC4AutomataControllerManager.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4Simulator.h"

// Occupant, date, response curve and percentage as in the matched 0x006AD950, automata controller manager as in 0x006ADBC0.
class cISCPropertyHolder;
struct SC4Percentage_006FA280 { float value; SC4Percentage_006FA280() : value(0) {} };
class cSC4ResponseCurve_006FA280 { public: float GetOutputValue(float x); };
extern SC4Percentage_006FA280 gDefaultStrikeEndLevel_006FA280;    // 0xB0D440
extern SC4Percentage_006FA280 gDefaultStrikeStartLevel_006FA280;  // 0xB4AF90
extern const char *gStrikeHealth_006FA280;              // 0xB0D438, "striking_health"
extern const char *gStrikeEducation_006FA280;              // 0xB0D43C, "striking_education"
extern cISC4City *gCity_006FA280;                          // 0xB43CEC
bool GetPropertyValue_006FA280(cISCPropertyHolder *holder, unsigned long id, unsigned long *value);
bool GetPropertyValue_006FA280(cISCPropertyHolder *holder, unsigned long id, float *value);
void SetPropertyValue_006FA280(cISCPropertyHolder *holder, unsigned long id, unsigned long value);

struct sStrikeInfo_006FA280
{
	char pad_0x00[0xc];
	unsigned long strikeLength;
	SC4Percentage_006FA280 minimumLevel;
	char pad_0x14[0x24 - 0x14];
	cSC4ResponseCurve_006FA280 curve;
	char pad_0x25[0x5c - 0x25];
	unsigned long departmentType;
};

class cSC4ResidentialSimulator_006FA280
{
public:
	char pad_0x00[0x18];
	cISC4City *city;
	char pad_0x1c[0xb8 - 0x1c];
	cRZRandom random;
	bool UpdateStrikingState(cISC4Occupant *building, sStrikeInfo_006FA280 *info, unsigned long endLevelProperty, unsigned long startLevelProperty);
};
#pragma code_seg(".text$006FA280")
bool cSC4ResidentialSimulator_006FA280::UpdateStrikingState(cISC4Occupant *building, sStrikeInfo_006FA280 *info, unsigned long endLevelProperty, unsigned long startLevelProperty)
{
	unsigned long today = city->GetSimulator()->GetSimDate()->DayNumber();
	unsigned long oldStart = 0;
	GetPropertyValue_006FA280(building->AsPropertyHolder(), 0xeaa69f83, &oldStart);
	unsigned long start = oldStart;
	if (start != 0)
	{
		SC4Percentage_006FA280 level = gDefaultStrikeEndLevel_006FA280;
		float value;
		if (GetPropertyValue_006FA280(building->AsPropertyHolder(), endLevelProperty, &value))
			level.value = value;
		if (today - oldStart > info->strikeLength)
			start = 0;
		else if (level.value >= info->minimumLevel.value)
			start = 0;
	}
	else
	{
		SC4Percentage_006FA280 level = gDefaultStrikeStartLevel_006FA280;
		float value;
		if (GetPropertyValue_006FA280(building->AsPropertyHolder(), startLevelProperty, &value))
			level.value = value;
		float chance = info->curve.GetOutputValue(level.value * 100.0f);
		float roll = random.RandomDoubleRangeUniform(0.0, 100.0);
		if (roll < chance)
			start = today;
	}
	if (start != oldStart)
	{
		SetPropertyValue_006FA280(building->AsPropertyHolder(), 0xeaa69f83, start);
		cISC4AutomataControllerManager *controllerManager = gCity_006FA280->GetAutomataControllerManager();
		if (controllerManager)
		{
			// The start/stop pair is that of the matched 0x006ADBC0. One pair of calls per department was found by trying: the binary
			// holds one joined copy of the calls, and 13 forms with one pair (text chosen first or inside the call) are not exact.
			if (info->departmentType == 0x77accd2)
			{
				if (start != 0)
					controllerManager->AddControllersFromOccupantGroup(gStrikeHealth_006FA280, building, 0);
				else
					controllerManager->RemoveControllersFromOccupantGroup(gStrikeHealth_006FA280, building);
			}
			else
			{
				if (start != 0)
					controllerManager->AddControllersFromOccupantGroup(gStrikeEducation_006FA280, building, 0);
				else
					controllerManager->RemoveControllersFromOccupantGroup(gStrikeEducation_006FA280, building);
			}
		}
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
