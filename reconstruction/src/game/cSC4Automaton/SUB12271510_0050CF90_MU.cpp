//@@block 0050CF90
// cSC4Automaton_0050CF90::DoRandomWalkTick (slot +0x1c4): an automaton without a goal walks for a while, turns by a random angle
// now and then, and stands idle between two walks.
#include <math.h>
#include "gzcom.h"
#include "cRZString.h"
#pragma intrinsic(sqrt, fabs, sin, cos, atan2)
#include "cS3DVector3.h"
#include "cRZRandom.h"
#include "cISC4City.h"

extern const float DAT_00b09978_0050CF90;   // 1.0f

inline void Normalize(cS3DVector3 &v)
{
	float inverse = DAT_00b09978_0050CF90 / v.Length();
	v.x *= inverse;
	v.y *= inverse;
	v.z *= inverse;
}

class cISC4TrafficNetwork : public cIGZUnknown
{
public:
	virtual void vfn_0xc_0050CF90() = 0; virtual void vfn_0x10_0050CF90() = 0; virtual void vfn_0x14_0050CF90() = 0; virtual void vfn_0x18_0050CF90() = 0;
	virtual void vfn_0x1c_0050CF90() = 0; virtual void vfn_0x20_0050CF90() = 0; virtual void vfn_0x24_0050CF90() = 0; virtual void vfn_0x28_0050CF90() = 0;
	virtual void vfn_0x2c_0050CF90() = 0; virtual void vfn_0x30_0050CF90() = 0; virtual void vfn_0x34_0050CF90() = 0; virtual void vfn_0x38_0050CF90() = 0;
	virtual void vfn_0x3c_0050CF90() = 0; virtual void vfn_0x40_0050CF90() = 0; virtual void vfn_0x44_0050CF90() = 0;
	virtual float GetRoadAltitude(float x, float z) = 0;   // +0x48
	virtual void vfn_0x4c_0050CF90() = 0; virtual void vfn_0x50_0050CF90() = 0; virtual void vfn_0x54_0050CF90() = 0; virtual void vfn_0x58_0050CF90() = 0;
	virtual void vfn_0x5c_0050CF90() = 0; virtual void vfn_0x60_0050CF90() = 0; virtual void vfn_0x64_0050CF90() = 0; virtual void vfn_0x68_0050CF90() = 0;
	virtual void vfn_0x6c_0050CF90() = 0; virtual void vfn_0x70_0050CF90() = 0; virtual void vfn_0x74_0050CF90() = 0; virtual void vfn_0x78_0050CF90() = 0;
	virtual void vfn_0x7c_0050CF90() = 0; virtual void vfn_0x80_0050CF90() = 0; virtual void vfn_0x84_0050CF90() = 0; virtual void vfn_0x88_0050CF90() = 0;
	virtual void vfn_0x8c_0050CF90() = 0; virtual void vfn_0x90_0050CF90() = 0; virtual void vfn_0x94_0050CF90() = 0; virtual void vfn_0x98_0050CF90() = 0;
	virtual void vfn_0x9c_0050CF90() = 0; virtual void vfn_0xa0_0050CF90() = 0; virtual void vfn_0xa4_0050CF90() = 0; virtual void vfn_0xa8_0050CF90() = 0;
	virtual void vfn_0xac_0050CF90() = 0;
	virtual void ConstrainVectorToNetworkTile(const cS3DVector3 &from, const cS3DVector3 &to, uint32_t type) = 0;   // +0xb0
};
extern cISC4City *DAT_00b43cec_0050CF90;

extern cRZRandomSuper DAT_00b21d78_0050CF90;

// A value that moves from start to target over the duration.
struct cTimedValue_0050CF90
{
	float start;
	float target;
	float duration;
	float elapsed;
	float GetCurrent();   // 0x004FA960
};

struct tRandomWalkParams_0050CF90
{
	char pad_0x00[0x50];
	float turnTimeMin;    // +0x50
	float turnTimeMax;    // +0x54
	float turnRange;      // +0x58, in turns
	float turnMinimum;    // +0x5c, in turns
	char pad_0x60[8];
	float walkTimeMin;    // +0x68, 1e-05 means that the automaton never stops
	float walkTimeMax;    // +0x6c
	float idleTimeMin;    // +0x70
	float idleTimeMax;    // +0x74
	int idleArgument;     // +0x78
};
struct tRandomWalkState_0050CF90
{
	char pad_0x00[0x1c];
	int walkArgument;             // +0x1c
	int field_0x20;
	tRandomWalkParams_0050CF90 *params;    // +0x24
	cS3DVector3 direction;        // +0x28
	float turnTime;               // +0x34, seconds to the next turn
	float stateTime;              // +0x38, positive: walking, negative: standing
	bool isIdle;                  // +0x3c, the idle animation runs
};
extern tRandomWalkParams_0050CF90 DAT_00b09988_0050CF90;           // default parameters
static const char *kIdleAnimation = "idle";      // 0x00B09954, used only here

class cISC4Automaton_0050CF90 : public cIGZUnknown
{
public:
	virtual void vfn_0xc_0050CF90() = 0; virtual void vfn_0x10_0050CF90() = 0; virtual void vfn_0x14_0050CF90() = 0; virtual void vfn_0x18_0050CF90() = 0;
	virtual void vfn_0x1c_0050CF90() = 0; virtual void vfn_0x20_0050CF90() = 0; virtual void vfn_0x24_0050CF90() = 0; virtual void vfn_0x28_0050CF90() = 0;
	virtual void vfn_0x2c_0050CF90() = 0; virtual void vfn_0x30_0050CF90() = 0; virtual void vfn_0x34_0050CF90() = 0; virtual void vfn_0x38_0050CF90() = 0;
	virtual void vfn_0x3c_0050CF90() = 0;
	virtual void MoveTo(const cS3DVector3 &position, const cS3DVector3 &direction) = 0;   // +0x40
	virtual void vfn_0x44_0050CF90() = 0; virtual void vfn_0x48_0050CF90() = 0;
	virtual void vfn_0x4c_0050CF90(int) = 0;   // +0x4c
	virtual void vfn_0x50_0050CF90() = 0;
	virtual void PlayAnimByName_0050CF90(const cRZString &name) = 0;   // +0x54
	virtual void vfn_0x58_0050CF90() = 0; virtual void vfn_0x5c_0050CF90() = 0; virtual void vfn_0x60_0050CF90() = 0; virtual void vfn_0x64_0050CF90() = 0;
	virtual void vfn_0x68_0050CF90() = 0; virtual void vfn_0x6c_0050CF90() = 0; virtual void vfn_0x70_0050CF90() = 0; virtual void vfn_0x74_0050CF90() = 0;
	virtual void vfn_0x78_0050CF90() = 0;
	virtual bool CheckAutomataFlag_0050CF90(uint32_t flag) = 0;   // +0x7c
	virtual void vfn_0x80_0050CF90() = 0; virtual void vfn_0x84_0050CF90() = 0;
	virtual float GetCurrentSpeed_0050CF90() = 0;   // +0x88
	virtual void vfn_0x8c_0050CF90() = 0;
	virtual void vfn_0x90_0050CF90(int, int) = 0;   // +0x90
	virtual void vfn_0x94_0050CF90() = 0; virtual void vfn_0x98_0050CF90() = 0; virtual void vfn_0x9c_0050CF90() = 0; virtual void vfn_0xa0_0050CF90() = 0;
	virtual void vfn_0xa4_0050CF90() = 0; virtual void vfn_0xa8_0050CF90() = 0; virtual void vfn_0xac_0050CF90() = 0; virtual void vfn_0xb0_0050CF90() = 0;
	virtual void vfn_0xb4_0050CF90() = 0; virtual void vfn_0xb8_0050CF90() = 0; virtual void vfn_0xbc_0050CF90() = 0; virtual void vfn_0xc0_0050CF90() = 0;
	virtual void vfn_0xc4_0050CF90() = 0; virtual void vfn_0xc8_0050CF90() = 0; virtual void vfn_0xcc_0050CF90() = 0; virtual void vfn_0xd0_0050CF90() = 0;
	virtual void vfn_0xd4_0050CF90() = 0; virtual void vfn_0xd8_0050CF90() = 0; virtual void vfn_0xdc_0050CF90() = 0;
	virtual tRandomWalkState_0050CF90 *GetState_0050CF90() = 0;   // +0xe0
	virtual void vfn_0xe4_0050CF90() = 0; virtual void vfn_0xe8_0050CF90() = 0; virtual void vfn_0xec_0050CF90() = 0; virtual void vfn_0xf0_0050CF90() = 0;
	virtual void vfn_0xf4_0050CF90() = 0; virtual void vfn_0xf8_0050CF90() = 0; virtual void vfn_0xfc_0050CF90() = 0; virtual void vfn_0x100_0050CF90() = 0;
	virtual void vfn_0x104_0050CF90() = 0; virtual void vfn_0x108_0050CF90() = 0; virtual void vfn_0x10c_0050CF90() = 0; virtual void vfn_0x110_0050CF90() = 0;
	virtual void vfn_0x114_0050CF90() = 0; virtual void vfn_0x118_0050CF90() = 0; virtual void vfn_0x11c_0050CF90() = 0; virtual void vfn_0x120_0050CF90() = 0;
	virtual void vfn_0x124_0050CF90() = 0; virtual void vfn_0x128_0050CF90() = 0; virtual void vfn_0x12c_0050CF90() = 0; virtual void vfn_0x130_0050CF90() = 0;
	virtual void vfn_0x134_0050CF90() = 0; virtual void vfn_0x138_0050CF90() = 0; virtual void vfn_0x13c_0050CF90() = 0; virtual void vfn_0x140_0050CF90() = 0;
	virtual void vfn_0x144_0050CF90() = 0; virtual void vfn_0x148_0050CF90() = 0; virtual void vfn_0x14c_0050CF90() = 0;
	virtual void vfn_0x150_0050CF90(tRandomWalkParams_0050CF90 *params) = 0;   // +0x150
	virtual void vfn_0x154_0050CF90() = 0; virtual void vfn_0x158_0050CF90() = 0; virtual void vfn_0x15c_0050CF90() = 0; virtual void vfn_0x160_0050CF90() = 0;
	virtual void vfn_0x164_0050CF90() = 0; virtual void vfn_0x168_0050CF90() = 0; virtual void vfn_0x16c_0050CF90() = 0; virtual void vfn_0x170_0050CF90() = 0;
	virtual void vfn_0x174_0050CF90() = 0; virtual void vfn_0x178_0050CF90() = 0; virtual void vfn_0x17c_0050CF90() = 0; virtual void vfn_0x180_0050CF90() = 0;
	virtual void vfn_0x184_0050CF90() = 0; virtual void vfn_0x188_0050CF90() = 0; virtual void vfn_0x18c_0050CF90() = 0; virtual void vfn_0x190_0050CF90() = 0;
	virtual void vfn_0x194_0050CF90() = 0; virtual void vfn_0x198_0050CF90() = 0; virtual void vfn_0x19c_0050CF90() = 0; virtual void vfn_0x1a0_0050CF90() = 0;
	virtual void vfn_0x1a4_0050CF90() = 0;   // +0x1a4
	virtual void vfn_0x1a8_0050CF90() = 0; virtual void vfn_0x1ac_0050CF90() = 0; virtual void vfn_0x1b0_0050CF90() = 0; virtual void vfn_0x1b4_0050CF90() = 0;
	virtual void vfn_0x1b8_0050CF90() = 0; virtual void vfn_0x1bc_0050CF90() = 0; virtual void vfn_0x1c0_0050CF90() = 0;
	virtual bool DoRandomWalkTick(float elapsed) = 0;   // +0x1c4
	virtual void vfn_0x1c8_0050CF90() = 0; virtual void vfn_0x1cc_0050CF90() = 0; virtual void vfn_0x1d0_0050CF90() = 0; virtual void vfn_0x1d4_0050CF90() = 0;
	virtual void vfn_0x1d8_0050CF90() = 0; virtual void vfn_0x1dc_0050CF90() = 0; virtual void vfn_0x1e0_0050CF90() = 0; virtual void vfn_0x1e4_0050CF90() = 0;
	virtual void vfn_0x1e8_0050CF90() = 0; virtual void vfn_0x1ec_0050CF90() = 0; virtual void vfn_0x1f0_0050CF90() = 0;
	virtual float GetSpeedModifier_0050CF90() = 0;   // +0x1f4
};

class cSC4Automaton_0050CF90 : public cISC4Automaton_0050CF90
{
public:
	virtual bool DoRandomWalkTick(float elapsed);

private:
	char pad_0x04[0x3c];
	cS3DVector3 position;      // +0x40
	cS3DVector3 destination;   // +0x4c
	cS3DVector3 direction;     // +0x58
	char pad_0x64[0x40];
	cS3DVector3 field_0xa4;    // added to the walking direction
	char pad_0xb0[0xf0];
	cTimedValue_0050CF90 currentSpeed;  // +0x1a0
};

#pragma code_seg(".text$0050CF90")
bool cSC4Automaton_0050CF90::DoRandomWalkTick(float elapsed)
{
	tRandomWalkState_0050CF90 *walk = GetState_0050CF90();
	tRandomWalkParams_0050CF90 *params = walk->params;
	if (!params)
		params = &DAT_00b09988_0050CF90;
	float seconds = elapsed * 0.001f;
	if (walk->stateTime < 0.0f)
	{
		walk->stateTime += seconds;
		if (walk->stateTime >= 0.0f)
		{
			walk->stateTime = (float)DAT_00b21d78_0050CF90.RandomDoubleRangeUniform(params->walkTimeMin, params->walkTimeMax);
			vfn_0x150_0050CF90(params);
			walk->isIdle = false;
			vfn_0x4c_0050CF90(walk->walkArgument);
		}
		else if (!walk->isIdle && GetCurrentSpeed_0050CF90() < 0.01f)
		{
			walk->isIdle = true;
			cRZString name(kIdleAnimation);
			PlayAnimByName_0050CF90(name);
		}
	}
	else
	{
		if (!(fabs(params->walkTimeMin - 1e-05f) < 0.0001f))
		{
			walk->stateTime -= seconds;
			if (walk->stateTime <= 0.0f)
			{
				walk->stateTime = (float)-DAT_00b21d78_0050CF90.RandomDoubleRangeUniform(params->idleTimeMin, params->idleTimeMax);
				vfn_0x90_0050CF90(0, params->idleArgument);
				return true;
			}
		}
		walk->turnTime -= seconds;
		while (walk->turnTime <= 0.0f)
		{
			walk->turnTime += (float)DAT_00b21d78_0050CF90.RandomDoubleRangeUniform(params->turnTimeMin, params->turnTimeMax);
			float angle = (float)atan2(walk->direction[2], walk->direction[0]);
			float turn = (float)DAT_00b21d78_0050CF90.RandomDoubleRangeUniform(-params->turnRange - 1e-05, params->turnRange + 1e-05);
			angle += turn * 6.2831855f;
			if (turn < 0.0f)
				angle = angle - params->turnMinimum * 6.2831855f;
			else
				angle = angle + params->turnMinimum * 6.2831855f;
			walk->direction.Set((float)cos(angle), 0.0f, (float)sin(angle));
		}

		cS3DVector3 newDirection = walk->direction;
		if (!CheckAutomataFlag_0050CF90(0x4000))
			newDirection += field_0xa4;
		cS3DVector3 newPosition = position;
		newDirection = newDirection * (elapsed * 0.002f) + direction;
		Normalize(newDirection);
		newPosition += newDirection * currentSpeed.GetCurrent() * GetSpeedModifier_0050CF90() * elapsed;
		cISC4TrafficNetwork *trafficNetwork = DAT_00b43cec_0050CF90->GetTrafficNetwork();
		if (!CheckAutomataFlag_0050CF90(0x20000))
			trafficNetwork->ConstrainVectorToNetworkTile(position, newPosition, 0xc49);
		else if (!CheckAutomataFlag_0050CF90(0x40000))
			newPosition[1] = trafficNetwork->GetRoadAltitude(newPosition[0], newPosition[2]);
		MoveTo(newPosition, newDirection);
		if (!CheckAutomataFlag_0050CF90(0x4000))
			vfn_0x1a4_0050CF90();
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
