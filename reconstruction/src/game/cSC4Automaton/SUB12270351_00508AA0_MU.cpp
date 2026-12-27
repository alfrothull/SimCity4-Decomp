#include <vector>
#include "gzcom.h"

class cSC4Automaton_00508AA0;

class cIAutomatonStateHandler_00508AA0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00508AA0() = 0;
	virtual void vfn_0x10_00508AA0() = 0;
	virtual void vfn_0x14_00508AA0() = 0;
	virtual void vfn_0x18_00508AA0() = 0;
	virtual void vfn_0x1c_00508AA0() = 0;
	virtual void vfn_0x20_00508AA0() = 0;
	virtual void vfn_0x24_00508AA0() = 0;
	virtual void vfn_0x28_00508AA0() = 0;
	virtual void vfn_0x2c_00508AA0() = 0;
	virtual void vfn_0x30_00508AA0() = 0;
	virtual void vfn_0x34_00508AA0() = 0;
	virtual void vfn_0x38_00508AA0() = 0;
	virtual void vfn_0x3c_00508AA0() = 0;
	virtual void vfn_0x40_00508AA0() = 0;
	virtual void vfn_0x44_00508AA0() = 0;
	virtual void vfn_0x48_00508AA0() = 0;
	virtual void vfn_0x4c_00508AA0() = 0;
	virtual void vfn_0x50_00508AA0() = 0;
	virtual void vfn_0x54_00508AA0() = 0;
	virtual void vfn_0x58_00508AA0() = 0;
	virtual void vfn_0x5c_00508AA0() = 0;
	virtual void vfn_0x60_00508AA0() = 0;
	virtual void vfn_0x64_00508AA0() = 0;
	virtual void vfn_0x68_00508AA0() = 0;
	virtual void vfn_0x6c_00508AA0() = 0;
	virtual bool DoStateTick(cSC4Automaton_00508AA0 *automaton, int state, float elapsed) = 0;   // +0x70
};

class cISC4Automaton_00508AA0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00508AA0() = 0;
	virtual void vfn_0x10_00508AA0() = 0;
	virtual void vfn_0x14_00508AA0() = 0;
	virtual void vfn_0x18_00508AA0() = 0;
	virtual void vfn_0x1c_00508AA0() = 0;
	virtual void vfn_0x20_00508AA0() = 0;
	virtual void vfn_0x24_00508AA0() = 0;
	virtual void vfn_0x28_00508AA0() = 0;
	virtual void vfn_0x2c_00508AA0() = 0;
	virtual void vfn_0x30_00508AA0() = 0;
	virtual void vfn_0x34_00508AA0(int) = 0;
	virtual void vfn_0x38_00508AA0() = 0;
	virtual void vfn_0x3c_00508AA0() = 0;
	virtual void vfn_0x40_00508AA0() = 0;
	virtual void vfn_0x44_00508AA0() = 0;
	virtual void vfn_0x48_00508AA0() = 0;
	virtual void vfn_0x4c_00508AA0() = 0;
	virtual void vfn_0x50_00508AA0() = 0;
	virtual void vfn_0x54_00508AA0() = 0;
	virtual void vfn_0x58_00508AA0() = 0;
	virtual void vfn_0x5c_00508AA0() = 0;
	virtual void vfn_0x60_00508AA0() = 0;
	virtual void vfn_0x64_00508AA0() = 0;
	virtual void vfn_0x68_00508AA0() = 0;
	virtual void vfn_0x6c_00508AA0() = 0;
	virtual void vfn_0x70_00508AA0() = 0;
	virtual void vfn_0x74_00508AA0() = 0;
	virtual void vfn_0x78_00508AA0() = 0;
	virtual void vfn_0x7c_00508AA0() = 0;
	virtual void vfn_0x80_00508AA0() = 0;
	virtual void vfn_0x84_00508AA0() = 0;
	virtual void vfn_0x88_00508AA0() = 0;
	virtual void vfn_0x8c_00508AA0() = 0;
	virtual void vfn_0x90_00508AA0() = 0;
	virtual void vfn_0x94_00508AA0() = 0;
	virtual void vfn_0x98_00508AA0() = 0;
	virtual void vfn_0x9c_00508AA0() = 0;
	virtual void vfn_0xa0_00508AA0() = 0;
	virtual void vfn_0xa4_00508AA0() = 0;
	virtual void vfn_0xa8_00508AA0() = 0;
	virtual void vfn_0xac_00508AA0() = 0;
	virtual void vfn_0xb0_00508AA0() = 0;
	virtual void vfn_0xb4_00508AA0() = 0;
	virtual void vfn_0xb8_00508AA0() = 0;
	virtual void vfn_0xbc_00508AA0() = 0;
	virtual void vfn_0xc0_00508AA0() = 0;
	virtual void vfn_0xc4_00508AA0() = 0;
	virtual void vfn_0xc8_00508AA0() = 0;
	virtual void vfn_0xcc_00508AA0() = 0;
	virtual void vfn_0xd0_00508AA0() = 0;
	virtual void PopState_00508AA0() = 0;   // +0xd4
	virtual void vfn_0xd8_00508AA0() = 0;
	virtual void vfn_0xdc_00508AA0() = 0;
	virtual void vfn_0xe0_00508AA0() = 0;
	virtual void vfn_0xe4_00508AA0() = 0;
	virtual void vfn_0xe8_00508AA0() = 0;
	virtual void vfn_0xec_00508AA0() = 0;
	virtual void vfn_0xf0_00508AA0() = 0;
	virtual void vfn_0xf4_00508AA0() = 0;
	virtual void vfn_0xf8_00508AA0() = 0;
	virtual void vfn_0xfc_00508AA0() = 0;
	virtual void vfn_0x100_00508AA0() = 0;
	virtual void vfn_0x104_00508AA0() = 0;
	virtual void vfn_0x108_00508AA0() = 0;
	virtual void vfn_0x10c_00508AA0() = 0;
	virtual void vfn_0x110_00508AA0() = 0;
	virtual void vfn_0x114_00508AA0() = 0;
	virtual void vfn_0x118_00508AA0() = 0;
	virtual void vfn_0x11c_00508AA0() = 0;
	virtual void vfn_0x120_00508AA0() = 0;
	virtual void vfn_0x124_00508AA0() = 0;
	virtual void vfn_0x128_00508AA0() = 0;
	virtual void vfn_0x12c_00508AA0() = 0;
	virtual void vfn_0x130_00508AA0() = 0;
	virtual void vfn_0x134_00508AA0() = 0;
	virtual void vfn_0x138_00508AA0() = 0;
	virtual void vfn_0x13c_00508AA0() = 0;
	virtual void vfn_0x140_00508AA0() = 0;
	virtual void vfn_0x144_00508AA0() = 0;
	virtual void vfn_0x148_00508AA0() = 0;
	virtual void vfn_0x14c_00508AA0() = 0;
	virtual void vfn_0x150_00508AA0() = 0;
	virtual bool vfn_0x154_00508AA0() = 0;
	virtual void vfn_0x158_00508AA0() = 0;
	virtual void vfn_0x15c_00508AA0() = 0;
	virtual void vfn_0x160_00508AA0() = 0;
	virtual void vfn_0x164_00508AA0() = 0;
	virtual void vfn_0x168_00508AA0() = 0;
	virtual void vfn_0x16c_00508AA0() = 0;
	virtual void vfn_0x170_00508AA0() = 0;
	virtual void vfn_0x174_00508AA0() = 0;
	virtual void vfn_0x178_00508AA0() = 0;
	virtual void vfn_0x17c_00508AA0() = 0;
	virtual void vfn_0x180_00508AA0() = 0;
	virtual void vfn_0x184_00508AA0() = 0;
	virtual void vfn_0x188_00508AA0() = 0;
	virtual void vfn_0x18c_00508AA0() = 0;
	virtual void vfn_0x190_00508AA0() = 0;
	virtual void vfn_0x194_00508AA0() = 0;
	virtual void vfn_0x198_00508AA0() = 0;
	virtual void vfn_0x19c_00508AA0() = 0;
	virtual void vfn_0x1a0_00508AA0() = 0;
	virtual void vfn_0x1a4_00508AA0() = 0;
	virtual void vfn_0x1a8_00508AA0() = 0;
	virtual void vfn_0x1ac_00508AA0() = 0;
	virtual void vfn_0x1b0_00508AA0() = 0;
	virtual void vfn_0x1b4_00508AA0() = 0;
	virtual void vfn_0x1b8_00508AA0() = 0;
	virtual void vfn_0x1bc_00508AA0() = 0;
	virtual bool DoIdleTick_00508AA0(float elapsed) = 0;
	virtual bool DoRandomWalkTick_00508AA0(float elapsed) = 0;
	virtual bool DoPlopJumpTick_00508AA0(float elapsed) = 0;
	virtual bool DoPlayerDriveTick_00508AA0(float elapsed) = 0;
	virtual bool DoBumpedTick_00508AA0(float elapsed) = 0;
	virtual bool DoMagnetTick_00508AA0(float elapsed) = 0;
	virtual bool DoScriptedTick_00508AA0(float elapsed) = 0;
	virtual bool DoAttachAnimTick_00508AA0(float elapsed) = 0;
	virtual bool DoCollideTick_00508AA0(float elapsed) = 0;
	virtual void vfn_0x1e4_00508AA0() = 0;
	virtual void vfn_0x1e8_00508AA0() = 0;
	virtual void vfn_0x1ec_00508AA0() = 0;
	virtual void vfn_0x1f0_00508AA0() = 0;
};

class cSC4Automaton_00508AA0 : public cISC4Automaton_00508AA0
{
public:
	bool DoStateTick(float elapsed);

private:
	struct State
	{
		int field_0x00;
		int id;
		cIAutomatonStateHandler_00508AA0 *handler;
		int field_0x0c;
		float timeLeft;   // the state ends when this drops below 0
	};

	char pad_0x04[0xb0];
	std::vector<State *> states;   // +0xb4
};

#pragma code_seg(".text$00508AA0")
bool cSC4Automaton_00508AA0::DoStateTick(float elapsed)
{
	bool handled = false;
	if (!states.empty())
	{
		State *state = states.back();
		if (state->timeLeft > 0.0f)
		{
			state->timeLeft -= elapsed;
			if (state->timeLeft < 0.0f)
			{
				PopState_00508AA0();
				if (states.empty())
					return true;
				state = states.back();
			}
		}
		if (state->handler)
			handled = state->handler->DoStateTick(this, state->id, elapsed);
		if (!handled)
		{
			switch (state->id)
			{
			case 1:
				if (!vfn_0x154_00508AA0())
					vfn_0x34_00508AA0(0);
				handled = true;
				break;
			case 7:
				handled = DoIdleTick_00508AA0(elapsed);
				break;
			case 11:
				handled = DoRandomWalkTick_00508AA0(elapsed);
				break;
			case 15:
				handled = DoPlopJumpTick_00508AA0(elapsed);
				break;
			case 16:
				handled = DoPlayerDriveTick_00508AA0(elapsed);
				break;
			case 20:
				handled = DoCollideTick_00508AA0(elapsed);
				break;
			case 18:
				handled = DoMagnetTick_00508AA0(elapsed);
				break;
			case 10:
				handled = DoScriptedTick_00508AA0(elapsed);
				break;
			case 19:
				handled = DoAttachAnimTick_00508AA0(elapsed);
				break;
			}
		}
	}
	return handled;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
