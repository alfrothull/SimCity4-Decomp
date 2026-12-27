//@@block 0054E1A0
// cSC4TrafficAutomaton_0054E1A0::UpdateCollision: stops the automaton behind a blocked tile or vehicle, lets it go again when the way is free.
#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

class cSC4TrafficAutomaton_0054E1A0;
class cISC4NetworkOccupant_0054E1A0;

class cISC4TrafficNetwork_0054E1A0
{
public:
	V16 V16 V1
	// result 0: the way is free
	virtual int CheckIntersection(cISC4NetworkOccupant_0054E1A0 *network, cSC4TrafficAutomaton_0054E1A0 *automaton, unsigned int pathKey, float &distance);   // +0x84
};

class cISC4City_0054E1A0
{
public:
	V16 V16 V4 V4
	virtual cISC4TrafficNetwork_0054E1A0 *GetTrafficNetwork();                         // +0xa0
};
extern cISC4City_0054E1A0 *DAT_00b43cec_0054E1A0;
extern float DAT_00b21c74_0054E1A0;

class cISC4PathInfo_0054E1A0
{
public:
	V4 V4 V4 V1
	virtual bool vfn_0x34(int side);                                            // +0x34
};

class cISC4Occupant_0054E1A0
{
public:
	V16 V16 V1
	virtual int GetFlags();                                             // +0x84
};

#include "gzcom.h"
#include "cRZAutoRefCount.h"

class cSC4TrafficAutomaton_0054E1A0 : public cIGZUnknown
{
public:
	V16 V4 V4 V1 V1 V1
	virtual void SetAutomataFlag_0054E1A0(int flag, int on);                                     // +0x78
	virtual bool CheckAutomataFlag(int flag);                                             // +0x7c
	V16 V4
	virtual void vfn_0xd0_0054E1A0(int state, int, float duration, int, int, int, int);  // +0xd0
	V4 V1 V1
	virtual int GetBehavior_0054E1A0();                                                     // +0xec
	V16 V16 V16 V16 V4 V4 V4
	virtual unsigned int GetPathKey_0054E1A0();                                   // +0x220
	V4
	virtual bool vfn_0x234_0054E1A0();                                                   // +0x234
	V4 V1 V1
	virtual cSC4TrafficAutomaton_0054E1A0 *FindLeader_0054E1A0();                                 // +0x250
	V4 V4 V1 V1
	virtual void SlowDownForStopLight_0054E1A0();                                                        // +0x27c
	virtual void Go_0054E1A0();                                                          // +0x280

	void UpdateCollision();

	cISC4Occupant_0054E1A0 occupant;             // +0x004
	char pad_0x008[0xb0 - 8];
	cRZAutoRefCount<cSC4TrafficAutomaton_0054E1A0> blocker;  // +0x0b0
	char pad_0x0b4[0x1ec - 0xb4];
	cRZAutoRefCount<cISC4NetworkOccupant_0054E1A0> network;       // +0x1ec
	cRZAutoRefCount<cISC4PathInfo_0054E1A0> pathInfo;  // +0x1f0
	char pad_0x1f4[3];
	unsigned char pathSides;            // +0x1f7, highest byte of the path key, low half: side
};

#pragma code_seg(".text$0054E1A0")
void cSC4TrafficAutomaton_0054E1A0::UpdateCollision()
{
	cISC4TrafficNetwork_0054E1A0 *manager = DAT_00b43cec_0054E1A0->GetTrafficNetwork();
	if (CheckAutomataFlag(8))
	{
		if (blocker && blocker->CheckAutomataFlag(1))
			blocker = FindLeader_0054E1A0();
		else if (blocker && CheckAutomataFlag(0x10))
			blocker = FindLeader_0054E1A0();
	}
	if (CheckAutomataFlag(0x800) || (!(occupant.GetFlags() & 4) && CheckAutomataFlag(0x200000)))
	{
		SetAutomataFlag_0054E1A0(0x10, 0);
		if (!blocker)
			Go_0054E1A0();
		return;
	}
	if (GetBehavior_0054E1A0() == 0xd)
		return;
	float distance = 0.0f;
	bool stop = false;
	if (!vfn_0x234_0054E1A0() && pathInfo && pathInfo->vfn_0x34(pathSides & 0xf))
		distance = 1.7f;
	else
	{
		int result = manager->CheckIntersection(network, this, GetPathKey_0054E1A0(), distance);
		if (result != 0)
		{
			SetAutomataFlag_0054E1A0(0x10, 1);
			if (CheckAutomataFlag(0x20) && result == 1)
				vfn_0xd0_0054E1A0(0xd, 0, DAT_00b21c74_0054E1A0 * 1000.0f, 0, 0, 0, 0);
			stop = true;
		}
	}
	if (!stop)
		stop = CheckAutomataFlag(0x10) && distance < 0.7f;
	if (stop)
	{
		SlowDownForStopLight_0054E1A0();
		return;
	}
	SetAutomataFlag_0054E1A0(0x10, 0);
	Go_0054E1A0();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
