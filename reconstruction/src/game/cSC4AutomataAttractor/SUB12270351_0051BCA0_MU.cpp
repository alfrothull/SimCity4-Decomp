// flags: /O2 /G6
#include "gzcom.h"
#include "cRZAutoRefCount.h"

struct cISC4Automaton_0051BCA0;
class cISC4AutomatonController_0051BCA0_0051BCA0 : public cIGZUnknown {};

// The state data the manager keeps for one controller.
struct tControllerQInfo_0051BCA0_0051BCA0
{
	void AddAutomaton(cISC4Automaton_0051BCA0 *automaton); // 0x5184E0
};

struct cSC4AutomataControllerManager_0051BCA0_0051BCA0
{
	tControllerQInfo_0051BCA0_0051BCA0 *GetControllerQInfo(cISC4AutomatonController_0051BCA0_0051BCA0 *controller, bool create); // 0x51B9D0
};

class cISC4City_0051BCA0_0051BCA0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0051BCA0() = 0;
	virtual void vfn_0x10_0051BCA0() = 0;
	virtual void vfn_0x14_0051BCA0() = 0;
	virtual void vfn_0x18_0051BCA0() = 0;
	virtual void vfn_0x1c_0051BCA0() = 0;
	virtual void vfn_0x20_0051BCA0() = 0;
	virtual void vfn_0x24_0051BCA0() = 0;
	virtual void vfn_0x28_0051BCA0() = 0;
	virtual void vfn_0x2c_0051BCA0() = 0;
	virtual void vfn_0x30_0051BCA0() = 0;
	virtual void vfn_0x34_0051BCA0() = 0;
	virtual void vfn_0x38_0051BCA0() = 0;
	virtual void vfn_0x3c_0051BCA0() = 0;
	virtual void vfn_0x40_0051BCA0() = 0;
	virtual void vfn_0x44_0051BCA0() = 0;
	virtual void vfn_0x48_0051BCA0() = 0;
	virtual void vfn_0x4c_0051BCA0() = 0;
	virtual void vfn_0x50_0051BCA0() = 0;
	virtual void vfn_0x54_0051BCA0() = 0;
	virtual void vfn_0x58_0051BCA0() = 0;
	virtual void vfn_0x5c_0051BCA0() = 0;
	virtual void vfn_0x60_0051BCA0() = 0;
	virtual void vfn_0x64_0051BCA0() = 0;
	virtual void vfn_0x68_0051BCA0() = 0;
	virtual void vfn_0x6c_0051BCA0() = 0;
	virtual void vfn_0x70_0051BCA0() = 0;
	virtual void vfn_0x74_0051BCA0() = 0;
	virtual void vfn_0x78_0051BCA0() = 0;
	virtual void vfn_0x7c_0051BCA0() = 0;
	virtual void vfn_0x80_0051BCA0() = 0;
	virtual void vfn_0x84_0051BCA0() = 0;
	virtual void vfn_0x88_0051BCA0() = 0;
	virtual void vfn_0x8c_0051BCA0() = 0;
	virtual void vfn_0x90_0051BCA0() = 0;
	virtual void vfn_0x94_0051BCA0() = 0;
	virtual void vfn_0x98_0051BCA0() = 0;
	virtual void vfn_0x9c_0051BCA0() = 0;
	virtual void vfn_0xa0_0051BCA0() = 0;
	virtual void vfn_0xa4_0051BCA0() = 0;
	virtual void vfn_0xa8_0051BCA0() = 0;
	virtual void vfn_0xac_0051BCA0() = 0;
	virtual void vfn_0xb0_0051BCA0() = 0;
	virtual void vfn_0xb4_0051BCA0() = 0;
	virtual void vfn_0xb8_0051BCA0() = 0;
	virtual cSC4AutomataControllerManager_0051BCA0_0051BCA0 *GetAutomataControllerManager() = 0; // +0xbc
};

extern cISC4City_0051BCA0_0051BCA0 *DAT_00b43cec_0051BCA0;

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
