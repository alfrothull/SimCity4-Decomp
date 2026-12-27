#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

class cISC4NetworkOccupant_00633250 : public cIGZUnknown {};

struct sHeightRange_00633250 { float low, high; };

class cSC4NetworkCellInfo_00633250
{
public:
	cSC4NetworkCellInfo_00633250();                                              // 0x00647850
	cSC4NetworkCellInfo_00633250 &operator=(const cSC4NetworkCellInfo_00633250 &other);   // 0x00632D50

	int x, z;                                          // +0x00
	uint32_t networkFlags;                             // +0x08
	cRZAutoRefCount<cISC4NetworkOccupant_00633250> occupant;    // +0x0c
	bool isNew;                                        // +0x10
	int segment;                                       // +0x14
	int edges[13];                                     // +0x18
	int field_0x4c;
	bool field_0x50, field_0x51, field_0x52;
	bool isTyped;                                      // +0x53
	bool field_0x54;
	bool isKindThree;                                  // +0x55
	bool field_0x56, field_0x57;
	float height[4];                                   // +0x58
	sHeightRange_00633250 allowed[4];                           // +0x68
	sHeightRange_00633250 wanted[4];                            // +0x88
	int corner[4];                                     // +0xa8
	int field_0xb8;
};

class cSC4NetworkWorldCache_00633250
{
public:
	cSC4NetworkCellInfo_00633250 *Find(uint32_t cell);          // 0x00647A20
	cSC4NetworkCellInfo_00633250 &Get(uint32_t cell);           // 0x00647E10
	char pad_0x00[0x28];                               // TODO(layout): a hash_map keyed by the cell
};

class cISTESurfaceWater_00633250
{
public:
	virtual void vfn_0x00_00633250(); virtual void vfn_0x04_00633250(); virtual void vfn_0x08_00633250(); virtual void vfn_0x0c_00633250(); virtual void vfn_0x10_00633250(); virtual void vfn_0x14_00633250(); virtual void vfn_0x18_00633250(); virtual void vfn_0x1c_00633250(); virtual void vfn_0x20_00633250(); virtual void vfn_0x24_00633250();
	virtual float AltitudeAtWhichFloodingWillOccur(int x, int z);                      // +0x28
};
class cISC4CornerGrid_00633250
{
public:
	virtual void vfn_0x00_00633250(); virtual void vfn_0x04_00633250(); virtual void vfn_0x08_00633250(); virtual void vfn_0x0c_00633250(); virtual void vfn_0x10_00633250(); virtual void vfn_0x14_00633250(); virtual void vfn_0x18_00633250(); virtual void vfn_0x1c_00633250(); virtual void vfn_0x20_00633250(); virtual void vfn_0x24_00633250();
	virtual void GetCornerPosition(int corner, int *x, int *z); // +0x28
	virtual void vfn_0x2c_00633250();
	virtual float GetCornerHeight(int corner);                  // +0x30
};

struct sPlacementSegment_00633250 { uint32_t first, last; int kind; };
struct sPlacementCell_00633250 { int x, z; };

extern cISTESurfaceWater_00633250 *gSurfaceWater_00633250;            // 0x00B43CF0
extern const uint32_t kNetworkFlags_00633250[];    // 0x00AA8980

class cSC4NetworkTool_00633250
{
public:
	cSC4NetworkCellInfo_00633250 *ComputeAndStoreCellInfo_00633250(uint32_t cell);        // 0x00633030
	cSC4NetworkCellInfo_00633250 *GetCellInfo(uint32_t cell);                    // 0x00633220
	void CreateCellInfosForCurrentPlacementTiles(int networkType);

	char pad_0x00[0x1c];                               // TODO(layout)
	cSC4NetworkWorldCache_00633250 cells;                       // +0x1c
	cISC4CornerGrid_00633250 *corners;                          // +0x44
	char pad_0x48[0x54 - 0x48];
	std::vector<sPlacementSegment_00633250> segments;           // +0x54
	std::vector<sPlacementCell_00633250> placement;             // +0x60
	char pad_0x6c[0x78 - 0x6c];
	int segmentCount;                                  // +0x78
	char pad_0x7c[0x248 - 0x7c];
	int cornersPerRow;                                 // +0x248
	char pad_0x24c[0x2a4 - 0x24c];
	float existingTolerance;                           // +0x2a4
	char pad_0x2a8[0x2c4 - 0x2a8];
	float newTolerance;                                // +0x2c4
};

// Expanded by the caller below (integrated as 0x00633220).
inline cSC4NetworkCellInfo_00633250 *cSC4NetworkTool_00633250::GetCellInfo(uint32_t cell)
{
	cSC4NetworkCellInfo_00633250 *info = cells.Find(cell);
	if (info)
		return info;
	return ComputeAndStoreCellInfo_00633250(cell);
}

#pragma code_seg(".text$00633250")
void cSC4NetworkTool_00633250::CreateCellInfosForCurrentPlacementTiles(int networkType)
{
	for (int s = 0; s < segmentCount; ++s)
	{
		for (uint32_t i = segments[s].first; i <= segments[s].last; ++i)
		{
			int x = placement[i].x;
			int z = placement[i].z;
			uint32_t cell = (z << 16) + x;
			cSC4NetworkCellInfo_00633250 *info = GetCellInfo(cell);
			if (info)
			{
				info->networkFlags |= kNetworkFlags_00633250[networkType];
				info->isNew = true;
				info->segment = s;
				if (segments[s].kind)
					info->isTyped = true;
				for (int c = 0; c < 4; ++c)
				{
					info->allowed[c].low = info->height[c] - existingTolerance;
					info->allowed[c].high = info->height[c] + existingTolerance;
					info->wanted[c].low = info->wanted[c].high = info->height[c];
				}
			}
			else
			{
				cSC4NetworkCellInfo_00633250 created;
				created.networkFlags = kNetworkFlags_00633250[networkType];
				created.segment = s;
				created.x = x;
				created.z = z;
				created.isNew = true;
				created.field_0x51 = false;
				created.field_0x52 = false;
				created.isTyped = segments[s].kind != 0;
				created.field_0x54 = false;
				created.isKindThree = segments[s].kind == 3;
				created.field_0x56 = false;
				created.field_0x57 = false;
				int corner = cornersPerRow * z + x;
				created.corner[0] = corner;
				created.field_0xb8 = -1;
				created.corner[1] = cornersPerRow + corner;
				created.corner[2] = cornersPerRow + corner + 1;
				created.corner[3] = corner + 1;
				for (int c = 0; c < 4; ++c)
				{
					created.height[c] = corners->GetCornerHeight(created.corner[c]);
					created.allowed[c].low = created.height[c] - newTolerance;
					created.allowed[c].high = created.height[c] + newTolerance;
					created.wanted[c].low = -4.2535293e+37f;
					created.wanted[c].high = 4.2535293e+37f;
				}
				info = &cells.Get(cell);
				*info = created;
			}
			if (segments[s].kind == 1)
				info->networkFlags |= 0x40000;
			else if (segments[s].kind == 2)
				info->networkFlags |= 0x80000;
			cISTESurfaceWater_00633250 *surfaceWater = gSurfaceWater_00633250;
			for (int c = 0; c < 4; ++c)
			{
				int cornerX, cornerZ;
				corners->GetCornerPosition(info->corner[c], &cornerX, &cornerZ);
				float ground = surfaceWater->AltitudeAtWhichFloodingWillOccur(cornerX, cornerZ);
				if (ground > info->allowed[c].low)
					info->allowed[c].low = ground;
				if (ground > info->wanted[c].low)
					info->wanted[c].low = ground;
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
