#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cISC4NetworkOccupant.h"

typedef std::vector<cS3DVector3> cPathPoints_0055F930;
typedef std::vector<unsigned long> cPathKeys_0055F930;

class cISC4PathInfo_0055F930
{
public:
	virtual void vfn_0x00_0055F930();
	virtual void vfn_0x04_0055F930();
	virtual void vfn_0x08_0055F930();
	virtual const cPathPoints_0055F930 *GetPath(unsigned long pathKey, float *length);   // 0x0c
	virtual void vfn_0x10_0055F930();
	virtual void vfn_0x14_0055F930();
	virtual cPathKeys_0055F930 GetPathsNearStartPoint(int pathType, const cS3DVector3 &position, uint8_t from, uint8_t to, float radius);   // 0x18
};
class cISC4TrafficNetwork_0055F930
{
public:
	virtual void vfn_0x00_0055F930();
	virtual void vfn_0x04_0055F930();
	virtual void vfn_0x08_0055F930();
	virtual void vfn_0x0c_0055F930();
	virtual void vfn_0x10_0055F930();
	virtual void vfn_0x14_0055F930();
	virtual void vfn_0x18_0055F930();
	virtual void vfn_0x1c_0055F930();
	virtual void vfn_0x20_0055F930();
	virtual void vfn_0x24_0055F930();
	virtual void vfn_0x28_0055F930();
	virtual void vfn_0x2c_0055F930();
	virtual void vfn_0x30_0055F930();
	virtual void vfn_0x34_0055F930();
	virtual void vfn_0x38_0055F930();
	virtual cISC4NetworkOccupant **GetTileInfoAtNeighborEdge(cISC4NetworkOccupant *occupant, uint8_t side, bool, int pathType);   // 0x3c
};
extern cISC4TrafficNetwork_0055F930 *DAT_00b43d54_0055F930;
class cSC4Vehicle_0055F930
{
public:
	virtual void vfn_0x00_0055F930();
	virtual void vfn_0x04_0055F930();
	virtual void vfn_0x08_0055F930();
	virtual void vfn_0x0c_0055F930();
	virtual void vfn_0x10_0055F930();
	virtual void vfn_0x14_0055F930();
	virtual void vfn_0x18_0055F930();
	virtual void vfn_0x1c_0055F930();
	virtual void vfn_0x20_0055F930();
	virtual void vfn_0x24_0055F930();
	virtual void vfn_0x28_0055F930();
	virtual void vfn_0x2c_0055F930();
	virtual void vfn_0x30_0055F930();
	virtual void vfn_0x34_0055F930();
	virtual void vfn_0x38_0055F930();
	virtual void vfn_0x3c_0055F930();
	virtual void vfn_0x40_0055F930();
	virtual void vfn_0x44_0055F930();
	virtual void vfn_0x48_0055F930();
	virtual void vfn_0x4c_0055F930();
	virtual void vfn_0x50_0055F930();
	virtual void vfn_0x54_0055F930();
	virtual void vfn_0x58_0055F930();
	virtual void vfn_0x5c_0055F930();
	virtual void vfn_0x60_0055F930();
	virtual void vfn_0x64_0055F930();
	virtual void vfn_0x68_0055F930();
	virtual void vfn_0x6c_0055F930();
	virtual void vfn_0x70_0055F930();
	virtual void vfn_0x74_0055F930();
	virtual void vfn_0x78_0055F930();
	virtual void vfn_0x7c_0055F930();
	virtual void vfn_0x80_0055F930();
	virtual void vfn_0x84_0055F930();
	virtual void vfn_0x88_0055F930();
	virtual void vfn_0x8c_0055F930();
	virtual void vfn_0x90_0055F930();
	virtual void vfn_0x94_0055F930();
	virtual void vfn_0x98_0055F930();
	virtual void vfn_0x9c_0055F930();
	virtual void vfn_0xa0_0055F930();
	virtual void vfn_0xa4_0055F930();
	virtual void vfn_0xa8_0055F930();
	virtual void vfn_0xac_0055F930();
	virtual void vfn_0xb0_0055F930();
	virtual void vfn_0xb4_0055F930();
	virtual void vfn_0xb8_0055F930();
	virtual void vfn_0xbc_0055F930();
	virtual void vfn_0xc0_0055F930();
	virtual void vfn_0xc4_0055F930();
	virtual void vfn_0xc8_0055F930();
	virtual void vfn_0xcc_0055F930();
	virtual void vfn_0xd0_0055F930();
	virtual void vfn_0xd4_0055F930();
	virtual void vfn_0xd8_0055F930();
	virtual void vfn_0xdc_0055F930();
	virtual void vfn_0xe0_0055F930();
	virtual void vfn_0xe4_0055F930();
	virtual void vfn_0xe8_0055F930();
	virtual void vfn_0xec_0055F930();
	virtual void vfn_0xf0_0055F930();
	virtual void vfn_0xf4_0055F930();
	virtual void vfn_0xf8_0055F930();
	virtual void vfn_0xfc_0055F930();
	virtual void vfn_0x100_0055F930();
	virtual void vfn_0x104_0055F930();
	virtual void vfn_0x108_0055F930();
	virtual void vfn_0x10c_0055F930();
	virtual void vfn_0x110_0055F930();
	virtual void vfn_0x114_0055F930();
	virtual void vfn_0x118_0055F930();
	virtual void vfn_0x11c_0055F930();
	virtual void vfn_0x120_0055F930();
	virtual void vfn_0x124_0055F930();
	virtual void vfn_0x128_0055F930();
	virtual void vfn_0x12c_0055F930();
	virtual void vfn_0x130_0055F930();
	virtual void vfn_0x134_0055F930();
	virtual void vfn_0x138_0055F930();
	virtual void vfn_0x13c_0055F930();
	virtual void vfn_0x140_0055F930();
	virtual void vfn_0x144_0055F930();
	virtual void vfn_0x148_0055F930();
	virtual void vfn_0x14c_0055F930();
	virtual void vfn_0x150_0055F930();
	virtual void vfn_0x154_0055F930();
	virtual void vfn_0x158_0055F930();
	virtual void vfn_0x15c_0055F930();
	virtual void vfn_0x160_0055F930();
	virtual void vfn_0x164_0055F930();
	virtual void vfn_0x168_0055F930();
	virtual void vfn_0x16c_0055F930();
	virtual void vfn_0x170_0055F930();
	virtual void vfn_0x174_0055F930();
	virtual void vfn_0x178_0055F930();
	virtual void vfn_0x17c_0055F930();
	virtual void vfn_0x180_0055F930();
	virtual void vfn_0x184_0055F930();
	virtual void vfn_0x188_0055F930();
	virtual void vfn_0x18c_0055F930();
	virtual void vfn_0x190_0055F930();
	virtual void vfn_0x194_0055F930();
	virtual void vfn_0x198_0055F930();
	virtual void vfn_0x19c_0055F930();
	virtual void vfn_0x1a0_0055F930();
	virtual void vfn_0x1a4_0055F930();
	virtual void vfn_0x1a8_0055F930();
	virtual void vfn_0x1ac_0055F930();
	virtual void vfn_0x1b0_0055F930();
	virtual void vfn_0x1b4_0055F930();
	virtual void vfn_0x1b8_0055F930();
	virtual void vfn_0x1bc_0055F930();
	virtual void vfn_0x1c0_0055F930();
	virtual void vfn_0x1c4_0055F930();
	virtual void vfn_0x1c8_0055F930();
	virtual void vfn_0x1cc_0055F930();
	virtual void vfn_0x1d0_0055F930();
	virtual void vfn_0x1d4_0055F930();
	virtual void vfn_0x1d8_0055F930();
	virtual void vfn_0x1dc_0055F930();
	virtual void vfn_0x1e0_0055F930();
	virtual void vfn_0x1e4_0055F930();
	virtual void vfn_0x1e8_0055F930();
	virtual void vfn_0x1ec_0055F930();
	virtual void vfn_0x1f0_0055F930();
	virtual void vfn_0x1f4_0055F930();
	virtual void vfn_0x1f8_0055F930();
	virtual void vfn_0x1fc_0055F930();
	virtual void vfn_0x200_0055F930();
	virtual void vfn_0x204_0055F930();
	virtual void vfn_0x208_0055F930();
	virtual void vfn_0x20c_0055F930();
	virtual void SetPath(cISC4NetworkOccupant *newOccupant, unsigned long newPathKey, const cPathPoints_0055F930 *newPath, bool keepPosition);   // 0x210
	virtual void vfn_0x214_0055F930();
	virtual void vfn_0x218_0055F930();
	virtual void vfn_0x21c_0055F930();
	virtual void vfn_0x220_0055F930();
	virtual void vfn_0x224_0055F930();
	virtual void vfn_0x228_0055F930();
	virtual void vfn_0x22c_0055F930();
	virtual void vfn_0x230_0055F930();
	virtual void vfn_0x234_0055F930();
	virtual void vfn_0x238_0055F930();
	virtual void vfn_0x23c_0055F930();
	virtual void vfn_0x240_0055F930();
	virtual void vfn_0x244_0055F930();
	virtual void vfn_0x248_0055F930();
	virtual void vfn_0x24c_0055F930();
	virtual void vfn_0x250_0055F930();
	virtual void vfn_0x254_0055F930();
	virtual void vfn_0x258_0055F930();
	virtual void vfn_0x25c_0055F930();
	virtual void vfn_0x260_0055F930();
	virtual void vfn_0x264_0055F930();
	virtual void vfn_0x268_0055F930();
	virtual void vfn_0x26c_0055F930();
	virtual void vfn_0x270_0055F930();
	virtual void vfn_0x274_0055F930();
	virtual void vfn_0x278_0055F930();
	virtual void vfn_0x27c_0055F930();
	virtual void vfn_0x280_0055F930();
	virtual void vfn_0x284_0055F930();
	virtual void vfn_0x288_0055F930();
	virtual void vfn_0x28c_0055F930();
	virtual void vfn_0x290_0055F930();
	virtual void vfn_0x294_0055F930();
	virtual void vfn_0x298_0055F930();
	virtual void vfn_0x29c_0055F930();
	virtual void vfn_0x2a0_0055F930();
	virtual void vfn_0x2a4_0055F930();
	virtual void vfn_0x2a8_0055F930();
	virtual void GetEdgeFromVector_0055F930(cISC4NetworkOccupant *occupant, const cS3DVector3 &vector, uint8_t &edge, bool);   // 0x2ac

	bool ChooseNewPlayerDriveDestination(const cS3DVector3 &target);

	char pad_0x004[0x1ec - 0x04];
	cRZAutoRefCount<cISC4NetworkOccupant> occupant;   // 0x1ec
	cISC4PathInfo_0055F930 *pathInfo;                          // 0x1f0
	unsigned long pathKey;                            // 0x1f4, the low byte is the side where the path ends
	char pad_0x1f8[0x264 - 0x1f8];
	cS3DVector3 front;                                // 0x264
};
#pragma code_seg(".text$0055F930")
// goes on to the cell at the end of the path, on a path that leaves it towards `target` or else on any path
bool cSC4Vehicle_0055F930::ChooseNewPlayerDriveDestination(const cS3DVector3 &target)
{
	cISC4TrafficNetwork_0055F930 *network = DAT_00b43d54_0055F930;
	bool entered = false;
	uint8_t side = (uint8_t)pathKey;
	uint8_t opposite = (side + 2) % 4;
	cISC4NetworkOccupant **neighbor = network->GetTileInfoAtNeighborEdge(occupant, side, false, 1);
	if (neighbor)
	{
		cISC4NetworkOccupant *next = *neighbor;
		cISC4PathInfo_0055F930 *paths = reinterpret_cast<cISC4PathInfo_0055F930 *>(next->GetPathInfo());
		unsigned long nextKey = 0;
		uint8_t exitEdge;
		GetEdgeFromVector_0055F930(next, target, exitEdge, true);
		const cPathPoints_0055F930 *nextPath = 0;
		cPathKeys_0055F930 keys = paths->GetPathsNearStartPoint(1, front, opposite, exitEdge, 4.0f);
		if (!keys.empty())
		{
			nextKey = keys[0];
			nextPath = paths->GetPath(nextKey, 0);
		}
		if (!nextPath)
		{
			cPathKeys_0055F930 anyKeys = paths->GetPathsNearStartPoint(1, front, opposite, 0xff, 4.0f);
			if (!anyKeys.empty())
			{
				nextKey = anyKeys[0];
				nextPath = paths->GetPath(nextKey, 0);
			}
		}
		if (nextPath)
		{
			entered = true;
			SetPath(next, nextKey, nextPath, true);
		}
	}
	return entered;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
