#include "cRZString.h"
#include "cIGZDate.h"
#include "cISC4AutomataControllerManager.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4Simulator.h"

// Names inferred; types as in the matched UpdateStrike of cSC4FireProtectionSimulator (006ADBC0).
class cISCPropertyHolder;
struct SC4Percentage_006E1830 { float value; SC4Percentage_006E1830() : value(0) {} };
struct BudgetItem { unsigned long id; int field_0x04[3]; long funding; int field_0x14[2]; SC4Percentage_006E1830 strength; };
class cRZRandom_006E1830 { public: double RandomDoubleUniform(); int field_0x00; };
class cSC4ResponseCurve_006E1830 { public: float GetOutputValue(float x); };
extern SC4Percentage_006E1830 gFull_006E1830;      // 0xB0D3FC
extern const char *gStrikeText_006E1830;  // 0xB0D3F8
extern cISC4City *gCity_006E1830;           // 0xB43CEC
bool GetPropertyValue_006E1830(cISCPropertyHolder *holder, unsigned long id, unsigned long *value);
void SetPropertyValue_006E1830(cISCPropertyHolder *holder, unsigned long id, unsigned long value);

class cSC4PoliceSimulator_006E1830
{
public:
	char pad_0x00[0x18];
	cRZRandom_006E1830 random;
	char pad_0x1c[0x6c - 0x1c];
	cISC4City *city;
	int field_0x70;
	cISC4BudgetSimulator *budgetSimulator;
	char pad_0x78[0xb0 - 0x78];
	unsigned long type;
	char pad_0xb4[0x12c - 0xb4];
	unsigned long strikeLength;       // +0x12c
	SC4Percentage_006E1830 minimumStrength;    // +0x130
	cSC4ResponseCurve_006E1830 curve;          // +0x134
	bool UpdateStrike(cISC4Occupant *station);
};
#pragma code_seg(".text$006E1830")
bool cSC4PoliceSimulator_006E1830::UpdateStrike(cISC4Occupant *station)
{
	unsigned long today = city->GetSimulator()->GetSimDate()->DayNumber();
	unsigned long oldStart = 0;
	GetPropertyValue_006E1830(station->AsPropertyHolder(), 0xeaa69f83, &oldStart);
	unsigned long start = oldStart;
	if (start != 0)
	{
		if (today - start > strikeLength)
			start = 0;
		else
		{
			SC4Percentage_006E1830 strength = gFull_006E1830;
			BudgetItem info;
			if (budgetSimulator->GetBudgetItemForPurpose(station->AsPropertyHolder(), type, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(info)))
				strength = info.strength;
			if (strength.value >= minimumStrength.value)
				start = 0;
		}
	}
	else
	{
		SC4Percentage_006E1830 strength = gFull_006E1830;
		BudgetItem info;
		if (budgetSimulator->GetBudgetItemForPurpose(station->AsPropertyHolder(), type, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(info)))
			strength = info.strength;
		float chance = curve.GetOutputValue(strength.value * 100.0f);
		if (random.RandomDoubleUniform() < chance * 0.01f)
			start = today;
	}
	if (start != oldStart)
	{
		SetPropertyValue_006E1830(station->AsPropertyHolder(), 0xeaa69f83, start);
		cISC4AutomataControllerManager *controllerManager = gCity_006E1830->GetAutomataControllerManager();
		if (controllerManager)
		{
			if (start != 0)
				controllerManager->AddControllersFromOccupantGroup(gStrikeText_006E1830, station, 0);
			else
				controllerManager->RemoveControllersFromOccupantGroup(gStrikeText_006E1830, station);
		}
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// submitted: noratheexplora; model Claude Opus 5.6
