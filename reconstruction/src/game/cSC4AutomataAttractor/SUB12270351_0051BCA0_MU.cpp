// flags: /O2 /G6
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cISC4City.h"

struct cISC4Automaton_0051BCA0;
class cISC4AutomatonController_0051BCA0_0051BCA0 : public cIGZUnknown {};

// The state data the manager keeps for one controller.
struct tControllerQInfo_0051BCA0_0051BCA0
{
	void AddAutomaton(cISC4Automaton_0051BCA0 *automaton); // 0x5184E0
};

struct cISC4AutomataControllerManager
{
	tControllerQInfo_0051BCA0_0051BCA0 *GetControllerQInfo(cISC4AutomatonController_0051BCA0_0051BCA0 *controller, bool create); // 0x51B9D0
};

extern cISC4City *DAT_00b43cec_0051BCA0;

class cSC4AutomataController_0051BCA0_0051BCA0
{
public:
	bool HandleEnterState(cISC4Automaton_0051BCA0 *automaton, uint32_t state);

	char pad_0x00[0x0c];
	cRZAutoRefCount<cISC4AutomatonController_0051BCA0_0051BCA0> controller;
};

#pragma code_seg(".text$0051BCA0")
bool cSC4AutomataController_0051BCA0_0051BCA0::HandleEnterState(cISC4Automaton_0051BCA0 *automaton, uint32_t state)
{
	if (state == 4)
	{
		tControllerQInfo_0051BCA0_0051BCA0 *info = DAT_00b43cec_0051BCA0->GetAutomataControllerManager()->GetControllerQInfo(controller, true);
		if (info)
			info->AddAutomaton(automaton);
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
