#include <vector>
#include <list>
#include <set>
#include <hash_set>
#include "cRZAutoRefCount.h"
#include "gzcom.h"
struct tCellPoint_0062CD50
{
	int x; int z;
	tCellPoint_0062CD50() : x(0), z(0) {}
	tCellPoint_0062CD50(int cellX, int cellZ) : x(cellX), z(cellZ) {}
	tCellPoint_0062CD50(const tCellPoint_0062CD50 &other) : x(other.x), z(other.z) {}
	tCellPoint_0062CD50 &operator=(const tCellPoint_0062CD50 &other) { x = other.x; z = other.z; return *this; }
};
struct tPathStep_0062CD50 { int first, second, kind; tPathStep_0062CD50() : first(0), second(0), kind(0) {} };
struct tPlacedPieceTile_0062CD50 { char pad_0x00[0x44]; std::vector<int> values; };                 // 0x50 bytes
struct tPlacedPiece_0062CD50                                                                        // 0x28 bytes
{
	uint32_t pieceId;
	int x, z;
	int field_0x0c, field_0x10, field_0x14;
	bool field_0x18;
	std::vector<int> values;                          // +0x1c
};
struct tPlacedPieceGroup_0062CD50                                                                      // 0x28 bytes
{
	uint32_t pieceId;
	int x, z;
	int field_0x0c, field_0x10, field_0x14;
	bool field_0x18;
	std::vector<tPlacedPieceTile_0062CD50> tiles;              // +0x1c
};
struct tPlacedPoint_0062CD50 { int field_0x00[4]; };
struct tHighwayCell_0062CD50 { int x, z; int field_0x08[3]; };                                      // 0x14 bytes
struct tNetworkCellInfo_0062CD50 { char pad_0x00[0x56]; bool occupied; };
struct cSC4NetworkWorldCache_0062CD50 { char pad_0x00[0x34]; void Clear(); };                       // 0x647B20
void FreeArray_0062CD50(void *memory);                         // 0x5E5620
void operator delete[](void *memory);                 // 0x5E5620
struct tGrid_0062CD50                                          // vtable 0xA86364
{
	virtual void vfn_0x00_0062CD50();
	uint32_t rowCount;                                // +0x04
	int field_0x08, field_0x0c;
	int **rows;                                       // +0x10
	~tGrid_0062CD50()
	{
		if (rows)
		{
			for (uint32_t i = 0; i < rowCount; i++)
				delete[] rows[i];
			delete[] rows;
		}
	}
};
struct cDemolitionRegion_0062CD50
{
	int field_0x00[4];
	tGrid_0062CD50 grid;                                       // +0x10
	void operator delete(void *memory) { FreeArray_0062CD50(memory); }
};
class cSC4NetworkTool_0062CD50;
struct cSC4NetworkPieceInfo_0062CD50
{
	char pad_0x00[0x28];
	std::vector<tCellPoint_0062CD50> cells;                    // +0x28
	int GetNetworkType();                             // 0x6099A0
	int CheckPlacement(int x, int z, cSC4NetworkTool_0062CD50 *tool);   // 0x609A00, 0 = accepted
};
cSC4NetworkPieceInfo_0062CD50 *GetPieceInfo_0062CD50(uint32_t pieceId);          // 0x625380

bool ComputeDemolition_0062CD50(const std::vector<tCellPoint_0062CD50> &cells, cDemolitionRegion_0062CD50 **region, __int64 *cost, std::set<cRZAutoRefCount<cIGZUnknown> > &blockers, int networkType);   // 0x61F7C0
void PlayConstruction_0062CD50(std::list<int> *segments, bool);         // 0x605B30

class cSC4NetworkTool_0062CD50
{
public:
	virtual void vfn_0x00_0062CD50(); virtual void vfn_0x04_0062CD50(); virtual void vfn_0x08_0062CD50(); virtual void vfn_0x0c_0062CD50(); virtual void vfn_0x10_0062CD50(); virtual void vfn_0x14_0062CD50(); virtual void vfn_0x18_0062CD50(); virtual void vfn_0x1c_0062CD50(); virtual void vfn_0x20_0062CD50(); virtual void vfn_0x24_0062CD50(); virtual void vfn_0x28_0062CD50(); virtual void vfn_0x2c_0062CD50(); virtual void vfn_0x30_0062CD50(); virtual void vfn_0x34_0062CD50(); virtual void vfn_0x38_0062CD50(); virtual void vfn_0x3c_0062CD50(); virtual void vfn_0x40_0062CD50(); virtual void vfn_0x44_0062CD50(); virtual void vfn_0x48_0062CD50(); virtual void vfn_0x4c_0062CD50(); virtual void vfn_0x50_0062CD50(); virtual void vfn_0x54_0062CD50(); virtual void vfn_0x58_0062CD50(); virtual void vfn_0x5c_0062CD50(); virtual void vfn_0x60_0062CD50(); virtual void vfn_0x64_0062CD50(); virtual void vfn_0x68_0062CD50(); virtual void vfn_0x6c_0062CD50(); virtual void vfn_0x70_0062CD50(); virtual void vfn_0x74_0062CD50(); virtual void vfn_0x78_0062CD50(); virtual void vfn_0x7c_0062CD50(); virtual void vfn_0x80_0062CD50(); virtual void vfn_0x84_0062CD50(); virtual void vfn_0x88_0062CD50(); virtual void vfn_0x8c_0062CD50(); virtual void vfn_0x90_0062CD50(); virtual void vfn_0x94_0062CD50(); virtual void vfn_0x98_0062CD50(); virtual void vfn_0x9c_0062CD50(); virtual void vfn_0xa0_0062CD50(); virtual void vfn_0xa4_0062CD50(); virtual void vfn_0xa8_0062CD50(); virtual void vfn_0xac_0062CD50(); virtual void vfn_0xb0_0062CD50(); virtual void vfn_0xb4_0062CD50(); virtual void vfn_0xb8_0062CD50(); virtual void vfn_0xbc_0062CD50(); virtual void vfn_0xc0_0062CD50(); virtual void vfn_0xc4_0062CD50(); virtual void vfn_0xc8_0062CD50(); virtual void vfn_0xcc_0062CD50(); virtual void vfn_0xd0_0062CD50(); virtual void vfn_0xd4_0062CD50(); virtual void vfn_0xd8_0062CD50();
	virtual void vfn_0xDC_0062CD50(void *from, std::list<int> *segments, int);                   // +0xdc
	virtual bool CanTilesBeSupportedOnTerrain_0062CD50(int networkType);   // +0xe0
	virtual void vfn_0xe4_0062CD50(std::vector<void *> *occupants);
	virtual void vfn_0xe8_0062CD50(); virtual void vfn_0xec_0062CD50();
	virtual void vfn_0xf0_0062CD50();
	virtual void vfn_0xf4_0062CD50(); virtual void vfn_0xf8_0062CD50(); virtual void vfn_0xfc_0062CD50(); virtual void vfn_0x100_0062CD50(); virtual void vfn_0x104_0062CD50(); virtual void vfn_0x108_0062CD50(); virtual void vfn_0x10c_0062CD50();
	virtual void CheckForReservedTiles_0062CD50(int *count, int networkType, int);                        // +0x110
	virtual void vfn_0x114_0062CD50();
	virtual void vfn_0x118_0062CD50();
	virtual void vfn_0x11c_0062CD50(int networkType);
	bool InsertIsolatedHighwayIntersection(int x, int z, uint32_t pieceId, bool commit);
	tNetworkCellInfo_0062CD50 *GetCellInfo_0062CD50(int cellKey);       // 0x633220
	tNetworkCellInfo_0062CD50 *GetCellInfo_0062CD50(int x, int z) { return GetCellInfo_0062CD50((z << 16) + x); }
	void FUN_006384e0_0062CD50();
	void FUN_0063b7f0_0062CD50(int);
	void FUN_006355c0_0062CD50();
	int FUN_00635cb0_0062CD50(int networkType, int);
	bool FUN_00637a80_0062CD50(int pass);
	void FUN_00629cf0_0062CD50();
	void FUN_00629eb0_0062CD50(std::vector<void *> *occupants);
	void FUN_0062c4b0_0062CD50(std::list<int> *segments);

	char pad_0x08[0x1c - 0x08];
	cSC4NetworkWorldCache_0062CD50 worldCache;                 // +0x1c
	bool buildForReal;                                // +0x50
	char pad_0x51[3];
	std::vector<tPathStep_0062CD50> steps;                     // +0x54
	std::vector<tCellPoint_0062CD50> stepPoints;               // +0x60
	char pad_0x6c[0x74 - 0x6c];
	int startStep;                                    // +0x74
	int cellCount;                                    // +0x78
	int field_0x7c;                                   // +0x7c
	char pad_0x80[4];
	std::hash_set<unsigned long> cellTable;                             // +0x84
	std::vector<tPathStep_0062CD50> segments;                  // +0x98
	char pad_0xa4[0xcc - 0xa4];
	std::vector<tPlacedPiece_0062CD50> pieces;                 // +0xcc
	std::vector<tPlacedPieceGroup_0062CD50> pieceGroups;       // +0xd8
	std::vector<tPlacedPoint_0062CD50> placedPoints;           // +0xe4
	std::vector<tHighwayCell_0062CD50> highwayCells;           // +0xf0
	char pad_0xfc[0x20c - 0xfc];
	uint32_t failureReason;                           // +0x20c
	cDemolitionRegion_0062CD50 *demolitionRegion;                            // +0x210
	char pad_0x214[0x220 - 0x214];
	__int64 demolitionCost;                            // +0x220
	char pad_0x228[0x35c - 0x228];
	int defaultNetworkType;                           // +0x35c
	int field_0x360;
	int networkType;                                   // +0x364
};
// Copy constructor of std::vector<int>, 0x006251F0 (already merged as GM1588_006251F0_MU.cpp). This body compiles to the
// same 120 bytes as the binary, which copies with a loop (the header here calls memmove). It has to be visible: with the
// header form or a declaration only, 0062CD50 does not match (0.108). The function reaches it
// only through push_back (0x0062C0F0).
template <> std::vector<int>::vector(const std::vector<int> &other)
	: _Vector_base<int, allocator<int> >(other.size(), other.get_allocator())
{
	const int *source = other._M_start;
	int *target = _M_start;
	for (int count = other._M_finish - other._M_start; count > 0; --count)
	{
		*target = *source;
		++source;
		++target;
	}
	_M_finish = target;
}

#pragma code_seg(".text$0062CD50")
bool cSC4NetworkTool_0062CD50::InsertIsolatedHighwayIntersection(int x, int z, uint32_t pieceId, bool commit)
{
    cellTable.clear();
    segments.clear();
    worldCache.Clear();
    pieces.clear();
    pieceGroups.clear();
    placedPoints.clear();
    buildForReal = commit;
    cSC4NetworkPieceInfo_0062CD50 *pieceInfo = GetPieceInfo_0062CD50(pieceId);
    int pieceNetworkType = pieceInfo->GetNetworkType();
    pieces.push_back(tPlacedPiece_0062CD50());
    tPlacedPiece_0062CD50 &piece = pieces.back();
    piece.x = x;
    piece.z = z;
    piece.field_0x0c = 0;
    piece.field_0x10 = 0;
    piece.field_0x14 = 0;
    piece.pieceId = pieceId;
    tPathStep_0062CD50 firstStep;
    steps.clear();
    steps.push_back(firstStep);
    tCellPoint_0062CD50 point(x, z);
    stepPoints.clear();
    stepPoints.push_back(point);
    startStep = 1;
    cellCount = 1;
    field_0x7c = 0;
    {
        std::vector<tCellPoint_0062CD50> cells;
        for (std::vector<tCellPoint_0062CD50>::iterator it = pieceInfo->cells.begin(), end = pieceInfo->cells.end(); it != end; ++it)
        {
            point.x = it->x + x;
            point.z = it->z + z;
            cells.push_back(point);
        }
        for (std::vector<tHighwayCell_0062CD50>::iterator it = highwayCells.begin(), end = highwayCells.end(); it != end; ++it)
        {
            tNetworkCellInfo_0062CD50 *info = GetCellInfo_0062CD50(it->x, it->z);
            if (!info || !info->occupied)
            {
                point.x = it->x;
                point.z = it->z;
                cells.push_back(point);
            }
        }
        delete demolitionRegion;
        demolitionRegion = 0;
        std::set<cRZAutoRefCount<cIGZUnknown> > blockers;
        demolitionCost = 0;
        if (!ComputeDemolition_0062CD50(cells, &demolitionRegion, &demolitionCost, blockers, networkType))
        {
            return false;
        }
    }
    int count = cellCount;
    CheckForReservedTiles_0062CD50(&count, pieceNetworkType, 1);
    if (count < cellCount)
    {
        failureReason = 0xf0000002;
        return false;
    }
    vfn_0x11c_0062CD50(pieceNetworkType);
    FUN_006384e0_0062CD50();
    if (pieceInfo->CheckPlacement(x, z, this) != 0)
    {
        failureReason = 0xf0000007;
        return false;
    }
    FUN_0063b7f0_0062CD50(1);
    FUN_006355c0_0062CD50();
    if (FUN_00635cb0_0062CD50(pieceNetworkType, 0) < 1)
    {
        failureReason = 0xf0000007;
        return false;
    }
    bool placed = false;
    for (int pass = 0; pass < 3 && !placed; pass++)
    {
        placed = FUN_00637a80_0062CD50(pass) && CanTilesBeSupportedOnTerrain_0062CD50(pieceNetworkType);
    }
    if (!placed)
    {
        placed = FUN_00637a80_0062CD50(3);
        if (!placed)
        {
            failureReason = 0xf0000006;
            return placed;
        }
        placed = CanTilesBeSupportedOnTerrain_0062CD50(defaultNetworkType);
        if (!placed)
        {
            failureReason = 0xf0000008;
            return placed;
        }
    }
    if (buildForReal)
    {
        std::vector<void *> occupants;
        vfn_0x118_0062CD50();
        vfn_0xf0_0062CD50();
        vfn_0xe4_0062CD50(&occupants);
        FUN_00629cf0_0062CD50();
        FUN_00629eb0_0062CD50(&occupants);
    }
    std::list<int> placedSegments;
    vfn_0xDC_0062CD50(&segments, &placedSegments, 0);
    FUN_0062c4b0_0062CD50(&placedSegments);
    PlayConstruction_0062CD50(&placedSegments, true);
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
