#include <vector>
#include <list>
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"

struct CellRect_004B4120 { int left, top, right, bottom; };

// pool page: 8 KB aligned, free list at +8, used count at +0xc
struct PoolPage_004B4120 { PoolPage_004B4120 *next, *prev; void *freeList; int usedCount; };
struct PagePool_004B4120
{
	void FreePage(PoolPage_004B4120 *page);              // 0x0090D031
	void ReturnPage(PoolPage_004B4120 *page);            // 0x0090CFF9
};
extern PagePool_004B4120 gTileInfoPool_004B4120;                  // 0x00B09588

// same members as in the integrated Clear() of this grid (004B3B40)
struct TileInfo_004B4120
{
	cISC4NetworkOccupant *occupant;                    // +0x00
	std::vector<std::vector<int> > field_0x04;
	std::vector<int> field_0x10;
	std::list<int> field_0x1c;
	char pad_0x20[0x54 - 0x20];
	TileInfo_004B4120 *next;                             // +0x54

	void operator delete(void *p)
	{
		PoolPage_004B4120 *page = reinterpret_cast<PoolPage_004B4120 *>(reinterpret_cast<unsigned>(p) & 0xffffe000);
		*static_cast<void **>(p) = page->freeList;
		page->freeList = p;
		if (--page->usedCount == 0)
			gTileInfoPool_004B4120.FreePage(page);
		else if (page->usedCount == 0x40000045)
			gTileInfoPool_004B4120.ReturnPage(page);
	}
};

class cOccupantTileGrid_004B4120
{
public:
	bool RemoveOccupant(cISC4NetworkOccupant *occupant);
private:
	void RemoveOccupantInfo_004B4120(cISC4NetworkOccupant *occupant);           // 0x004B3620
	void RemoveOccupantReferences_004B4120(cISC4NetworkOccupant *occupant);     // 0x004B3C80
	void ReleaseTileInfo_004B4120(TileInfo_004B4120 *info);                       // 0x004AFB10
	void OnBoundsChanged_004B4120(cISC4NetworkOccupant *occupant, CellRect_004B4120 *bounds);   // 0x004B34A0
	TileInfo_004B4120 **GetTile_004B4120(int x, int z) { return &mTiles[(z << mWidthShift) + x]; }

	char pad_0x00[0x18];
	TileInfo_004B4120 **mTiles;                          // +0x18
	int mWidth, mHeight;
	unsigned char mWidthShift;                  // +0x24
};

#pragma code_seg(".text$004B4120")
bool cOccupantTileGrid_004B4120::RemoveOccupant(cISC4NetworkOccupant *occupant)
{
	RemoveOccupantInfo_004B4120(occupant);
	RemoveOccupantReferences_004B4120(occupant);
	CellRect_004B4120 bounds;
	occupant->AsOccupant()->GetBoundingCityCells(reinterpret_cast<SC4Rect<int32_t> &>(bounds));
	for (int x = bounds.left; x <= bounds.right; x++)
	{
		for (int z = bounds.top; z <= bounds.bottom; z++)
		{
			TileInfo_004B4120 **link = GetTile_004B4120(x, z);
			if (link)
			{
				TileInfo_004B4120 *info = *link;
				while (info)
				{
					if (info->occupant == occupant)
					{
						*link = info->next;
						ReleaseTileInfo_004B4120(info);
						delete info;
						info = *link;
					}
					else
					{
						link = &info->next;
						info = *link;
					}
				}
			}
		}
	}
	OnBoundsChanged_004B4120(occupant, &bounds);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// fixes-bug: the recorded draft called 004AFB10 (which releases the occupant and the list items) on the tile record after it was deleted; the original calls it before the delete
