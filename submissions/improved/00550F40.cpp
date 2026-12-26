#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
typedef unsigned char uint8_t;
template <class T> struct cRZAutoRefCount
{
	T *p;
	T *operator->() const { return p; }
	operator T *() const { return p; }
	cRZAutoRefCount &operator=(T *q)
	{
		if (q != p) { T *old = p; if (q) q->AddRef(); p = q; if (old) old->Release(); }
		return *this;
	}
};
struct cPathTable_00550F40
{
	V4 V4 V1
	virtual void vfn_0x24(int networkType, uint8_t fromEdge, int excludedEdge, void *weights, unsigned *pathId, int arg);   // +0x24
};
struct cISC4NetworkOccupant_00550F40
{
	V1
	virtual void AddRef();    // +0x04
	virtual void Release();   // +0x08
	V16 V16 V4 V4 V4 V1 V1
	virtual cPathTable_00550F40 *vfn_0xc4();   // +0xc4
	V1 V1 V1
	virtual bool HasEdgeConnection(int networkType, uint8_t fromEdge, uint8_t toEdge);   // +0xd4
};
typedef cISC4NetworkOccupant_00550F40 *NetworkOccupantPtr_00550F40;
struct cNetworkLayer_00550F40
{
	V4 V4 V4 V1 V1 V1
	virtual NetworkOccupantPtr_00550F40 *vfn_0x3c(unsigned cell, unsigned pathId, int arg, int networkType);   // +0x3c
};
struct cNetworkManager_00550F40
{
	V16 V16 V4 V4
	virtual cNetworkLayer_00550F40 *vfn_0xa0();   // +0xa0
};
extern cNetworkManager_00550F40 *DAT_00b43cec;
extern char DAT_00b21d78[];
struct tSourceNode_00550F40 { unsigned cell; unsigned pathId; };
struct tLookaheadNode_00550F40
{
	cRZAutoRefCount<cISC4NetworkOccupant_00550F40> occupant;
	unsigned pathId;
	bool flag;
};
struct cSC4TrafficAutomaton_00550F40
{
	V64 V64 V4 V4 V4 V1
	virtual bool vfn_0x234();
	uint8_t FUN_0054e6f0(cISC4NetworkOccupant_00550F40 *occupant, NetworkOccupantPtr_00550F40 *info, uint8_t fromEdge, uint8_t *edges);
	bool FUN_0054ea30();
	bool ChooseLookaheadTile(const tSourceNode_00550F40 &from, tLookaheadNode_00550F40 &to);
};
#pragma code_seg(".text$00550F40")
bool cSC4TrafficAutomaton_00550F40::ChooseLookaheadTile(const tSourceNode_00550F40 &from, tLookaheadNode_00550F40 &to)
{
	cNetworkLayer_00550F40 *layer = DAT_00b43cec->vfn_0xa0();
	unsigned pathId = from.pathId;
	int networkType = (pathId >> 24) & 0xf;
	uint8_t currentEdge = (uint8_t)(pathId >> 8);
	unsigned cell = from.cell;
	NetworkOccupantPtr_00550F40 *info = layer->vfn_0x3c(cell, pathId, 0, networkType);
	if (info)
	{
		to.occupant = *info;
		if (to.occupant)
		{
			uint8_t fromEdge = ((uint8_t)pathId + 2) % 4;
			cPathTable_00550F40 *table = to.occupant->vfn_0xc4();
			uint8_t edges[4];
			uint8_t edgeCount = FUN_0054e6f0(to.occupant, info, fromEdge, edges);
			uint8_t i;
			for (i = 0; i < 4; i++)
			{
				uint8_t edge = edges[i];
				if (vfn_0x234() && edge == currentEdge)
					continue;
				if (to.occupant->HasEdgeConnection(networkType, fromEdge, edge))
				{
					to.pathId = (((networkType << 16) | fromEdge) << 8) | edge;
					break;
				}
				if (i < edgeCount && !FUN_0054ea30())
				{
					table->vfn_0x24(networkType, fromEdge, 0xff, DAT_00b21d78, &to.pathId, 0);
					to.flag = true;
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
// fixes-bug: wrong parameter type: the edge argument of the +0x24 call is a byte that the original pushes unextended, the old draft declared it int (extra movsx; same value, no change in behaviour); rel 0.014 -> 0.028
// improves: 00550F40
