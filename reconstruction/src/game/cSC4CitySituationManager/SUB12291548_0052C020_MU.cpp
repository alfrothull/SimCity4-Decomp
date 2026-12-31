#include <hash_set>
#include "cRZAutoRefCount.h"
#include "cISC4Automaton.h"
#include "cISC4CitySituationAdvice.h"
#include "cISC4Occupant.h"
struct AutomatonHash_0052C020 { size_t operator()(const cISC4Automaton *automaton) const { return (size_t)automaton; } };
struct cSC4CitySituationManager_0052C020
{
	char pad_0x000[0x9f4];
	cRZAutoRefCount<cISC4CitySituationAdvice> situation;        // +0x9f4
	char pad_0x9f8[0xa08 - 0x9f8];
	std::hash_set<cISC4Automaton *, AutomatonHash_0052C020> trackedAutomata;   // +0xa08
	char pad_0xa1c[0xa48 - 0xa1c];
	int status;                                                 // +0xa48
	cRZAutoRefCount<cISC4Automaton> activeAutomaton;            // +0xa4c
	cRZAutoRefCount<cISC4Occupant> targetOccupant;              // +0xa50
	bool ChooseNextTarget();                                    // 0x52BBC0
	void HandleStatusChanged(int newStatus);                    // 0x524C40
	void UntrackAutomaton(cISC4Automaton *automaton);           // 0x52A830
	void HandleRemoveAutomaton(cISC4Automaton *automaton);
};
#pragma code_seg(".text$0052C020")
void cSC4CitySituationManager_0052C020::HandleRemoveAutomaton(cISC4Automaton *automaton)
{
	if (automaton)
		automaton->SetAutomataFlag(0x10000000, true);
	if (situation)
	{
		int newStatus = status;
		if (automaton == activeAutomaton)
			newStatus = 2;
		else if (automaton->AsOccupant() == targetOccupant)
		{
			switch (situation->GetSuccessCondition())
			{
			case 1:
				if (!ChooseNextTarget())
					newStatus = 1;
				break;
			case 3:   // (its own copy of the body was found by trying: with shared labels one load moves)
				if (!ChooseNextTarget())
					newStatus = 1;
				break;
			default:
				newStatus = 2;
				break;
			}
		}
		HandleStatusChanged(newStatus);
	}
	if (trackedAutomata.count(automaton))
		UntrackAutomaton(automaton);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
