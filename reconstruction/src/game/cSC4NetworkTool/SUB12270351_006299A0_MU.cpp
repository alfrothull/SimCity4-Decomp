#include <set>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

void operator delete(void *memory);     // 0x5E5620
void operator delete[](void *memory);   // 0x5E5620

struct tCell_006299A0
{
	int32_t x, z;
	tCell_006299A0() {}
	tCell_006299A0(int32_t cellX, int32_t cellZ) : x(cellX), z(cellZ) {}
	tCell_006299A0(const tCell_006299A0 &other) : x(other.x), z(other.z) {}
};

// a run of cells of the dragged network: indices of the first and last cell
struct tCellRun_006299A0
{
	uint32_t first, last;
	int32_t type;
};
struct tPathTile_006299A0
{
	tCell_006299A0 cell;
	char pad_0x08[12];
};
struct tCellInfo_006299A0
{
	char pad_0x00[0x56];
	bool isFixed;   // 0x56: such a cell needs no demolition
};

// two-dimensional array with one allocation per row, vtable 0xA86364
class cCellGrid_006299A0
{
public:
	~cCellGrid_006299A0()
	{
		if (rows)
		{
			for (uint32_t row = 0; row < rowCount; ++row)
				delete[] rows[row];
			delete[] rows;
		}
	}
	virtual void vfn_0x00_006299A0();

private:
	uint32_t rowCount;     // +0x04
	uint32_t columnCount;
	uint32_t field_0x0c;
	char **rows;           // +0x10
};
struct cDemolitionRegion_006299A0
{
	int32_t bounds[4];
	cCellGrid_006299A0 cells;       // 0x10
};

typedef std::set<cRZAutoRefCount<cIGZUnknown> > tOccupantSet_006299A0;
void UpdateHighlights_006299A0(tOccupantSet_006299A0 *previous, tOccupantSet_006299A0 *current);   // 0x61F5D0
bool ComputeDemolition_006299A0(std::vector<tCell_006299A0> *cells, cDemolitionRegion_006299A0 **region, void *costs, tOccupantSet_006299A0 *occupants, int32_t networkType);   // 0x61F7C0

class cSC4NetworkTool_006299A0
{
public:
	virtual void vfn_0x00_006299A0(); virtual void vfn_0x04_006299A0(); virtual void vfn_0x08_006299A0(); virtual void vfn_0x0c_006299A0();
	virtual void vfn_0x10_006299A0(); virtual void vfn_0x14_006299A0(); virtual void vfn_0x18_006299A0(); virtual void vfn_0x1c_006299A0();
	virtual void vfn_0x20_006299A0(); virtual void vfn_0x24_006299A0(); virtual void vfn_0x28_006299A0(); virtual void vfn_0x2c_006299A0();
	virtual void vfn_0x30_006299A0(); virtual void vfn_0x34_006299A0(); virtual void vfn_0x38_006299A0(); virtual void vfn_0x3c_006299A0();
	virtual void vfn_0x40_006299A0();
	virtual void ClearOccupantHighlights_006299A0();     // 0x44

	int32_t UpdateDemolition(int32_t count);

private:
	tCellInfo_006299A0 *GetCellInfo_006299A0(int32_t x, int32_t z) { return GetCellInfo_006299A0((z << 16) + x); }
	tCellInfo_006299A0 *GetCellInfo_006299A0(uint32_t key);   // 0x633220

	char pad_0x04[0x50];
	std::vector<tCellRun_006299A0> runs;             // 0x54
	std::vector<tCell_006299A0> cells;               // 0x60
	char pad_0x6c[0xc];
	int32_t runCount;                       // 0x78
	char pad_0x7c[0x74];
	std::vector<tPathTile_006299A0> path;            // 0xf0
	char pad_0xfc[0x114];
	cDemolitionRegion_006299A0 *demolitionRegion;    // 0x210
	tOccupantSet_006299A0 demolishedOccupants;       // 0x214
	char demolitionCosts[0x144];            // 0x220
	int32_t networkType;                    // 0x364
};

#pragma code_seg(".text$006299A0")
// Collects the cells of the dragged network that still need demolition and works out what would be torn down there.
int32_t cSC4NetworkTool_006299A0::UpdateDemolition(int32_t count)
{
	if (runCount == 0)
	{
		ClearOccupantHighlights_006299A0();
		return 0;
	}
	std::vector<tCell_006299A0> demolitionCells;
	for (int32_t i = 0; i < runCount; i++)
	{
		if (runs[i].type != 3)
		{
			for (uint32_t j = runs[i].first; j <= runs[i].last; j++)
			{
				tCell_006299A0 cell(cells[j].x, cells[j].z);
				tCellInfo_006299A0 *info = GetCellInfo_006299A0(cell.x, cell.z);
				if (!info || !info->isFixed)
					demolitionCells.push_back(cell);
			}
		}
	}
	for (std::vector<tPathTile_006299A0>::iterator it = path.begin(), last = path.end(); it != last; ++it)
	{
		tCellInfo_006299A0 *info = GetCellInfo_006299A0(it->cell.x, it->cell.z);
		if (!info || !info->isFixed)
			demolitionCells.push_back(tCell_006299A0(it->cell.x, it->cell.z));
	}
	delete demolitionRegion;
	demolitionRegion = 0;
	tOccupantSet_006299A0 occupants;
	bool affordable = ComputeDemolition_006299A0(&demolitionCells, &demolitionRegion, demolitionCosts, &occupants, networkType);
	UpdateHighlights_006299A0(&demolishedOccupants, &occupants);
	demolishedOccupants.swap(occupants);
	return affordable ? count : count - 1;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
