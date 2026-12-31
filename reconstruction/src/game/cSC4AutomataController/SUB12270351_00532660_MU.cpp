#include <float.h>
#include <vector>
#include <deque>
#include "cS3DVector3.h"
#include "cS3DVector2.h"
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4TrafficSimulator.h"

struct sCellRect_00532660
{
	int x1, z1, x2, z2;
	sCellRect_00532660() {}
	sCellRect_00532660(int left, int top, int right, int bottom) : x1(left), z1(top), x2(right), z2(bottom) {}
};
struct sPathStep_00532660 { char data[3]; };      // TODO(layout): 3-byte element, fields unknown
typedef std::deque<sPathStep_00532660> PathSteps_00532660;
float GetDistance_00532660(const cS3DVector2 &a, const cS3DVector2 &b);   // 0x5D6FC0
struct cISC4TrafficNetwork_00532660
{
	virtual void vfn_0x00_00532660(); virtual void vfn_0x04_00532660(); virtual void vfn_0x08_00532660(); virtual void vfn_0x0c_00532660(); virtual void vfn_0x10_00532660(); virtual void vfn_0x14(); virtual void vfn_0x18_00532660(); virtual void vfn_0x1c_00532660(); virtual void vfn_0x20_00532660(); virtual void vfn_0x24(); virtual void vfn_0x28_00532660(); virtual void vfn_0x2c_00532660(); virtual void vfn_0x30_00532660(); virtual void vfn_0x34(); virtual void vfn_0x38_00532660(); virtual void vfn_0x3c_00532660(); virtual void vfn_0x40_00532660(); virtual void vfn_0x44_00532660(); virtual void vfn_0x48(); virtual void vfn_0x4c_00532660(); virtual void vfn_0x50_00532660(); virtual void vfn_0x54_00532660(); virtual void vfn_0x58_00532660(); virtual void vfn_0x5c_00532660(); virtual void vfn_0x60_00532660();
	virtual bool GetSurroundingRoads(std::vector<cISC4NetworkOccupant *> &occupants, const sCellRect_00532660 &cells, int networkType, int a, int flags);   // +0x64
};
struct cISC4PathFinder_00532660
{
	virtual void vfn_0x00_00532660(); virtual void vfn_0x04_00532660(); virtual void vfn_0x08_00532660(); virtual void vfn_0x0c_00532660(); virtual void vfn_0x10_00532660();
	virtual void vfn_0x14(int value);   // +0x14
	virtual void vfn_0x18_00532660(); virtual void vfn_0x1c_00532660();
	virtual void SetRouteInfo(PathSteps_00532660 *steps);   // +0x20
	virtual void vfn_0x24(int value);   // +0x24
	virtual void vfn_0x28_00532660(); virtual void vfn_0x2c_00532660(); virtual void vfn_0x30_00532660();
	virtual void vfn_0x34(int a, int b);   // +0x34
	virtual void vfn_0x38_00532660(); virtual void vfn_0x3c_00532660(); virtual void vfn_0x40_00532660(); virtual void vfn_0x44_00532660();
	virtual void vfn_0x48(int value);   // +0x48
	virtual void SetStartRect(sCellRect_00532660 cells);   // +0x4c
	virtual void SetEndRect(sCellRect_00532660 cells);   // +0x50
	virtual void vfn_0x54_00532660(); virtual void vfn_0x58_00532660();
	virtual int FindPath();   // +0x5c
};
extern cISC4TrafficNetwork_00532660 *gTrafficNetwork_00532660;      // 0xB43D54
extern cISC4City *gCity_00532660;                          // 0xB43CEC
extern cISC4TrafficSimulator *gTrafficSimulator_00532660;  // 0xB43DA8
extern uint8_t gRoadNetworkType_00532660;                  // 0xB21CB8
struct cSC4AutomataController_00532660
{
	char pad_0x000[0x22c];
	PathSteps_00532660 steps;                              // +0x22c
	void AppendPathToCell(int cellX, int cellZ, const cS3DVector3 &position);
};
#pragma code_seg(".text$00532660")
void cSC4AutomataController_00532660::AppendPathToCell(int cellX, int cellZ, const cS3DVector3 &position)
{
	cISC4TrafficNetwork_00532660 *networkManager = gTrafficNetwork_00532660;
	cISC4City *city = gCity_00532660;
	float positionZ = position.z;
	float positionX = position.x;
	std::vector<cISC4NetworkOccupant *> occupants;
	int startX, startZ;
	city->PositionToCell(positionX, positionZ, startX, startZ);
	sCellRect_00532660 target;
	target.x1 = target.x2 = cellX;
	target.z1 = target.z2 = cellZ;
	sCellRect_00532660 cells;
	cells.x1 = cells.x2 = startX;
	cells.z1 = cells.z2 = startZ;
	if (networkManager->GetSurroundingRoads(occupants, cells, gRoadNetworkType_00532660, 0, 0x1c49))
	{
		cISC4PathFinder_00532660 *finder = 0;
		gTrafficSimulator_00532660->CreatePathFinder(reinterpret_cast<cISC4PathFinder **>(&finder));
		PathSteps_00532660 found;
		PathSteps_00532660 best;
		finder->SetStartRect(target);
		finder->vfn_0x34(2, 1);
		finder->vfn_0x48(0);
		finder->vfn_0x14(1);
		finder->vfn_0x14(2);
		finder->vfn_0x24(3);
		finder->SetRouteInfo(&found);
		cS3DVector2 start;
		start.x = (float)startX;
		start.y = (float)startZ;
		uint32_t count = occupants.size();
		float bestDistance = FLT_MAX;
		bool isFound = false;
		for (uint32_t i = 0; i < count; i++)
		{
			uint32_t occupantX, occupantZ;
			occupants[i]->GetOccupiedCell(occupantX, occupantZ);
			cS3DVector2 end;
			end.x = (float)occupantX;
			end.y = (float)occupantZ;
			float distance = GetDistance_00532660(start, end);
			if (distance < bestDistance)
			{
				found.clear();
				finder->SetEndRect(sCellRect_00532660(occupantX, occupantZ, occupantX, occupantZ));
				if (finder->FindPath() == 1)
				{
					bestDistance = distance;
					best = found;
					isFound = true;
				}
			}
		}
		if (isFound)
			steps.insert(steps.end(), best.begin(), best.end());
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
