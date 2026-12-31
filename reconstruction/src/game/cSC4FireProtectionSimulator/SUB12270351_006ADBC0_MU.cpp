#include "cRZString.h"
#include "cIGZDate.h"
#include "cISC4AutomataControllerManager.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4Simulator.h"

// Names inferred; types as in the matched GetChanceOfStrike (006AD950) of the same class.
class cISCPropertyHolder;
struct SC4Percentage_006ADBC0 { float value; SC4Percentage_006ADBC0() : value(0) {} };
struct BudgetItem { unsigned long id; int field_0x04[3]; long funding; int field_0x14[2]; SC4Percentage_006ADBC0 strength; };
class cRZRandom_006ADBC0 { public: float Uniform(double low, double high); int field_0x00; };
class cSC4ResponseCurve_006ADBC0 { public: float GetOutputValue(float x); };
extern SC4Percentage_006ADBC0 gFull_006ADBC0;      // 0xB0D28C
extern const char *gStrikeText_006ADBC0;  // 0xB0D288
extern cISC4City *gCity_006ADBC0;           // 0xB43CEC
bool GetPropertyValue_006ADBC0(cISCPropertyHolder *holder, unsigned long id, unsigned long *value);
void SetPropertyValue_006ADBC0(cISCPropertyHolder *holder, unsigned long id, unsigned long value);

class cSC4FireProtectionSimulator_006ADBC0
{
public:
	char pad_0x00[0x18];
	cRZRandom_006ADBC0 random;
	char pad_0x1c[0x6c - 0x1c];
	cISC4City *city;
	int field_0x70;
	cISC4BudgetSimulator *budgetSimulator;
	char pad_0x78[0xb0 - 0x78];
	unsigned long type;
	char pad_0xb4[0xec - 0xb4];
	SC4Percentage_006ADBC0 minimumStrength;
	cSC4ResponseCurve_006ADBC0 curve;
	char pad_0xf1[0x104 - 0xf1];
	unsigned long strikeLength;
	bool UpdateStrike(cISC4Occupant *station);
};
#pragma code_seg(".text$006ADBC0")
bool cSC4FireProtectionSimulator_006ADBC0::UpdateStrike(cISC4Occupant *station)
{
	unsigned long today = city->GetSimulator()->GetSimDate()->DayNumber();
	unsigned long oldStart = 0;
	GetPropertyValue_006ADBC0(station->AsPropertyHolder(), 0xeaa69f83, &oldStart);
	unsigned long start = oldStart;
	if (start != 0)
	{
		if (today - start > strikeLength)
			start = 0;
		else
		{
			SC4Percentage_006ADBC0 strength = gFull_006ADBC0;
			BudgetItem info;
			if (budgetSimulator->GetBudgetItemForPurpose(station->AsPropertyHolder(), type, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(info)))
				strength = info.strength;
			if (strength.value >= minimumStrength.value)
				start = 0;
		}
	}
	else
	{
		SC4Percentage_006ADBC0 strength = gFull_006ADBC0;
		BudgetItem info;
		if (budgetSimulator->GetBudgetItemForPurpose(station->AsPropertyHolder(), type, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(info)))
			strength = info.strength;
		float chance = curve.GetOutputValue(strength.value * 100.0f);
		if (random.Uniform(0.0, 100.0) < chance)
			start = today;
	}
	if (start != oldStart)
	{
		SetPropertyValue_006ADBC0(station->AsPropertyHolder(), 0xeaa69f83, start);
		cISC4AutomataControllerManager *controllerManager = gCity_006ADBC0->GetAutomataControllerManager();
		if (controllerManager)
		{
			if (start != 0)
				controllerManager->AddControllersFromOccupantGroup(gStrikeText_006ADBC0, station, 0);
			else
				controllerManager->RemoveControllersFromOccupantGroup(gStrikeText_006ADBC0, station);
		}
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
