//@@block 00551C20
// cSC4TrafficAutomaton_00551C20: the automaton ahead of this one, on the planned path or on the current and the next tile.
#include <deque>

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1

class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cISC4NetworkOccupant_00551C20 : public cIGZUnknown
{
};
class cISC4PathInfo_00551C20 : public cIGZUnknown
{
};

template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	cRZAutoRefCount(const cRZAutoRefCount &other) : p(other.p)
	{
		if (p)
			p->AddRef();
	}
	~cRZAutoRefCount()
	{
		if (p)
			p->Release();
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }

	T *p;
};

class cSC4TrafficNetworkMap_00551C20
{
public:
	V4 V4 V4 V1 V1 V1
	virtual cISC4NetworkOccupant_00551C20 **GetTileInfoAtNeighborEdge(cISC4NetworkOccupant_00551C20 *occupant, uint8_t edge, int kind, int side);   // +0x3c
};
extern cSC4TrafficNetworkMap_00551C20 *DAT_00b43d54_00551C20;

struct sPathEntry_00551C20
{
	cRZAutoRefCount<cISC4NetworkOccupant_00551C20> occupant;
	uint32_t pathKey;
	bool field_0x08;
};

class cSC4TrafficAutomaton_00551C20
{
public:
	cSC4TrafficAutomaton_00551C20 *FindLeaderInTile_00551C20(cISC4NetworkOccupant_00551C20 *occupant, uint32_t pathKey, uint32_t entryMask, uint32_t exitMask);   // 0x0054FC30
	cSC4TrafficAutomaton_00551C20 *FindLeader();

	char pad_0x000[0x1ec];
	cRZAutoRefCount<cISC4NetworkOccupant_00551C20> occupant;   // +0x1ec
	cRZAutoRefCount<cISC4PathInfo_00551C20> pathInfo;          // +0x1f0
	union
	{
		uint32_t pathKey;               // +0x1f4
		struct
		{
			uint8_t entryEdge;
			uint8_t exitEdge;
			uint8_t field_0x1f6;
			uint8_t side;               // +0x1f7, low half
		} path;
	};
	char pad_0x1f8[0x204 - 0x1f8];
	std::deque<sPathEntry_00551C20> pathEntries;   // +0x204
};

#pragma code_seg(".text$00551C20")
cSC4TrafficAutomaton_00551C20 *cSC4TrafficAutomaton_00551C20::FindLeader()
{
	cSC4TrafficAutomaton_00551C20 *leader = 0;
	if (pathEntries.size() >= 2)
	{
		for (std::deque<sPathEntry_00551C20>::iterator it = pathEntries.begin(); it != pathEntries.end() && !leader; ++it)
			leader = FindLeaderInTile_00551C20(it->occupant, it->pathKey, 0x0fff00ff, 0x0fffff00);
	}
	else if (occupant)
	{
		cSC4TrafficAutomaton_00551C20 *ahead = FindLeaderInTile_00551C20(occupant, pathKey, 0x0fff00ff, 0x0fffff00);
		if (!ahead)
		{
			uint8_t entryEdge = path.entryEdge;
			uint32_t side = path.side & 0xf;
			cISC4NetworkOccupant_00551C20 **neighbor = DAT_00b43d54_00551C20->GetTileInfoAtNeighborEdge(occupant, entryEdge, 0, side);
			if (neighbor)
				return FindLeaderInTile_00551C20(*neighbor, (((uint8_t)((entryEdge + 2) % 4) | (side << 16)) << 8) | 0xff, 0x0f00ff00, 0x0f00ff00);
		}
		return ahead;
	}
	return leader;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
