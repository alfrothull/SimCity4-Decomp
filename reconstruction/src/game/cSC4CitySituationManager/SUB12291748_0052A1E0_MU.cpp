#include <hash_set>
#include <vector>
#include "cRZAutoRefCount.h"
#include "cISC4AutomataManager.h"
#include "cISC4Automaton.h"
#include "cISC4CitySituationAdvice.h"

#define SLOT(n) virtual void vfn_##n();
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)

struct cPointerHash_0052A1E0
{
	size_t operator()(cISC4Automaton *automaton) const { return reinterpret_cast<size_t>(automaton); }
};
typedef std::hash_set<cISC4Automaton *, cPointerHash_0052A1E0> cAutomatonSet_0052A1E0;

extern cISC4AutomataManager *gVehicleManager_0052A1E0;   // 0x00B43D44

class cSC4CitySituationManager_0052A1E0
{
public:
	SLOT4(0x0) SLOT4(0x1) SLOT4(0x2) SLOT4(0x3) SLOT4(0x4) SLOT4(0x5) SLOT(0x60) SLOT(0x64) SLOT(0x68) SLOT(0x6c)
	char pad_0x004[0xa04];
	cAutomatonSet_0052A1E0 trackedAutomata;                      // +0xa08
	bool GetInstancesOfGroup(const std::vector<unsigned> &groups, cAutomatonSet_0052A1E0 &automata);   // 0x00525640
	__forceinline bool IsIdle(cISC4Automaton *automaton)
	{
		if (automaton && automaton->CheckAutomataFlag(2) && !automaton->CheckAutomataFlag(1) && !automaton->CheckAutomataFlag(0x8000000)
			&& !automaton->CheckAutomataFlag(0x10000000))
		{
			int behavior = reinterpret_cast<int>(automaton->GetBehavior());
			return behavior != 0x34 && behavior != 0x14;
		}
		return false;
	}
	cRZAutoRefCount<cISC4Automaton> PickAutomaton(cISC4CitySituationAdvice *situation);
};
#pragma code_seg(".text$0052A1E0")
// Picks an automaton of the situation's group that is not in use by another situation.
cRZAutoRefCount<cISC4Automaton> cSC4CitySituationManager_0052A1E0::PickAutomaton(cISC4CitySituationAdvice *situation)
{
	cRZAutoRefCount<cISC4Automaton> result;
	cAutomatonSet_0052A1E0 candidates(100);
	const std::vector<unsigned> *groups = situation->GetAutomataGroups();
	GetInstancesOfGroup(*groups, candidates);
	cAutomatonSet_0052A1E0::iterator it;
	for (it = candidates.begin(); it != candidates.end(); ++it)
	{
		cISC4Automaton *automaton = *it;
		if (IsIdle(automaton) && trackedAutomata.count(automaton) == 0)
		{
			result = automaton;
			break;
		}
	}
	gVehicleManager_0052A1E0->ReleaseAutomatonSet(reinterpret_cast<void *>(&candidates));
	return result;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
