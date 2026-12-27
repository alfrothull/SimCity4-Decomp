#include "cRZString.h"

// Names inferred; types as in the matched GetChanceOfStrike (006AD950) of the same class.
class cISCPropertyHolder_006ADBC0;
struct SC4Percentage_006ADBC0 { float value; SC4Percentage_006ADBC0() : value(0) {} };
struct sStationInfo_006ADBC0 { unsigned long id; int field_0x04[3]; long funding; int field_0x14[2]; SC4Percentage_006ADBC0 strength; };
#define V_006ADBC0(n) virtual void vfn_##n();
#define V4_006ADBC0(n) V_006ADBC0(n##0) V_006ADBC0(n##1) V_006ADBC0(n##2) V_006ADBC0(n##3)
#define V16_006ADBC0(n) V4_006ADBC0(n##0) V4_006ADBC0(n##1) V4_006ADBC0(n##2) V4_006ADBC0(n##3)
class cISC4Occupant_006ADBC0 { public: V4_006ADBC0(a) V_006ADBC0(b) V_006ADBC0(c) virtual cISCPropertyHolder_006ADBC0 *AsPropertyHolder(); };
class cISC4BudgetSimulator_006ADBC0 { public: V16_006ADBC0(a) V16_006ADBC0(b) V16_006ADBC0(c) V_006ADBC0(d) V_006ADBC0(e) V_006ADBC0(f) virtual bool GetBudgetItemForPurpose(cISCPropertyHolder_006ADBC0 *holder, unsigned long type, sStationInfo_006ADBC0 *info); };
class cIGZDate_006ADBC0 { public: V16_006ADBC0(a) V4_006ADBC0(b) V4_006ADBC0(c) V_006ADBC0(d) V_006ADBC0(e) virtual unsigned long DayNumber(); };
class cISC4Simulator_006ADBC0 { public: V4_006ADBC0(a) V_006ADBC0(b) V_006ADBC0(c) V_006ADBC0(d) virtual cIGZDate_006ADBC0 *GetSimDate(); };
class cISC4AutomataControllerManager_006ADBC0
{
public:
	V4_006ADBC0(a) V4_006ADBC0(b) V_006ADBC0(c) V_006ADBC0(d)
	virtual void PostBegin(const cRZString &text, cISC4Occupant_006ADBC0 *occupant, int option);   // +0x28
	V_006ADBC0(e)
	virtual void PostEnd(const cRZString &text, cISC4Occupant_006ADBC0 *occupant);                 // +0x30
};
class cISC4City_006ADBC0 { public: V16_006ADBC0(a) V16_006ADBC0(b) V4_006ADBC0(c) V4_006ADBC0(d) V4_006ADBC0(e) V_006ADBC0(h) V_006ADBC0(i) V_006ADBC0(j) virtual cISC4AutomataControllerManager_006ADBC0 *GetAutomataControllerManager(); V_006ADBC0(k) V_006ADBC0(l) virtual cISC4Simulator_006ADBC0 *GetSimulator(); };
class cRZRandom_006ADBC0 { public: float Uniform(double low, double high); int field_0x00; };
class cSC4ResponseCurve_006ADBC0 { public: float GetOutputValue(float x); };
extern SC4Percentage_006ADBC0 gFull_006ADBC0;      // 0xB0D28C
extern const char *gStrikeText_006ADBC0;  // 0xB0D288
extern cISC4City_006ADBC0 *gCity_006ADBC0;           // 0xB43CEC
bool GetPropertyValue_006ADBC0(cISCPropertyHolder_006ADBC0 *holder, unsigned long id, unsigned long *value);
void SetPropertyValue_006ADBC0(cISCPropertyHolder_006ADBC0 *holder, unsigned long id, unsigned long value);

class cSC4FireProtectionSimulator_006ADBC0
{
public:
	char pad_0x00[0x18];
	cRZRandom_006ADBC0 random;
	char pad_0x1c[0x6c - 0x1c];
	cISC4City_006ADBC0 *city;
	int field_0x70;
	cISC4BudgetSimulator_006ADBC0 *budgetSimulator;
	char pad_0x78[0xb0 - 0x78];
	unsigned long type;
	char pad_0xb4[0xec - 0xb4];
	SC4Percentage_006ADBC0 minimumStrength;
	cSC4ResponseCurve_006ADBC0 curve;
	char pad_0xf1[0x104 - 0xf1];
	unsigned long strikeLength;
	bool UpdateStrike(cISC4Occupant_006ADBC0 *station);
};
#pragma code_seg(".text$006ADBC0")
bool cSC4FireProtectionSimulator_006ADBC0::UpdateStrike(cISC4Occupant_006ADBC0 *station)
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
			sStationInfo_006ADBC0 info;
			if (budgetSimulator->GetBudgetItemForPurpose(station->AsPropertyHolder(), type, &info))
				strength = info.strength;
			if (strength.value >= minimumStrength.value)
				start = 0;
		}
	}
	else
	{
		SC4Percentage_006ADBC0 strength = gFull_006ADBC0;
		sStationInfo_006ADBC0 info;
		if (budgetSimulator->GetBudgetItemForPurpose(station->AsPropertyHolder(), type, &info))
			strength = info.strength;
		float chance = curve.GetOutputValue(strength.value * 100.0f);
		if (random.Uniform(0.0, 100.0) < chance)
			start = today;
	}
	if (start != oldStart)
	{
		SetPropertyValue_006ADBC0(station->AsPropertyHolder(), 0xeaa69f83, start);
		cISC4AutomataControllerManager_006ADBC0 *controllerManager = gCity_006ADBC0->GetAutomataControllerManager();
		if (controllerManager)
		{
			if (start != 0)
				controllerManager->PostBegin(gStrikeText_006ADBC0, station, 0);
			else
				controllerManager->PostEnd(gStrikeText_006ADBC0, station);
		}
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
