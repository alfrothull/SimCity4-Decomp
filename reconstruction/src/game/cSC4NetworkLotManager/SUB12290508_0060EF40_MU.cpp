// cSC4NetworkLotManager: gives all connected network tiles of the same kind as the one at a cell
// (intersections or not) the under texture and the variation for their most common zone type and wealth.
#include <hash_set>
#include <vector>
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"

class cISC4TrafficNetwork
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual cISC4NetworkOccupant *FindNetworkTile(int x, int z, int flags, bool unknown);   // +0x20
};
extern cISC4City *DAT_00b43cec_0060EF40;
extern const int kSideStepX_00AA7858_0060EF40[4];
extern const int kSideStepZ_00AA7878_0060EF40[4];
extern const int kUnderTextures_00AA7758[16][4];
extern const uint8_t kVariations_00AA7728[16][3];

// The four words have their own place in the frame, and the counts are read last to first as arguments.
struct cSC4CellRect_0060EF40
{
	cSC4CellRect_0060EF40(int newLeft, int newTop, int newRight, int newBottom) : left(newLeft), top(newTop), right(newRight), bottom(newBottom) {}
	bool Contains(int x, int z) const { return x >= left && z >= top && x <= right && z <= bottom; }
	int left, top, right, bottom;
};
// Key of a cell in the sets: x << 8 | z.
inline uint16_t MakeCellKey_0060EF40(int x, int z) { return (uint16_t)(((uint8_t)x << 8) | z); }
// The hash is the key itself, as with std::hash<uint16_t>; the own type gives the set its own copy of the container code.
struct cCellKeyHash_0060EF40 { size_t operator()(uint16_t key) const { return key; } };
typedef std::hash_set<uint16_t, cCellKeyHash_0060EF40> tCellSet_0060EF40;

class cSC4NetworkLotManager_0060EF40
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual int GetZoneTypeForNetwork(int x, int z);             // +0x24, below 16
	virtual int GetWealthForNetwork(int x, int z);            // +0x28, below 4
	void UpdateGroup(int x, int z);

private:
	void UpdateLot(cISC4NetworkOccupant *tile, int x, int z, int zoneType, int wealth);   // 0x0060E2D0

	char pad_0x04[0x74 - 4];
	tCellSet_0060EF40 mPendingCells;                              // +0x74
};

#pragma code_seg(".text$0060EF40")
void cSC4NetworkLotManager_0060EF40::UpdateGroup(int x, int z)
{
	cISC4TrafficNetwork *network = DAT_00b43cec_0060EF40->GetTrafficNetwork();
	tCellSet_0060EF40 todo;
	tCellSet_0060EF40 same;
	tCellSet_0060EF40 other;
	std::vector<int> zoneTypeCounts(16);
	std::vector<int> wealthCounts(4);
	cSC4CellRect_0060EF40 city(0, 0, DAT_00b43cec_0060EF40->CellCountX(), DAT_00b43cec_0060EF40->CellCountZ());
	cISC4NetworkOccupant *firstTile = network->FindNetworkTile(x, z, 0x40, true);
	if (!firstTile)
		return;
	bool isIntersection = firstTile->IsIntersection();
	uint16_t key = MakeCellKey_0060EF40(x, z);
	todo.insert(key);
	while (!todo.empty())
	{
		key = *todo.begin();
		todo.erase(todo.begin());
		int cellX = key >> 8;
		int cellZ = key & 0xff;
		cISC4NetworkOccupant *tile = network->FindNetworkTile(cellX, cellZ, 0x40, true);
		if (tile)
		{
			if (tile->IsIntersection() == isIntersection)
			{
				same.insert(key);
				zoneTypeCounts[GetZoneTypeForNetwork(cellX, cellZ)]++;
				wealthCounts[GetWealthForNetwork(cellX, cellZ)]++;
				uint32_t connections = tile->GetEdgeTypesFlag(6);
				for (int side = 0; side < 4; ++side)
				{
					if (connections & 7)
					{
						short nextX = kSideStepX_00AA7858_0060EF40[side] + cellX;
						short nextZ = kSideStepZ_00AA7878_0060EF40[side] + cellZ;
						if (city.Contains(nextX, nextZ))
						{
							uint16_t nextKey = MakeCellKey_0060EF40(nextX, nextZ);
							if (same.count(nextKey) == 0 && other.count(nextKey) == 0)
								todo.insert(nextKey);
						}
					}
					connections >>= 8;
				}
			}
			else
				other.insert(key);
		}
		else
			other.insert(key);
	}

	int zoneType = 0;
	int highest = 0;
	for (int i = 1; i < 16; ++i)
	{
		if (zoneTypeCounts[i] > highest)
		{
			zoneType = i;
			highest = zoneTypeCounts[i];
		}
	}
	int wealth = 0;
	highest = 0;
	for (int i = 1; i < 4; ++i)
	{
		if (wealthCounts[i] > highest)
		{
			wealth = i;
			highest = wealthCounts[i];
		}
	}
	int underTexture = kUnderTextures_00AA7758[zoneType][wealth];
	int variation = kVariations_00AA7728[zoneType][wealth > 0 ? wealth - 1 : 0];
	for (tCellSet_0060EF40::iterator it = same.begin(); it != same.end(); ++it)
	{
		uint16_t cellKey = *it;
		int cellX = cellKey >> 8;
		int cellZ = cellKey & 0xff;
		cISC4NetworkOccupant *tile = network->FindNetworkTile(cellX, cellZ, 0x40, true);
		if (tile && tile->IsUsable())
		{
			tile->SetUnderTexture(underTexture);
			tile->SetVariation(variation);
			UpdateLot(tile, cellX, cellZ, zoneType, wealth);
		}
		mPendingCells.erase(cellKey);
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
