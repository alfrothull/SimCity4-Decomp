typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount &operator=(const cRZAutoRefCount &other)
	{
		if (other.p != p)
		{
			T *old = p;
			T *object = other.p;
			if (object)
				object->AddRef();
			p = object;
			if (old)
				old->Release();
		}
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }

private:
	T *p;
};

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

class cRZRandom;   // the generator at 0x00B21D78

class cISC4PathInfo
{
public:
	V4 V4 V1
	// Picks one of the paths from an edge; 0xff as the other edge stands for any.
	virtual void *GetRandomPathWildcard(int travelType, uint8_t fromEdge, uint8_t toEdge, cRZRandom *random, uint32_t *pathId, float *length);   // +0x24
};

class cISC4NetworkOccupant
{
public:
	V1
	virtual uint32_t AddRef();    // +0x04
	virtual uint32_t Release();   // +0x08
	V16 V16 V4 V4 V4 V1 V1
	virtual cISC4PathInfo *GetPathInfo();   // +0xc4
	V1 V1 V1
	virtual bool PathConnectionExists(int travelType, uint8_t fromEdge, uint8_t toEdge);   // +0xd4
};

struct tTileInfo
{
	cRZAutoRefCount<cISC4NetworkOccupant> occupant;
};

class cISC4TrafficNetwork
{
public:
	V4 V4 V4 V1 V1 V1
	virtual tTileInfo *GetTileInfoAtNeighborEdge(cISC4NetworkOccupant *occupant, uint8_t edge, bool create, int travelType);   // +0x3c
};

class cISC4City
{
public:
	V16 V16 V4 V4
	virtual cISC4TrafficNetwork *GetTrafficNetwork();   // +0xa0
};
extern cISC4City *DAT_00b43cec;
extern cRZRandom DAT_00b21d78;

// A path id holds the travel type in bits 24 to 27, the edge a path comes from in bits 8 to 15 and the edge it leads to in bits 0 to 7.
inline int GetTravelType(uint32_t pathId) { return (pathId >> 24) & 0xf; }
inline uint8_t GetFromEdge(uint32_t pathId) { return (uint8_t)(pathId >> 8); }
inline uint32_t MakePathId(int travelType, uint8_t fromEdge, uint8_t toEdge) { return (((travelType << 16) | fromEdge) << 8) | toEdge; }

class cSC4TrafficAutomaton
{
public:
	struct tLookaheadNode
	{
		cRZAutoRefCount<cISC4NetworkOccupant> occupant;
		uint32_t pathId;
		bool deadEnd;
	};

	V64 V64 V4 V4 V4 V1
	virtual bool IsTrain();   // +0x234
	V16 V4 V4 V1
	virtual bool ChooseLookaheadTileByDensity(const tLookaheadNode &from, tLookaheadNode &next);   // +0x29c

private:
	// codegen-only: the getter; known only from the bytes, the direct call gives other code
	static inline cISC4PathInfo *GetPathInfo(cISC4NetworkOccupant *occupant)
	{
		return occupant->GetPathInfo();
	}
	// Fills in the edges in the order of preference, returns a count (used below as the number of them that carry traffic).
	uint8_t GetEdgesByDensity(cISC4NetworkOccupant *occupant, tTileInfo *info, uint8_t fromEdge, uint8_t *edges);   // 0x0054E6F0
	bool MustKeepToEdges();   // 0x0054EA30
};

// Chooses the tile and the path that follow a lookahead node: the first edge in the order of traffic density that has a connection.
#pragma code_seg(".text$00550F40")
bool cSC4TrafficAutomaton::ChooseLookaheadTileByDensity(const tLookaheadNode &from, tLookaheadNode &next)
{
	cISC4TrafficNetwork *network = DAT_00b43cec->GetTrafficNetwork();
	uint32_t pathId = from.pathId;
	int travelType = GetTravelType(pathId);
	uint8_t previousEdge = GetFromEdge(pathId);
	tTileInfo *info = network->GetTileInfoAtNeighborEdge(from.occupant, (uint8_t)pathId, false, travelType);
	if (info)
	{
		next.occupant = info->occupant;
		if (next.occupant)
		{
			uint8_t fromEdge = ((uint8_t)pathId + 2) % 4;
			cISC4PathInfo *pathInfo = GetPathInfo(next.occupant);
			uint8_t edges[4];
			uint8_t edgeCount = GetEdgesByDensity(next.occupant, info, fromEdge, edges);
			uint8_t i;
			for (i = 0; i < 4; i++)
			{
				uint8_t edge = edges[i];
				if (IsTrain() && edge == previousEdge)
					continue;
				if (next.occupant->PathConnectionExists(travelType, fromEdge, edge))
				{
					// codegen-only: the travel type is taken from the id once more; known only from the bytes
					next.pathId = MakePathId(GetTravelType(pathId), fromEdge, edge);
					break;
				}
				if (i < edgeCount && !MustKeepToEdges())
				{
					pathInfo->GetRandomPathWildcard(travelType, fromEdge, 0xff, &DAT_00b21d78, &next.pathId, 0);
					next.deadEnd = true;
					break;
				}
			}
			if (i < 4)
				return true;
		}
	}
	return false;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
