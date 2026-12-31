#include <stddef.h>
#include <vector>
#include "cRZAutoRefCount.h"
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISC4ZoneManager.h"
#include "gzcom.h"

struct cRGBA_006CC970 { uint8_t red, green, blue, alpha; };
struct cRect_006CC970
{
	cRect_006CC970() {}
	cRect_006CC970(int x1, int z1, int x2, int z2) : left(x1), top(z1), right(x2), bottom(z2) {}
	int left, top, right, bottom;
};

// one cell of the base texture of a lot
struct cBaseTextureCell_006CC970
{
	uint32_t texture;
	uint8_t x, z;
	uint8_t rotation;
	bool mirrored;
	cRGBA_006CC970 color;
	uint8_t field_0x0c[4];
};

struct cISC4LotBaseTexture_006CC970 : cIGZUnknown
{
	virtual cISC4Occupant *AsOccupant();
	virtual void vfn_0x10_006CC970(); virtual void vfn_0x14_006CC970(); virtual void vfn_0x18_006CC970(); virtual void vfn_0x1c_006CC970();
	virtual void SetCells(const cBaseTextureCell_006CC970 *cells, int count, int flag);
};
extern cISC4ZoneManager *DAT_00b43d14_006CC970;
extern cISC4City *DAT_00b43cec_006CC970;

class cSC4LotDeveloper_006CC970
{
public:
	virtual void vfn_0x00_006CC970(); virtual void vfn_0x04_006CC970(); virtual void vfn_0x08_006CC970(); virtual void vfn_0x0c_006CC970(); virtual void vfn_0x10_006CC970(); virtual void vfn_0x14_006CC970();
	virtual void vfn_0x18_006CC970(); virtual void vfn_0x1c_006CC970(); virtual void vfn_0x20_006CC970(); virtual void vfn_0x24_006CC970(); virtual void vfn_0x28_006CC970(); virtual void vfn_0x2c_006CC970();
	virtual void vfn_0x30_006CC970(); virtual void vfn_0x34_006CC970(); virtual void vfn_0x38_006CC970(); virtual void vfn_0x3c(); virtual void vfn_0x40_006CC970(); virtual void vfn_0x44_006CC970();
	virtual void vfn_0x48_006CC970(); virtual void vfn_0x4c_006CC970(); virtual void vfn_0x50_006CC970(); virtual void vfn_0x54_006CC970(); virtual void vfn_0x58_006CC970(); virtual void vfn_0x5c_006CC970();
	virtual void vfn_0x60(); virtual void vfn_0x64_006CC970(); virtual void vfn_0x68_006CC970(); virtual void vfn_0x6c_006CC970(); virtual void vfn_0x70_006CC970(); virtual void vfn_0x74_006CC970();
	virtual void vfn_0x78_006CC970(); virtual void vfn_0x7c_006CC970(); virtual void vfn_0x80(); virtual void vfn_0x84_006CC970(); virtual void vfn_0x88_006CC970(); virtual void vfn_0x8c_006CC970();
	virtual void vfn_0x90_006CC970(); virtual void vfn_0x94_006CC970(); virtual void vfn_0x98_006CC970(); virtual void vfn_0x9c_006CC970(); virtual void vfn_0xa0_006CC970();
	virtual bool GetLotBaseTextureOccupant_006CC970(cISC4Lot *lot, cISC4LotBaseTexture_006CC970 **texture, int create);
	virtual void GetBoundaryLotTexture_006CC970(int *edges, uint32_t *texture, uint8_t *rotation, uint8_t *mirrored);
	virtual void SetEmptyLotBaseTexture(cISC4Lot *lot);
	// codegen-only as a helper: with the two comparisons written in place cl calls the element copy loop of push_back,
	// the binary expands it (plain form tested: 0.275)
	bool IsInsideCity_006CC970(int x, int z) const { return (uint32_t)x < cellCountX && (uint32_t)z < cellCountZ; }
	void RemoveBaseTexture_006CC970(cISC4Lot *lot);	// 0x6CAAF0
	char pad_0x04[0x20];
	cISC4LotManager *lotManager;	// +0x24
	cISC4OccupantManager *occupantManager;	// +0x28
	char pad_0x2c[0x20];
	uint32_t cellCountZ;	// +0x4c
	uint32_t cellCountX;	// +0x50
};
#pragma code_seg(".text$006CC970")
void cSC4LotDeveloper_006CC970::SetEmptyLotBaseTexture(cISC4Lot *lot)
{
	int zoneType = lot->GetZoneType();
	switch (zoneType)
	{
	case 0:
	case 11:
	case 12:
	case 15:
		RemoveBaseTexture_006CC970(lot);
		return;
	}
	cISC4ZoneManager *zoneManager = DAT_00b43d14_006CC970;
	uint32_t zoneColor = zoneManager->GetZoneDragColor(zoneType);
	cRGBA_006CC970 color;
	color.red = (uint8_t)(zoneColor >> 24);
	color.green = (uint8_t)(zoneColor >> 16);
	color.blue = (uint8_t)(zoneColor >> 8);
	color.alpha = zoneManager->GetZoneDisplayAlpha();
	cRect_006CC970 cityBounds_006CC970(0, 0, DAT_00b43cec_006CC970->CellCountX() - 1, DAT_00b43cec_006CC970->CellCountZ() - 1);
	cRect_006CC970 bounds;
	lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(bounds));
	bool drawEdges = true;
	if (zoneType >= 7 && zoneType <= 9)
	{
		uint8_t width;
		uint8_t depth;
		lot->GetSize(width, depth);
		if (width == 1 && depth == 1)
			drawEdges = false;
	}
	std::vector<cBaseTextureCell_006CC970> cells;
	for (int x = bounds.left; x <= bounds.right; ++x)
	{
		for (int z = bounds.top; z <= bounds.bottom; ++z)
		{
			if (IsInsideCity_006CC970(x, z))
			{
				int edges[4];
				edges[0] = 1;
				edges[1] = 1;
				edges[2] = 1;
				edges[3] = 1;
				if (drawEdges)
				{
					cISC4Lot *neighbour;
					--z;
					neighbour = 0;
					if (z >= cityBounds_006CC970.top && z <= cityBounds_006CC970.bottom)
						neighbour = lotManager->GetLot(x, z, false);
					if (neighbour == lot)
						edges[0] = 0;
					else if (lot->GetFacing() == 0)
						edges[0] = 2;
					z += 2;
					neighbour = 0;
					if (z >= cityBounds_006CC970.top && z <= cityBounds_006CC970.bottom)
						neighbour = lotManager->GetLot(x, z, false);
					if (neighbour == lot)
						edges[2] = 0;
					else if (lot->GetFacing() == 2)
						edges[2] = 2;
					--z;
					--x;
					neighbour = 0;
					if (x >= cityBounds_006CC970.left && x <= cityBounds_006CC970.right)
						neighbour = lotManager->GetLot(x, z, false);
					if (neighbour == lot)
						edges[3] = 0;
					else if (lot->GetFacing() == 3)
						edges[3] = 2;
					x += 2;
					neighbour = 0;
					if (x >= cityBounds_006CC970.left && x <= cityBounds_006CC970.right)
						neighbour = lotManager->GetLot(x, z, false);
					if (neighbour == lot)
						edges[1] = 0;
					else if (lot->GetFacing() == 1)
						edges[1] = 2;
					--x;
				}
				else
				{
					edges[0] = 0;
					edges[1] = 0;
					edges[2] = 0;
					edges[3] = 0;
				}
				cBaseTextureCell_006CC970 cell;
				cell.texture = 0;
				cell.rotation = 0;
				cell.mirrored = false;
				cell.field_0x0c[0] = 0xff;
				cell.field_0x0c[1] = 0xff;
				cell.color.alpha = 0xff;
				cell.color.blue = 0xff;
				cell.color.green = 0xff;
				cell.color.red = 0xff;
				cell.x = (uint8_t)x;
				cell.z = (uint8_t)z;
				uint8_t mirrored;
				GetBoundaryLotTexture_006CC970(edges, &cell.texture, &cell.rotation, &mirrored);
				cell.mirrored = mirrored != 0;
				cell.color = color;
				cell.field_0x0c[0] = 3;
				cells.push_back(cell);
			}
		}
	}
	cISC4LotBaseTexture_006CC970 *texture = 0;
	if (GetLotBaseTextureOccupant_006CC970(lot, &texture, 1))
	{
		texture->SetCells(cells.begin(), cells.size(), 0);
		cISC4Occupant *occupant = texture->AsOccupant();
		if (occupant->IsFlagSet(1))
		{
			occupantManager->MoveOccupant(occupant, 0);
			occupant->PostOccupantMessage(0x99ef1145, 0);
		}
		else
			occupantManager->InsertOccupant(occupant, 0);
		texture->Release();
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
