#include <deque>

// one step of the commute; type 0xfe marks a change of vehicle
struct SwitchPathSegment_00433200
{
	unsigned char cellX, cellZ;
	unsigned char travelType;
};
class cISC4TrafficNetwork_00433200
{
public:
	virtual void vfn_0x00_00433200(); virtual void vfn_0x04_00433200(); virtual void vfn_0x08_00433200(); virtual void vfn_0x0c_00433200();
	virtual void vfn_0x10_00433200(); virtual void vfn_0x14_00433200(); virtual void vfn_0x18_00433200(); virtual void vfn_0x1c_00433200();
	virtual void *FindNetworkTile(int cellX, int cellZ, unsigned networkFlags, int unknown);   // +0x20
};
extern cISC4TrafficNetwork_00433200 *DAT_00b43d54_00433200;
class cSC4MySimDispatch_00433200
{
public:
	bool StartPathLeg();      // 0x00433200

	char pad_0x00[0x2c];
	int legEnd;               // 0x2c, first segment behind the current leg
	int legStart;             // 0x30
	char pad_0x34[0x128 - 0x34];
	std::deque<SwitchPathSegment_00433200> path;   // 0x128
};
// (class from 00434230; the interface name and slot names are inferred)
#pragma code_seg(".text$00433200")
bool cSC4MySimDispatch_00433200::StartPathLeg()
{
	cISC4TrafficNetwork_00433200 *net = DAT_00b43d54_00433200;
	bool found = false;
	for (; legStart < legEnd; legStart++)
	{
		if (net->FindNetworkTile(path[legStart].cellX, path[legStart].cellZ, 0x1fcf, 0))
		{
			found = true;
			break;
		}
	}
	return found;
}
#pragma code_seg()
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
