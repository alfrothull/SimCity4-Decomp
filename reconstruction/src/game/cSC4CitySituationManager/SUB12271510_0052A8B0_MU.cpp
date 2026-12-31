#include <vector>
#include <hash_set>
#include "cISC4Occupant.h"
#include "cISC4Advice.h"
#include "cRZAutoRefCount.h"
#include "cISC4Advisor.h"
#include "cISC4AdvisorSystem.h"
#include "cISC4AutomataManager.h"
#include "gzcom.h"

class cISC4Occupant_0052A8B0;
class cISC4CitySituationAdvice_0052A8B0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0052A8B0(); virtual void vfn_0x10_0052A8B0(); virtual void vfn_0x14_0052A8B0(); virtual void vfn_0x18_0052A8B0(); virtual void vfn_0x1c_0052A8B0();
	virtual void vfn_0x20_0052A8B0(); virtual void vfn_0x24_0052A8B0(); virtual void vfn_0x28_0052A8B0(); virtual void vfn_0x2c_0052A8B0();
	virtual const std::vector<uint32_t> &GetAutomataGroups();   // +0x30
};
class cISC4Automaton_0052A8B0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0052A8B0(); virtual void vfn_0x10_0052A8B0();
	virtual cISC4Occupant_0052A8B0 *AsOccupant();                 // +0x14
	virtual void vfn_0x18_0052A8B0(); virtual void vfn_0x1c_0052A8B0(); virtual void vfn_0x20_0052A8B0(); virtual void vfn_0x24_0052A8B0(); virtual void vfn_0x28_0052A8B0(); virtual void vfn_0x2c_0052A8B0();
	virtual void vfn_0x30_0052A8B0();
	virtual void Remove(bool unknown);                   // +0x34
};
extern cISC4AdvisorSystem *gAdvisorSystem_0052A8B0;              // 0x00B43D34

struct AutomatonHash_0052A8B0 { size_t operator()(const cISC4Automaton_0052A8B0 *automaton_0052A8B0) const { return (size_t)automaton_0052A8B0; } };
typedef std::hash_set<cISC4Automaton_0052A8B0 *, AutomatonHash_0052A8B0> AutomatonSet_0052A8B0;

// Base of the vehicle, pedestrian and other automata_0052A8B0 managers.
class cSC4CitySituationManager_0052A8B0
{
public:
	virtual void vfn_0x00_0052A8B0(); virtual void vfn_0x04_0052A8B0(); virtual void vfn_0x08_0052A8B0(); virtual void vfn_0x0c_0052A8B0(); virtual void vfn_0x10_0052A8B0(); virtual void vfn_0x14_0052A8B0();
	virtual void vfn_0x18_0052A8B0(); virtual void vfn_0x1c_0052A8B0(); virtual void vfn_0x20_0052A8B0(); virtual void vfn_0x24_0052A8B0(); virtual void vfn_0x28_0052A8B0(); virtual void vfn_0x2c_0052A8B0();
	virtual void vfn_0x30_0052A8B0(); virtual void vfn_0x34_0052A8B0(); virtual void vfn_0x38_0052A8B0(); virtual void vfn_0x3c_0052A8B0(); virtual void vfn_0x40_0052A8B0(); virtual void vfn_0x44_0052A8B0();
	virtual void vfn_0x48_0052A8B0(); virtual void vfn_0x4c_0052A8B0(); virtual void vfn_0x50_0052A8B0();
	virtual bool InitiateSituationByGuid(uint32_t guid, bool forOccupant, uint32_t automataGroup);   // +0x54
	virtual bool InitiateSituationForOccupant_0052A8B0(cISC4Occupant_0052A8B0 *occupant, cISC4CitySituationAdvice_0052A8B0 *situation);   // +0x58
	virtual void vfn_0x5c_0052A8B0(); virtual void vfn_0x60_0052A8B0(); virtual void vfn_0x64_0052A8B0(); virtual void vfn_0x68_0052A8B0(); virtual void vfn_0x6c_0052A8B0(); virtual void vfn_0x70_0052A8B0();
	virtual void vfn_0x74_0052A8B0(); virtual void vfn_0x78_0052A8B0(); virtual void vfn_0x7c_0052A8B0(); virtual void vfn_0x80_0052A8B0(); virtual void vfn_0x84_0052A8B0(); virtual void vfn_0x88_0052A8B0();
	virtual void vfn_0x8c_0052A8B0();
	virtual bool InitiateSituation_0052A8B0(cISC4CitySituationAdvice_0052A8B0 *situation, cISC4Automaton_0052A8B0 *automaton_0052A8B0, bool unknown);   // +0x90
	virtual void ActivateSituation_0052A8B0();                    // +0x94

private:
	bool GetInstancesOfGroup_0052A8B0(std::vector<uint32_t> &groups, AutomatonSet_0052A8B0 &instances);   // 0x00525640
	bool CanPlayerDrive_0052A8B0(cISC4Automaton_0052A8B0 *automaton_0052A8B0);      // 0x005245F0
	cISC4Automaton_0052A8B0 *CreateAutomatonForPlayerDrive_0052A8B0(std::vector<uint32_t> &groups);       // 0x005292F0

	char pad_0x04[0x9f8 - 4];
	std::vector<cISC4AutomataManager *> mAutomataManagers;     // +0x9F8
};

#pragma code_seg(".text$0052A8B0")
bool cSC4CitySituationManager_0052A8B0::InitiateSituationByGuid(uint32_t guid, bool forOccupant, uint32_t automataGroup)
{
	cRZAutoRefCount<cISC4CitySituationAdvice_0052A8B0> situation;
	bool result = false;
	cISC4Advisor *advisor = gAdvisorSystem_0052A8B0->GetAdvisor(0x1d);
	if (advisor)
	{
		cIGZUnknown *advice = advisor->GetAdviceByGUID(guid);
		if (advice && advice->QueryInterface(0x6beb1e8a, situation.AsPPVoid()))
		{
			std::vector<uint32_t> groups;
			if (automataGroup == 0)
				groups = situation->GetAutomataGroups();
			else
				groups.push_back(automataGroup);
			AutomatonSet_0052A8B0 automata_0052A8B0(100);
			if (GetInstancesOfGroup_0052A8B0(groups, automata_0052A8B0))
			{
				AutomatonSet_0052A8B0::iterator it;
				for (it = automata_0052A8B0.begin(); it != automata_0052A8B0.end(); ++it)
				{
					cISC4Automaton_0052A8B0 *automaton_0052A8B0 = *it;
					if (CanPlayerDrive_0052A8B0(automaton_0052A8B0))
					{
						if (forOccupant)
						{
							if (InitiateSituationForOccupant_0052A8B0(automaton_0052A8B0->AsOccupant(), situation))
							{
								result = true;
								break;
							}
						}
						else if (InitiateSituation_0052A8B0(situation, automaton_0052A8B0, false))
						{
							ActivateSituation_0052A8B0();
							result = true;
							break;
						}
					}
				}
				mAutomataManagers[0]->ReleaseAutomatonSet(reinterpret_cast<void *>(&automata_0052A8B0));
			}
			if (!result)
			{
				cRZAutoRefCount<cISC4Automaton_0052A8B0> automaton_0052A8B0(CreateAutomatonForPlayerDrive_0052A8B0(groups));
				if (automaton_0052A8B0)
				{
					if (forOccupant)
						result = InitiateSituationForOccupant_0052A8B0(automaton_0052A8B0->AsOccupant(), situation);
					else if (InitiateSituation_0052A8B0(situation, automaton_0052A8B0, false))
					{
						result = true;
						ActivateSituation_0052A8B0();
					}
					if (!result)
						automaton_0052A8B0->Remove(false);
				}
				else
					InitiateSituation_0052A8B0(situation, 0, true);
			}
		}
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// fixes-bug: the recorded draft (dec/sub12041011_0052A8B0_nm.cpp) passes the situation to slot +0x14 of the automaton_0052A8B0; AsOccupant() takes no argument, the situation is the second argument of InitiateSituationForOccupant_0052A8B0 (+0x58)
