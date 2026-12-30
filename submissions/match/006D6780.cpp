// cSC4PathFinder: recomputes the score of every node in the pool, after the distances to the goal have changed.
// FindPath (0x006D91B0) calls this for a search that keeps its start nodes.
struct cTripNode           // 0x24 bytes
{
	char pad_0x00[8];
	float cost;        // +0x08
	float score;       // +0x0C, cost and the estimate for the rest
	bool isQueued;     // +0x10
	char pad_0x11[3];
	short x;           // +0x14
	short z;           // +0x16
	char pad_0x18[0xc];
};

struct cTripNodeQueue
{
	char pad_0x00;
	void Update(cTripNode *node);   // 0x006D6460, moves a node whose score has changed
};

enum { kNodesPerBlock = 0x1000 };
class NodePool
{
public:
	class Iterator
	{
	public:
		Iterator() {}
		Iterator(cTripNode *first, cTripNode *last, int index)
		{
			block = index;
			node = first;
			blockEnd = last;
		}
		cTripNode *Next(const NodePool &pool)
		{
			if (node == pool.end.node)
				return 0;
			if (node != blockEnd)
				return node++;
			node = pool.blocks[++block];
			blockEnd = node + kNodesPerBlock;
			if (node != pool.end.node)
				return node++;
			return 0;
		}
		cTripNode *node;
		cTripNode *blockEnd;
		int block;
	};
	Iterator GetBegin() const
	{
		cTripNode *first = blocks[0];
		return Iterator(first, first + kNodesPerBlock, 0);
	}
	cTripNode **blocks;       // first member of the vector of blocks
	char pad_0x04[8];
	Iterator end;            // where the next node goes
};

class cSC4PathFinder
{
public:
	char pad_0x00[0x14];
	float heuristicWeight;     // +0x14
	char pad_0x18[0x20];
	int searchLeft, searchTop, searchRight, searchBottom;   // +0x38, the start area and 4 cells around it
	char pad_0x48[0x10c - 0x48];
	int *xDistanceBase;        // +0x10C, distance of a column to the goal area
	int *zDistanceBase;        // +0x110
	cTripNodeQueue queue;           // +0x114
	char pad_0x115[0x3148 - 0x115];
	NodePool nodes;            // +0x3148
	void UpdateNodeScores();   // named AddStartArea in the source of 0x006D91B0
};

#pragma code_seg(".text$006D6780")
// The estimate is 0 inside the search area, else the weighted distance to the goal area.
void cSC4PathFinder::UpdateNodeScores()
{
	int firstX = searchLeft;
	int firstZ = searchTop;
	unsigned int width = searchRight - firstX;
	unsigned int height = searchBottom - firstZ;
	// codegen-only: declared first, then assigned; known only from the bytes
	NodePool::Iterator it;
	it = nodes.GetBegin();
	cTripNode *node;
	while ((node = it.Next(nodes)) != 0)
	{
		float estimate;
		if ((unsigned int)(node->x - firstX) <= width && (unsigned int)(node->z - firstZ) <= height)
			estimate = 0.0f;
		else
			estimate = (zDistanceBase[node->z] + xDistanceBase[node->x]) * heuristicWeight;
		node->score = estimate + node->cost;
		if (node->isQueued)
			queue.Update(node);
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
