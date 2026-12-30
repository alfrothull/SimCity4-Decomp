// Network tool: the height constraints of one network cell. Class, member and method names inferred.
#include <vector>

struct cSC4TileNeighborhoodCompact
{
	unsigned mFlags;                                    // one byte per edge
	unsigned char GetEdgeCondition(int edge);           // 0x00620de0
};
struct cSC4NetworkCellInfo
{
	unsigned mX, mZ;
	unsigned mNetworks;                                 // +0x08, one bit per network type
	char pad_0x0c[0xc];
	cSC4TileNeighborhoodCompact mEdges[13];             // +0x18, one per network type
	unsigned mConnections;                              // +0x4c, one byte per edge
	char pad_0x50[2];
	bool mField52, mField53;
	char pad_0x54[2];
	bool mRaised;                                       // +0x56
	char pad_0x57[0x51];
	int mCorner[4];                                     // +0xa8

	bool HasCorner(const int &vertex)
	{
		for (int i = 0; i < 4; i++)
			if (vertex == mCorner[i])
				return true;
		return false;
	}
};
struct sNetworkTypeInfo
{
	char pad_0x00[0xf0];
	std::vector<unsigned long> mSupportModels;          // +0xf0
	char pad_0xfc[4];
	float mSlope, mSlopeDiagonal, mSmoothness, mSmoothnessDiagonal;   // +0x100, diagonal = 1/sqrt(2) of the straight value
	char pad_0x110[4];
};
extern sNetworkTypeInfo DAT_00b452c8[];
int GetNetworkTypeIndex(unsigned networks);                 // 0x00623ec0
struct cSC4VertexHtConstraintSatisfier
{
	void InsertEqualityConstraint(int a, int b);                 // 0x0065fdb0
	void InsertSlopeConstraint(int a, int b, float slope);       // 0x0065ff60
};
extern int DAT_00aa8a50[];   // x step of each edge
extern int DAT_00aa8a60[];   // z step of each edge

struct cSC4NetworkTool
{
	char pad_0x000[0x124];
	cSC4VertexHtConstraintSatisfier mSatisfier;
	char pad_0x125[0x240 - 0x125];
	unsigned mCellCountX, mCellCountZ;                  // +0x240
	int mRowStride;                                     // +0x248
	int pad_0x24c;
	int mVertexA[8];                                    // +0x250, vertex offsets by direction
	int mVertexB[8];                                    // +0x270
	cSC4NetworkCellInfo *GetCellInfo(int cell);                  // 0x00633220
	bool IsCellBeingSmoothed(unsigned x, unsigned z);         // 0x00636070
	// codegen-only: the bodies of 0x00636360 and 0x00636000 stand in the class, because the code of the caller depends on them
	// 0x00636000
	void InsertEqualityConstraint(int a, int b)
	{
		if (a != b && a >= 0 && b >= 0)
			mSatisfier.InsertEqualityConstraint(a, b);
	}
	void InsertSmoothnessConstraint(int a, int b, int c, float smoothness);   // 0x00636030
	// 0x00636360
	bool GetCrossSections(cSC4NetworkCellInfo *cell, int type, int edge, int *middle, int *left, int *right, bool *diagonal)
	{
		cSC4TileNeighborhoodCompact *edges = &cell->mEdges[type];
		int kind = (edges->mFlags >> (edge * 8)) & 3;
		if (!kind)
			return false;
		int side = (kind + (edge + 1) * 2) & 3;
		*diagonal = side & 1;
		unsigned base = cell->mZ * mRowStride + cell->mX;
		int offset = cell->mRaised ? 100000 : 0;
		middle[0] = offset + base + mVertexA[side];
		middle[1] = offset + base + mVertexB[side];
		unsigned x = DAT_00aa8a50[edge] + cell->mX;
		unsigned z = DAT_00aa8a60[edge] + cell->mZ;
		unsigned next = mRowStride * z + x;
		right[0] = mVertexA[side] + next;
		right[1] = mVertexB[side] + next;
		if (x < mCellCountX && z < mCellCountZ)
		{
			cSC4NetworkCellInfo *neighbour = GetCellInfo((z << 16) + x);
			if (neighbour && neighbour->mRaised)
			{
				right[0] += 100000;
				right[1] += 100000;
			}
		}
		if (!IsCellBeingSmoothed(x, z))
		{
			bool first = cell->HasCorner(right[0]);
			bool second = cell->HasCorner(right[1]);
			if (first)
			{
				if (!second)
					right[1] = right[0];
			}
			else if (second)
				right[0] = right[1];
			else
			{
				right[1] = -1;
				right[0] = -1;
			}
		}
		int opposite;
		switch (kind)
		{
		case 3:
			opposite = edge + 3;
			break;
		case 2:
			opposite = edge + 2;
			break;
		case 1:
			opposite = edge + 1;
			break;
		}
		opposite &= 3;
		x = DAT_00aa8a50[opposite] + cell->mX;
		z = DAT_00aa8a60[opposite] + cell->mZ;
		next = mRowStride * z + x;
		left[0] = mVertexA[side] + next;
		left[1] = mVertexB[side] + next;
		if (edges->GetEdgeCondition(opposite) && x < mCellCountX && z < mCellCountZ && IsCellBeingSmoothed(x, z))
		{
			cSC4NetworkCellInfo *neighbour = GetCellInfo((z << 16) + x);
			if (neighbour && neighbour->mRaised)
			{
				left[0] += 100000;
				left[1] += 100000;
			}
			return true;
		}
		left[0] += offset;
		left[1] += offset;
		bool first = cell->HasCorner(left[0]);
		bool second = cell->HasCorner(left[1]);
		if (first)
		{
			if (!second)
				left[1] = left[0];
		}
		else if (second)
			left[0] = left[1];
		else
		{
			left[1] = -1;
			left[0] = -1;
		}
		return true;
	}
	void InsertSlopeAndSmoothnessConstraintsForCell(int cell);
};

#pragma code_seg(".text$00636690")
void cSC4NetworkTool::InsertSlopeAndSmoothnessConstraintsForCell(int cellIndex)
{
	cSC4NetworkCellInfo *cell = GetCellInfo(cellIndex);
	if (!cell || cell->mField52 || cell->mField53)
		return;

	int offset = cell->mRaised ? 100000 : 0;
	unsigned networks = cell->mNetworks;
	int type = GetNetworkTypeIndex(networks);
	unsigned connections = cell->mConnections;
	sNetworkTypeInfo *info = &DAT_00b452c8[type];
	bool crossing = false;
	if (networks & (networks - 1))
		crossing = true;

	int edges = ((connections & 0x3000000) != 0) + ((connections & 0x300) != 0) + ((connections & 0x30000) != 0) + ((connections & 3) != 0);
	bool flat = false;
	if ((edges < 1 || edges > 2) && (crossing || (connections != 0x3010301 && connections != 0x1030103)))
		flat = true;
	if ((!info->mSupportModels.empty() && (connections & 0xf8f8f8f8) && edges == 2) || flat)
	{
		InsertEqualityConstraint(offset + cell->mCorner[0], offset + cell->mCorner[1]);
		InsertEqualityConstraint(offset + cell->mCorner[1], offset + cell->mCorner[2]);
		InsertEqualityConstraint(offset + cell->mCorner[2], offset + cell->mCorner[3]);
		return;
	}

	for (int edge = 0; edge < 4; ++edge)
	{
		int middle[2], left[2], right[2];
		bool diagonal;
		if (GetCrossSections(cell, type, edge, middle, left, right, &diagonal))
		{
			float slope = diagonal ? info->mSlopeDiagonal : info->mSlope;
			float smoothness = diagonal ? info->mSmoothnessDiagonal : info->mSmoothness;
			InsertEqualityConstraint(middle[0], middle[1]);
			InsertEqualityConstraint(left[0], left[1]);
			InsertEqualityConstraint(right[0], right[1]);
			int l = left[0];
			int m = middle[0];
			int r = right[0];
			if (l >= 0 && m >= 0 && l != m)
				mSatisfier.InsertSlopeConstraint(l, m, slope);
			if (m >= 0 && r >= 0 && m != r)
				mSatisfier.InsertSlopeConstraint(m, r, slope);
			InsertSmoothnessConstraint(l, m, r, smoothness);
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
