#include <deque>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cISC4NetworkOccupant.h"

typedef std::vector<cS3DVector3> cPathPoints_00553AA0;

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

class cISC4PathInfo_00553AA0
{
public:
	V1 V1 V1
	virtual cPathPoints_00553AA0 *GetPath(int pathId, int);                              // +0x0c
};
struct tLookaheadNode_00553AA0                                // 12 bytes, ten in each node of the deque
{
	cRZAutoRefCount<cISC4NetworkOccupant> occupant;
	int pathId;
	bool deadEnd;
};
typedef std::deque<tLookaheadNode_00553AA0> cLookaheadTiles_00553AA0;
typedef cLookaheadTiles_00553AA0::iterator tLookaheadIterator_00553AA0;
class cSC4TrafficAutomaton_00553AA0                           // vtable 0x00A9C068; node as in the matched 0x00554870
{
public:
	V4 V4 V4 V1
	virtual void Remove(bool);                                                  // +0x34
	V16 V1
	virtual bool CheckAutomataFlag_00553AA0(int flag);                                             // +0x7c
	V16 V16 V4 V4 V4 V1 V1 V1
	virtual void HandleReachedRouteDestination_00553AA0();                                               // +0x13c
	V4 V4
	virtual bool GetSpecialRouteFlag_00553AA0();                                                 // +0x160
	V16 V16 V4 V4 V1 V1
	virtual void StartTrip_00553AA0(cISC4NetworkOccupant *occupant, int pathId, bool);          // +0x20c
	V4 V4
	virtual const cS3DVector3 &GetPathPos_00553AA0();                               // +0x230
	V16 V4 V4
	virtual bool ChooseNewDestination();                                        // +0x294
	virtual bool ChooseLookaheadTiles_00553AA0();                                        // +0x298
	V1 V1
	virtual bool ChooseBestPath_00553AA0(tLookaheadIterator_00553AA0 tile, const cS3DVector3 &position, int &pathId, float &cost);   // +0x2a4
	V4
	virtual class cSC4TrafficAutomataManager_00553AA0 *GetTrafficAutomataManager_00553AA0();                                         // +0x2b8

	char pad_0x004[0x1e8 - 4];
	uint8_t cellLifespan;                            // +0x1e8, returned by 0x00504FB0
	char pad_0x1e9[3];
	cRZAutoRefCount<cISC4NetworkOccupant> occupant;  // +0x1ec
	char pad_0x1f0[0x1f8 - 0x1f0];
	cPathPoints_00553AA0 *path;                               // +0x1f8
	char pad_0x1fc[8];
	cLookaheadTiles_00553AA0 lookahead;                       // +0x204
};

#pragma code_seg(".text$00553AA0")
bool cSC4TrafficAutomaton_00553AA0::ChooseNewDestination()
{
	bool found = false;
	if (!GetTrafficAutomataManager_00553AA0())
		return false;
	if (occupant && !CheckAutomataFlag_00553AA0(0x2000))
	{
		ChooseLookaheadTiles_00553AA0();
		// The empty test with Remove(false) stands twice, before and after the front tile is dropped. The binary holds one copy
		// (0x553b42) and both tests jump to it (0x553afe, 0x553b40), because cl merges them. Found by compiling: with one written
		// copy (one test behind the block, goto, flag, nested ifs, loops with break) no form is exact, the nearest differs in 12 rows.
		if (lookahead.empty())
		{
			Remove(false);
			return false;
		}
		tLookaheadNode_00553AA0 &reached = lookahead.front();
		reached.occupant = 0;
		if (reached.deadEnd)
		{
			Remove(false);
			lookahead.pop_front();
			return false;
		}
		lookahead.pop_front();
		if (lookahead.empty())
		{
			Remove(false);
			return false;
		}
		cS3DVector3 position = path ? path->back() : GetPathPos_00553AA0();
		tLookaheadIterator_00553AA0 it;
		for (it = lookahead.begin(); it != lookahead.end(); ++it)
		{
			int pathId;
			float cost;
			if (ChooseBestPath_00553AA0(it, position, pathId, cost))
			{
				it->pathId = pathId;
				found = true;
				cISC4PathInfo_00553AA0 *pathInfo = reinterpret_cast<cISC4PathInfo_00553AA0 *>(it->occupant->GetPathInfo());
				if (pathInfo)
				{
					cPathPoints_00553AA0 *points = pathInfo->GetPath(pathId, 0);
					if (points)
						position = points->back();
				}
			}
		}
		if (cellLifespan > 0)
			cellLifespan--;
		if (!lookahead.empty())
		{
			tLookaheadNode_00553AA0 &next = lookahead.front();
			StartTrip_00553AA0(next.occupant, next.pathId, true);
			if (next.deadEnd)
			{
				if (GetSpecialRouteFlag_00553AA0())
					HandleReachedRouteDestination_00553AA0();
				else
					Remove(false);
			}
		}
	}
	return found;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
