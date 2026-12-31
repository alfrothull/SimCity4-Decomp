// cSC4TrafficAutomataManager::GetDispatchDestinationPoint (vtable slot +0x168): for the network occupant at the last step of the
// automaton's route, the midpoint of the path that is farthest from the automaton's dispatch destination.
#include <deque>
#include "cS3DVector3.h"
#include "cISC4NetworkOccupant.h"

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

class cISC4PathInfo_00552450
{
public:
	V16 V4 V1
	// +0x54 (0x0053EE90): the midpoint farthest from `from` among the paths of this type
	virtual bool GetDispatchDestination(int pathType, const cS3DVector3 &from, cS3DVector3 &position, unsigned long *pathKey) const;
};

class cISC4TrafficNetworkMap_00552450
{
public:
	V4 V4 V1 V1 V1
	virtual cISC4NetworkOccupant *GetOccupant(int x, int z);          // +0x2c, inferred name
};

struct tRouteStep_00552450
{
	uint8_t x;
	uint8_t z;
	uint8_t field_0x02;                                               // not read here
};

class cSC4TrafficAutomaton_00552450
{
public:
	V64 V64 V4 V4 V4 V1 V1 V1
	virtual const cS3DVector3 &GetDispatchDestination() const;        // +0x23c, returns a vector member

	int GetLayer() const { return layer; }   // codegen-only: read through a member function; known only from the bytes

	char pad_0x004[0x1e4 - 4];
	int layer;                                                        // +0x1e4
	char pad_0x1e8[0x22c - 0x1e8];
	std::deque<tRouteStep_00552450> route;                                     // +0x22c
};

class cSC4TrafficAutomataManager_00552450
{
public:
	V64 V4 V4 V1
	virtual int GetPathTypeForLayer(int layer) const;                 // +0x124

	bool GetDispatchDestinationPoint(cSC4TrafficAutomaton_00552450 *automaton, cS3DVector3 &position);   // virtual in the program

	char pad_0x004[0xa7c - 4];
	cISC4TrafficNetworkMap_00552450 *networkMap;                               // +0xa7c
};

#pragma code_seg(".text$00552450")
bool cSC4TrafficAutomataManager_00552450::GetDispatchDestinationPoint(cSC4TrafficAutomaton_00552450 *automaton, cS3DVector3 &position)
{
	bool found = false;
	// codegen-only: the route through a reference; known only from the bytes
	const std::deque<tRouteStep_00552450> &route = automaton->route;
	if (!route.empty())
	{
		tRouteStep_00552450 step = route.back();
		cISC4NetworkOccupant *occupant = networkMap->GetOccupant(step.x, step.z);
		if (occupant)
		{
			cISC4PathInfo_00552450 *pathInfo = reinterpret_cast<cISC4PathInfo_00552450 *>(occupant->GetPathInfo());
			if (pathInfo)
			{
				int pathType = GetPathTypeForLayer(automaton->GetLayer());
				found = pathInfo->GetDispatchDestination(pathType, automaton->GetDispatchDestination(), position, 0);
			}
		}
	}
	return found;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
