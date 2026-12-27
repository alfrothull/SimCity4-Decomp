// cSC4TrafficNetworkMap_004AF630::GetRoadAltitude (004AF630). Method names without a string in the binary are inferred from use.
#define SLOT_004AF630(n) virtual void vfn_0x##n();
#define SLOT4_004AF630(n) SLOT_004AF630(n##0) SLOT_004AF630(n##4) SLOT_004AF630(n##8) SLOT_004AF630(n##c)

struct cS3DVector3_004AF630
{
	float x, y, z;
};
extern float DAT_00b217f0_004AF630;   // initial value of every component of the queried point

class cISC4Occupant_004AF630
{
public:
	SLOT4_004AF630(0) SLOT4_004AF630(1)
	virtual void GetPosition(cS3DVector3_004AF630 *position);                       // +0x20
};
class cISC4PathInfo_004AF630
{
public:
	SLOT4_004AF630(0) SLOT4_004AF630(1) SLOT4_004AF630(2) SLOT4_004AF630(3) SLOT4_004AF630(4)
	virtual int SnapPointToAnyPath(cS3DVector3_004AF630 *point, int, int);                 // +0x50, -1 = none
};
class cISC4NetworkOccupant_004AF630
{
public:
	SLOT4_004AF630(0) SLOT4_004AF630(1) SLOT_004AF630(20)
	virtual bool HasAnyNetworkFlag(int flag);                                 // +0x24
	SLOT_004AF630(28) SLOT_004AF630(2c)
	SLOT4_004AF630(3) SLOT4_004AF630(4) SLOT4_004AF630(5) SLOT4_004AF630(6) SLOT4_004AF630(7) SLOT4_004AF630(8) SLOT4_004AF630(9) SLOT4_004AF630(a) SLOT4_004AF630(b)
	virtual cISC4Occupant_004AF630 *AsOccupant();                                   // +0xc0
	virtual cISC4PathInfo_004AF630 *GetPathInfo();                                  // +0xc4
	SLOT_004AF630(c8) SLOT_004AF630(cc) SLOT4_004AF630(d)
	virtual float GetAltitude(float x, float z);                           // +0xe0
};
class cISTETerrain_004AF630
{
public:
	SLOT4_004AF630(0) SLOT4_004AF630(1) SLOT4_004AF630(2) SLOT_004AF630(30)
	virtual float GetAltitude(float x, float z);                           // +0x34
};
class cISC4City_004AF630
{
public:
	SLOT4_004AF630(0) SLOT4_004AF630(1) SLOT4_004AF630(2) SLOT4_004AF630(3) SLOT4_004AF630(4) SLOT4_004AF630(5) SLOT4_004AF630(6) SLOT4_004AF630(7)
	SLOT4_004AF630(8) SLOT4_004AF630(9) SLOT4_004AF630(a) SLOT4_004AF630(b) SLOT4_004AF630(c) SLOT4_004AF630(d) SLOT4_004AF630(e) SLOT4_004AF630(f)
	SLOT4_004AF630(10) SLOT4_004AF630(11) SLOT4_004AF630(12) SLOT4_004AF630(13) SLOT4_004AF630(14)
	virtual cISTETerrain_004AF630 *GetTerrain();                                    // +0x150
	SLOT_004AF630(154) SLOT_004AF630(158) SLOT_004AF630(15c) SLOT4_004AF630(16) SLOT4_004AF630(17) SLOT_004AF630(180) SLOT_004AF630(184)
	virtual bool LocationIsInBounds(float x, float z);                     // +0x188
};
extern cISC4City_004AF630 *DAT_00b43cec_004AF630;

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
	virtual cISC4NetworkOccupant_004AF630 *FindNetworkTile_004AF630(int cellX, int cellZ, int networkMask, int) const;   // +0x20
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
		cISC4NetworkOccupant_004AF630 *network = FindNetworkTile_004AF630(cellX, cellZ, 0x1f4f, 1);
		if (network)
		{
			if (network->HasAnyNetworkFlag(0x304))
			{
				cS3DVector3_004AF630 point;
				point.x = DAT_00b217f0_004AF630;
				point.y = DAT_00b217f0_004AF630;
				point.z = DAT_00b217f0_004AF630;
				network->AsOccupant()->GetPosition(&point);
				point.x = x;
				point.z = z;
				cISC4PathInfo_004AF630 *surface = network->GetPathInfo();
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
