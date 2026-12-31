// cSC4TrafficNetworkMap_004AF630::GetRoadAltitude (004AF630). Method names without a string in the binary are inferred from use.
#include "cS3DVector3.h"
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cISTETerrain.h"
#define SLOT_004AF630(n) virtual void vfn_0x##n();
#define SLOT4_004AF630(n) SLOT_004AF630(n##0) SLOT_004AF630(n##4) SLOT_004AF630(n##8) SLOT_004AF630(n##c)

extern float DAT_00b217f0_004AF630;   // initial value of every component of the queried point

class cISC4PathInfo_004AF630
{
public:
	SLOT4_004AF630(0) SLOT4_004AF630(1) SLOT4_004AF630(2) SLOT4_004AF630(3) SLOT4_004AF630(4)
	virtual int SnapPointToAnyPath(cS3DVector3 *point, int, int);                 // +0x50, -1 = none
};
extern cISC4City *DAT_00b43cec_004AF630;

inline int FloorToInt_004AF630(float value)
{
	// adding 1.5 * 2^23 leaves the rounded integer in the low bits of the float
	float rounded = value - 0.5f + 12582912.0f;
	int result = *reinterpret_cast<int *>(&rounded) - 0x4b400000;
	int next = result + 1;
	if (value == (float)next)
		result = next;
	return result;
}

class cSC4TrafficNetworkMap_004AF630
{
public:
	SLOT4_004AF630(0) SLOT4_004AF630(1)
	virtual cISC4NetworkOccupant *FindNetworkTile_004AF630(int cellX, int cellZ, int networkMask, int) const;   // +0x20
	float GetRoadAltitude(float x, float z) const;
};
#pragma code_seg(".text$004AF630")
float cSC4TrafficNetworkMap_004AF630::GetRoadAltitude(float x, float z) const
{
	float altitude = 0.0f;
	if (DAT_00b43cec_004AF630->LocationIsInBounds(x, z))
	{
		int cellX = FloorToInt_004AF630(x * 0.0625f);
		int cellZ = FloorToInt_004AF630(z * 0.0625f);
		cISC4NetworkOccupant *network = FindNetworkTile_004AF630(cellX, cellZ, 0x1f4f, 1);
		if (network)
		{
			if (network->HasAnyNetworkFlag(0x304))
			{
				cS3DVector3 point;
				point.x = DAT_00b217f0_004AF630;
				point.y = DAT_00b217f0_004AF630;
				point.z = DAT_00b217f0_004AF630;
				network->AsOccupant()->GetPosition(&point);
				point.x = x;
				point.z = z;
				cISC4PathInfo_004AF630 *surface = reinterpret_cast<cISC4PathInfo_004AF630 *>(network->GetPathInfo());
				if (surface && surface->SnapPointToAnyPath(&point, 0, 0) != -1)
					altitude = point.y;
				else
					altitude = DAT_00b43cec_004AF630->GetTerrain()->GetAltitude(x, z);
			}
			else
				altitude = network->GetAltitude(x, z);
		}
		else
			altitude = DAT_00b43cec_004AF630->GetTerrain()->GetAltitude(x, z);
	}
	return altitude;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
