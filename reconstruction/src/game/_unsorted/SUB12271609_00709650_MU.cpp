// cSC4TractDeveloper_00709650: collects the lot configurations that fit the wealth and purpose of the growth developer, keeps
// those that pass every check, and returns the best check result (27 = suitable, 5 = no configuration at all).
// The class and member names follow the matched 0x00708C00 and 0x00709200; the function names are guesses.
#include <hash_set>
#include <map>
#include <set>
#include <vector>
#include "cISC4GrowthDeveloper.h"
#define SLOT_00709650(n) virtual void vfn_0x##n();   // slots are named after their vtable offset
#define SLOT4_00709650(n) SLOT_00709650(n##0) SLOT_00709650(n##4) SLOT_00709650(n##8) SLOT_00709650(n##c)

class cISC4LotConfiguration_00709650
{
public:
	SLOT_00709650(0) SLOT_00709650(4)
	virtual unsigned int Release();                       // +0x08
};
struct SC4LotConfigurationHash_00709650
{
	size_t operator()(cISC4LotConfiguration_00709650 *configuration) const { return (size_t)configuration >> 2; }
};
typedef std::hash_set<cISC4LotConfiguration_00709650 *, SC4LotConfigurationHash_00709650> tConfigurationTable_00709650;

class cISC4LotConfigurationFilter_00709650
{
public:
	SLOT_00709650(0) SLOT_00709650(4) SLOT_00709650(8)
	virtual int IsLotConfigurationIncluded_00709650(cISC4LotConfiguration_00709650 *configuration);   // +0x0c
};
class cDeveloperFilter_00709650 : public cISC4LotConfigurationFilter_00709650   // vtable 0x00AB30DC
{
public:
	cDeveloperFilter_00709650(cISC4GrowthDeveloper *developer) : wealth(developer->GetWealth()), purpose(developer->GetPurpose()) {}
	SLOT_00709650(0) SLOT_00709650(4) SLOT_00709650(8)
	virtual int IsLotConfigurationIncluded_00709650(cISC4LotConfiguration_00709650 *configuration);   // 0x00704950
	int wealth, purpose;
};

class cISC4LotConfigurationManager_00709650
{
public:
	SLOT4_00709650(0) SLOT4_00709650(1) SLOT_00709650(20)
	virtual int GetLotConfigurationsByFilter(tConfigurationTable_00709650 &configurations, cISC4LotConfigurationFilter_00709650 *filter);   // +0x24
	SLOT_00709650(28) SLOT_00709650(2c) SLOT4_00709650(3) SLOT_00709650(40) SLOT_00709650(44)
	virtual void RegisterLotConfigurationFilter(cISC4LotConfigurationFilter_00709650 *filter);   // +0x48
};

// ordered by wealth, then by purpose, as in 0x007074D0
struct tFilterKey_00709650
{
	int wealth, purpose;
	bool operator<(const tFilterKey_00709650 &other) const
	{
		return wealth < other.wealth || (!(other.wealth < wealth) && purpose < other.purpose);
	}
};
struct cDeveloperStatistics_00709650
{
	char pad_0x00[0x18];
	std::vector<int> configurationResults;                // +0x18
};

class cSC4TractDeveloper_00709650
{
public:
	int FindConfigurations();
	int CheckConfiguration_00709650(cISC4LotConfiguration_00709650 *configuration);   // 0x00704C00
private:
	char pad_0x00[0x24];
	cISC4LotConfigurationManager_00709650 *configurationManager;   // +0x24
	char pad_0x28[0x80 - 0x28];
	cISC4GrowthDeveloper *growthDeveloper;                // +0x80
	char pad_0x84[0xd8 - 0x84];
	std::set<cISC4LotConfiguration_00709650 *> configurations;     // +0xd8
	char pad_0xe4[0x130 - 0xe4];
	std::map<tFilterKey_00709650, cDeveloperFilter_00709650 *> filters;     // +0x130
	char pad_0x13c[0x170 - 0x13c];
	cDeveloperStatistics_00709650 *statistics;                     // +0x170
};

#pragma code_seg(".text$00709650")
int cSC4TractDeveloper_00709650::FindConfigurations()
{
	tConfigurationTable_00709650 found(100);
	tFilterKey_00709650 key;
	key.wealth = growthDeveloper->GetWealth();
	key.purpose = growthDeveloper->GetPurpose();
	cDeveloperFilter_00709650 *&filter = filters[key];
	if (!filter)
	{
		filter = new cDeveloperFilter_00709650(growthDeveloper);
		configurationManager->RegisterLotConfigurationFilter(filter);
	}
	if (!configurationManager->GetLotConfigurationsByFilter(found, filter))
		return 5;
	int best = 0;
	// declared first and assigned in the loop line: the original copies the result of begin() into the iterator
	tConfigurationTable_00709650::iterator it;
	for (it = found.begin(); it != found.end(); ++it)
	{
		cISC4LotConfiguration_00709650 *configuration = *it;
		int result = CheckConfiguration_00709650(configuration);
		++statistics->configurationResults[result];
		if (result > best)
			best = result;
		if (result == 27)
			configurations.insert(configuration);
		configuration->Release();
	}
	return best;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
