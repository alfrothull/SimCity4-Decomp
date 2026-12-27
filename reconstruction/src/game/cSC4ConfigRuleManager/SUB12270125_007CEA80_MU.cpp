// flags: game
#include <vector>
#include <bitset>
#include "cRZString.h"
bool __cdecl RZWildcardMatchStrings_007CEA80(const cRZString &text, const cRZString &pattern, bool caseSensitive);   // 0x00918EE2

// one condition on a string (wildcard pattern) or a number of the configuration
struct tStringCondition_007CEA80
{
	uint32_t index;
	cRZString pattern;
};
struct tNumberCondition_007CEA80
{
	int index;
	int value;
};

struct tConfigConditions_007CEA80
{
	char pad_0x00[0x14];
	std::bitset<7> flagValues;                        // +0x14
	std::bitset<7> flagMask;                          // +0x18
	std::vector<tStringCondition_007CEA80> stringsEqual;       // +0x1c
	std::vector<tStringCondition_007CEA80> stringsNotEqual;    // +0x28
	std::vector<tNumberCondition_007CEA80> numbersAtLeast;     // +0x34
	std::vector<tNumberCondition_007CEA80> numbersAtMost;      // +0x40
};

class cSC4ConfigRuleManager_007CEA80
{
public:
	bool FailsConditions(const tConfigConditions_007CEA80 *conditions);

	char pad_0x00[0x24];
	std::bitset<7> flags;                             // +0x24
	std::vector<cRZString> strings;                   // +0x28
	std::vector<float> numbers;                       // +0x34
};

#pragma code_seg(".text$007CEA80")
bool cSC4ConfigRuleManager_007CEA80::FailsConditions(const tConfigConditions_007CEA80 *conditions)
{
	uint32_t i;
	if (((flags & conditions->flagMask) ^ conditions->flagValues) != conditions->flagMask)
		return true;
	for (i = 0; i < conditions->numbersAtLeast.size(); i++)
	{
		if ((float)conditions->numbersAtLeast[i].value <= numbers[conditions->numbersAtLeast[i].index])
			return true;
	}
	for (i = 0; i < conditions->numbersAtMost.size(); i++)
	{
		if ((float)conditions->numbersAtMost[i].value >= numbers[conditions->numbersAtMost[i].index])
			return true;
	}
	for (i = 0; i < conditions->stringsEqual.size(); i++)
	{
		if (RZWildcardMatchStrings_007CEA80(strings[conditions->stringsEqual[i].index], conditions->stringsEqual[i].pattern, false))
			return true;
	}
	for (i = 0; i < conditions->stringsNotEqual.size(); i++)
	{
		if (!RZWildcardMatchStrings_007CEA80(strings[conditions->stringsNotEqual[i].index], conditions->stringsNotEqual[i].pattern, false))
			return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
