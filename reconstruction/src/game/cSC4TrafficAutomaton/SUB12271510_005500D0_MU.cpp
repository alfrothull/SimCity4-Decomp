#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vfn_,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

#include "cRZAutoRefCount.h"
#include "cISC4City.h"

class cSC4TrafficAutomaton_005500D0;
class cISC4NetworkOccupant_005500D0;

class cISC4TrafficNetwork
{
public:
	V16 V16 V1
	virtual int CheckIntersection(cISC4NetworkOccupant_005500D0 *network, cSC4TrafficAutomaton_005500D0 *automaton, unsigned int pathKey, float &distance);   // +0x84
};
extern cISC4City *DAT_00b43cec_005500D0;

struct StopRecord_005500D0 { char pad_0x00[0x10]; float stopSignTime; };   // time left at the stop sign

class cSC4TrafficAutomaton_005500D0
{
public:
	V16 V4 V4 V4 V1 V1
	virtual void SetAutomataFlag_005500D0(int flag, int on);       // +0x78
	virtual bool CheckAutomataFlag_005500D0(unsigned int flag);    // +0x7c
	V16 V4 V1
	virtual void vfn_0xd4_005500D0();
	V64 V16 V1 V1
	virtual unsigned int GetPathKey_005500D0();            // +0x220
	V16 V4 V1 V1 V1
	virtual void ReturnToDefaultSpeed_005500D0();          // +0x280

	char pad_0x04[0xb8 - 4];
	StopRecord_005500D0 **recordsEnd;                      // +0xb8, end of a vector of pointers
	char pad_0xbc[0x1ec - 0xbc];
	cRZAutoRefCount<cISC4NetworkOccupant_005500D0> mNetwork;               // +0x1ec

	float GetTimeScale_005500D0();                         // 0x505ab0
	bool DoStopSignTick(float dt);
};

#pragma code_seg(".text$005500D0")
bool cSC4TrafficAutomaton_005500D0::DoStopSignTick(float dt)
{
	StopRecord_005500D0 *record = recordsEnd[-1];
	if (record->stopSignTime > 0.0f)
	{
		if (!CheckAutomataFlag_005500D0(0x20))
			return false;
		if ((record->stopSignTime -= GetTimeScale_005500D0() * dt) > 0.0f)
			return true;
	}
	ReturnToDefaultSpeed_005500D0();
	SetAutomataFlag_005500D0(0x20, 0);
	SetAutomataFlag_005500D0(0x10, 0);
	cISC4TrafficNetwork *manager = DAT_00b43cec_005500D0->GetTrafficNetwork();
	float distance;
	if (!manager->CheckIntersection(mNetwork, this, GetPathKey_005500D0(), distance))
		vfn_0xd4_005500D0();
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
