#include <hash_set>
#include "gzcom.h"
#include "cISC4City.h"

struct tNetworkCell_00527D30
{
	tNetworkCell_00527D30(const tNetworkCell_00527D30 &src) : x(src.x), z(src.z) {}
	bool operator==(const tNetworkCell_00527D30 &other) const { return x == other.x && z == other.z; }
	uint16_t x, z;
};
struct tNetworkCellHash_00527D30
{
	size_t operator()(const tNetworkCell_00527D30 &cell) const { return (cell.z << 16) | cell.x; }
};
class cISC4NetworkTile_00527D30
{
public:
	virtual void vfn_0x00_00527D30();
	virtual void vfn_0x04_00527D30();
	virtual void vfn_0x08_00527D30();
	virtual void vfn_0x0c_00527D30();
	virtual void vfn_0x10_00527D30();
	virtual void vfn_0x14_00527D30();
	virtual void vfn_0x18_00527D30();
	virtual void vfn_0x1c_00527D30();
	virtual void vfn_0x20_00527D30();
	virtual bool IsOfNetwork(int network);   // 0x24
};
struct tNetworkTileEntry_00527D30
{
	cISC4NetworkTile_00527D30 *tile;
	char pad_0x04[0x54 - 0x04];
	tNetworkTileEntry_00527D30 *next;   // 0x54
};
class cISC4NetworkTileMap_00527D30
{
public:
	virtual void vfn_0x00_00527D30();
	virtual void vfn_0x04_00527D30();
	virtual void vfn_0x08_00527D30();
	virtual void vfn_0x0c_00527D30();
	virtual void vfn_0x10_00527D30();
	virtual void vfn_0x14_00527D30();
	virtual void vfn_0x18_00527D30();
	virtual void vfn_0x1c_00527D30();
	virtual void vfn_0x20_00527D30();
	virtual void vfn_0x24_00527D30();
	virtual void vfn_0x28_00527D30();
	virtual void vfn_0x2c_00527D30();
	virtual void vfn_0x30_00527D30();
	virtual tNetworkTileEntry_00527D30 *GetTiles(int cellX, int cellZ);   // 0x34
};
extern cISC4City *DAT_00b43cec_00527D30;
extern cISC4NetworkTileMap_00527D30 *DAT_00b43d54_00527D30;
class cSC4CitySituationManager_00527D30
{
public:
	void CollectNetworkCells(tNetworkCell_00527D30 cell, uint8_t direction, int network, int *cellsLeft);

	char pad_0x000[0xaa8];
	std::hash_set<tNetworkCell_00527D30, tNetworkCellHash_00527D30> networkCells;   // 0xaa8
};
#pragma code_seg(".text$00527D30")
// steps one cell in a direction (0 to 3) and collects the cells of a network from there, at most *cellsLeft
void cSC4CitySituationManager_00527D30::CollectNetworkCells(tNetworkCell_00527D30 cell, uint8_t direction, int network, int *cellsLeft)
{
	if (*cellsLeft == 0)
		return;
	switch (direction)
	{
	case 0:
		if (cell.x <= 0)
			return;
		cell.x--;
		break;
	case 1:
		if (cell.z <= 0)
			return;
		cell.z--;
		break;
	case 2:
		if (cell.x >= DAT_00b43cec_00527D30->CellCountX())
			return;
		cell.x++;
		break;
	case 3:
		if (cell.z >= DAT_00b43cec_00527D30->CellCountZ())
			return;
		cell.z++;
		break;
	}
	tNetworkTileEntry_00527D30 *entry = DAT_00b43d54_00527D30->GetTiles(cell.x, cell.z);
	while (entry && !entry->tile->IsOfNetwork(network))
		entry = entry->next;
	if (entry && networkCells.count(cell) == 0)
	{
		networkCells.insert(cell);
		if (--*cellsLeft != 0)
		{
			for (int i = 0; i < 4; i++)
				CollectNetworkCells(cell, (direction + i) % 4, network, cellsLeft);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
