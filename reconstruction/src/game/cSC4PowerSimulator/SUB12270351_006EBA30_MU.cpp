#include <list>
#include <utility>
#include <algorithm>
#include "cRZAutoRefCount.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Occupant.h"

// Smart pointer as in cRZAutoRefCount.h, but the assignment reads the old object after the comparison.

// Names inferred; SC4Percentage_006EBA30, BudgetItem and the slot +0xcc as in the matched GetChanceOfStrike (006AD950).
class cISCPropertyHolder;
struct SC4Percentage_006EBA30 { float value; SC4Percentage_006EBA30() : value(0) {} SC4Percentage_006EBA30(float v) : value(v) {} };
struct BudgetItem { unsigned long id; int field_0x04[3]; long funding; int field_0x14[2]; SC4Percentage_006EBA30 strength; };
bool GetPropertyValue_006EBA30(cISCPropertyHolder *holder, unsigned long id, float *value);

typedef std::pair<unsigned long, cISC4Occupant *> tPlant_006EBA30;
typedef std::list<tPlant_006EBA30> tPlantList_006EBA30;
class cSC4PowerSimulator_006EBA30
{
public:
	void FindPowerPlants(cISC4Occupant **weakest, SC4Percentage_006EBA30 *weakestStrength, cISC4Occupant **mostLoaded, int *mostLoadedPercent);

	char pad_0x00[0x1c];
	cISC4BudgetSimulator *budgetSimulator;
	cISC4DepartmentBudget *departmentBudget;
	char pad_0x24[0x298 - 0x24];
	tPlantList_006EBA30 plants;
};
#pragma code_seg(".text$006EBA30")
void cSC4PowerSimulator_006EBA30::FindPowerPlants(cISC4Occupant **weakest, SC4Percentage_006EBA30 *weakestStrength, cISC4Occupant **mostLoaded, int *mostLoadedPercent)
{
	cRZAutoRefCount<cISC4Occupant> weak;
	cRZAutoRefCount<cISC4Occupant> loaded;
	float load = 0.0f;
	SC4Percentage_006EBA30 strength(2.0f);
	for (tPlantList_006EBA30::iterator it = plants.begin(), end = plants.end(); it != end; ++it)
	{
		cISCPropertyHolder *holder = it->second->AsPropertyHolder();
		BudgetItem info;
		if (budgetSimulator->GetBudgetItemForPurpose(holder, 0xca58e540, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(info)) && departmentBudget->IsLocallyFundedObjectInDepartment(holder, 0xca58e540) && info.strength.value < strength.value)
		{
			weak = it->second;
			strength = info.strength;
		}
		float output = 0.0f;
		float capacity = 99.0f;
		float maximum = 99.0f;
		GetPropertyValue_006EBA30(holder, 0xc910b4cf, &output);
		GetPropertyValue_006EBA30(holder, 0xea1cf221, &capacity);
		GetPropertyValue_006EBA30(holder, 0xea1cf222, &maximum);
		output /= std::max(maximum, capacity);
		if (load < output)
		{
			loaded = it->second;
			load = output;
		}
	}
	if (loaded && mostLoaded)
	{
		*mostLoaded = loaded;
		loaded->AddRef();
		*mostLoadedPercent = (int)(load * 100.0f);
	}
	if (weak && weakest)
	{
		*weakest = weak;
		weak->AddRef();
		*weakestStrength = strength;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
