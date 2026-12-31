#include "cS3DVector3.h"
#include "cISC4Automaton.h"

extern const float DAT_00b227cc_0051BB60;    // the "unset" component of this translation unit

inline float Max(float a, float b) { return a > b ? a : b; }

class cISC4Occupant_0051BB60;

struct tControllerQInfo_0051BB60
{
	int pad_0x00[2];
	cS3DVector3 position;     // +0x08
	cS3DVector3 direction;    // +0x14
	bool valid;               // +0x20
	void InitQueuePoint(cISC4Occupant_0051BB60 *occupant);                                     // 0x00516070
};

class cSC4AutomataControllerManager_0051BB60
{
public:
	tControllerQInfo_0051BB60 *GetControllerQInfo(cISC4Occupant_0051BB60 *occupant, bool create);       // 0x0051B9D0
};

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

class cISC4TrafficNetwork_0051BB60
{
public:
	V16 V1 V1
	virtual float GetRoadAltitude(float x, float z);                                      // +0x48
};
class cISC4City_0051BB60
{
public:
	V16 V16 V4 V4
	virtual cISC4TrafficNetwork_0051BB60 *GetTrafficNetwork();                                               // +0xa0
	V4 V1 V1
	virtual cSC4AutomataControllerManager_0051BB60 *GetAutomataControllerManager();            // +0xbc
};
extern cISC4City_0051BB60 *DAT_00b43cec_0051BB60;

class cSC4AutomataController_0051BB60
{
public:
	bool HandleStateTick(cISC4Automaton *automaton, int state, float time);
	int pad_0x00[3];
	cISC4Occupant_0051BB60 *occupant;    // +0x0c
};

#pragma code_seg(".text$0051BB60")
bool cSC4AutomataController_0051BB60::HandleStateTick(cISC4Automaton *automaton, int state, float)
{
	if (state == 4)
	{
		cISC4Occupant_0051BB60 *controlledOccupant = occupant;   // as in the integrated 0x0051BAB0, which reads the member again below
		tControllerQInfo_0051BB60 *queue = DAT_00b43cec_0051BB60->GetAutomataControllerManager()->GetControllerQInfo(controlledOccupant, true);
		queue->InitQueuePoint(occupant);
		if (queue->valid)
		{
			cISC4Automaton *source = automaton->GetLeader();
			cS3DVector3 position(DAT_00b227cc_0051BB60);
			if (!source)
			{
				position = queue->position;
			}
			else
			{
				source->GetDestination(position);
				position += queue->direction * Max(source->GetRadius(), 1.0f);
			}
			position.y = DAT_00b43cec_0051BB60->GetTrafficNetwork()->GetRoadAltitude(position.x, position.z);
			automaton->SetDestination(position);
		}
		else
		{
			automaton->Remove(0);
			return true;
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
