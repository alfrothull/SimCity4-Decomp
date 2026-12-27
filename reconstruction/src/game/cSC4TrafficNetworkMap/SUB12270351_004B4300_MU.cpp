#include <hash_map>
#include <vector>
#include <list>

typedef unsigned int uint32_t;

#define VFN4_004B4300(a) virtual void vfn_##a##0(); virtual void vfn_##a##4(); virtual void vfn_##a##8(); virtual void vfn_##a##c();

struct cCellRect_004B4300 { int left, top, right, bottom; };
class cISC4Occupant_004B4300
{
public:
	VFN4_004B4300(0x0) VFN4_004B4300(0x1)
	virtual void vfn_0x20_004B4300(); virtual void vfn_0x24_004B4300(); virtual void vfn_0x28_004B4300();
	virtual void GetBoundingCityCells(cCellRect_004B4300 &cells);              // +0x2c
};
class cISC4PathInfo_004B4300
{
public:
	VFN4_004B4300(0x0) VFN4_004B4300(0x1) VFN4_004B4300(0x2)
	virtual void vfn_0x30_004B4300();
	virtual bool IsIntersection(uint32_t pathType);       // +0x34
};
class cISC4NetworkOccupant_004B4300
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_004B4300();
	VFN4_004B4300(0x1) VFN4_004B4300(0x2) VFN4_004B4300(0x3) VFN4_004B4300(0x4) VFN4_004B4300(0x5) VFN4_004B4300(0x6) VFN4_004B4300(0x7) VFN4_004B4300(0x8) VFN4_004B4300(0x9) VFN4_004B4300(0xa) VFN4_004B4300(0xb)
	virtual cISC4Occupant_004B4300 *AsOccupant();              // +0xc0
	virtual cISC4PathInfo_004B4300 *GetPathInfo();    // +0xc4
};

// the traffic an occupant sends over its four edges; the types as in 0x004B4DE0
struct tEdgeState_004B4300
{
	uint32_t id;
	bool enabled;
	bool dirty;
	float x, y, z;
};
struct tOccupantTraffic_004B4300
{
	tEdgeState_004B4300 edges[4];
	bool active;                                          // +0x50
	std::vector<uint32_t> counts;                         // +0x54
	std::list<int> vehicles;                              // +0x60; int is the element of the integrated destructor 0x005650A0, the true one is a pointer or an id
	bool pending;                                         // +0x64
};
struct cOccupantHash_004B4300
{
	size_t operator()(cISC4NetworkOccupant_004B4300 *occupant) const { return reinterpret_cast<size_t>(occupant); }
};
typedef std::hash_map<cISC4NetworkOccupant_004B4300 *, tOccupantTraffic_004B4300, cOccupantHash_004B4300> OccupantTrafficMap_004B4300;

struct tNetworkTile_004B4300
{
	cISC4NetworkOccupant_004B4300 *occupant;
	char pad_0x04[0x50];
	tNetworkTile_004B4300 *next;                                   // +0x54
};
struct tCellOffset_004B4300 { short x, z; };
extern const tCellOffset_004B4300 DAT_00a8fdc4_004B4300[4];                 // the cell offsets of the four neighbors

class cSC4TrafficNetworkMap_004B4300
{
public:
	VFN4_004B4300(0x0) VFN4_004B4300(0x1) VFN4_004B4300(0x2)
	virtual void vfn_0x30_004B4300(); virtual void vfn_0x34_004B4300();
	virtual tNetworkTile_004B4300 *SafeGetTileInfoAtCell_004B4300(int x, int z);          // +0x38
	void UpdateEdges_004B4300(cISC4NetworkOccupant_004B4300 *occupant, OccupantTrafficMap_004B4300::iterator entry);   // 0x004AFC20
	void AddOccupant(cISC4NetworkOccupant_004B4300 *occupant);

	char pad_0x04[0x28 - 0x04];
	OccupantTrafficMap_004B4300 traffic;                           // +0x28
};

#pragma code_seg(".text$004B4300")
// adds an occupant that carries traffic and refreshes the edges of its neighbors
void cSC4TrafficNetworkMap_004B4300::AddOccupant(cISC4NetworkOccupant_004B4300 *occupant)
{
	if (occupant)
	{
		cISC4PathInfo_004B4300 *pathInfo = occupant->GetPathInfo();
		if (pathInfo && (pathInfo->IsIntersection(1) || pathInfo->IsIntersection(3)))
		{
			std::pair<OccupantTrafficMap_004B4300::iterator, bool> result = traffic.insert(OccupantTrafficMap_004B4300::value_type(occupant, tOccupantTraffic_004B4300()));
			if (result.second)
			{
				occupant->AddRef();
				UpdateEdges_004B4300(occupant, result.first);
			}
		}
		cCellRect_004B4300 cells;
		occupant->AsOccupant()->GetBoundingCityCells(cells);
		const tCellOffset_004B4300 *offset = DAT_00a8fdc4_004B4300;
		for (int side = 0; side < 4; ++side, ++offset)
		{
			for (tNetworkTile_004B4300 *tile = SafeGetTileInfoAtCell_004B4300(cells.left + offset->x, cells.top + offset->z); tile; tile = tile->next)
			{
				cISC4NetworkOccupant_004B4300 *neighbor = tile->occupant;
				OccupantTrafficMap_004B4300::iterator entry = traffic.find(neighbor);
				if (entry != traffic.end())
					UpdateEdges_004B4300(neighbor, entry);
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
