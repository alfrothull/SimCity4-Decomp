// Collects the cells and the terrain vertices around the network being placed (function and most member names inferred).
#include <vector>
#include <hash_set>
typedef unsigned int uint32_t;

struct cPoint_00636AB0
{
	int x, z;
};

// One row across the network being drawn: the range of its cells in mCells.
struct cSegment_00636AB0
{
	uint32_t first;
	uint32_t last;
	int field_0x08;
};

struct tPlacedTile_00636AB0
{
	int field_0x00, field_0x04;
	int cell;                    // z << 16 | x
};

struct tNetworkCellInfo_00636AB0
{
	int x, z;
	char pad_0x08[0x55 - 8];
	bool field_0x55;
};

// The affected columns of one vertex row, 0xb460e8.
struct tRowSpan_00636AB0
{
	short first, last;
};
extern tRowSpan_00636AB0 gRowSpans_00636AB0[];

class cISTETerrain_00636AB0
{
public:
	virtual void vfn_0x00_00636AB0(); virtual void vfn_0x04_00636AB0(); virtual void vfn_0x08_00636AB0(); virtual void vfn_0x0c_00636AB0();
	virtual void vfn_0x10_00636AB0(); virtual void vfn_0x14_00636AB0(); virtual void vfn_0x18_00636AB0(); virtual void vfn_0x1c_00636AB0();
	virtual void vfn_0x20_00636AB0();
	virtual int GetVertIndex(int x, int z);      // +0x24
};

class cSC4NetworkTool_00636AB0
{
public:
	void CollectAffectedArea(int radius);

private:
	tNetworkCellInfo_00636AB0 *GetCellInfo_00636AB0(int cell);        // 0x633220

	char pad_0x000[0x44];
	cISTETerrain_00636AB0 *mTerrain;                         // +0x044
	char pad_0x048[0x54 - 0x48];
	std::vector<cSegment_00636AB0> mSegments;                // +0x054
	std::vector<cPoint_00636AB0> mCells;                     // +0x060
	char pad_0x06c[4];
	int field_0x70;
	int field_0x74;
	int mSegmentCount;                              // +0x078
	char pad_0x07c[0x98 - 0x7c];
	std::vector<tPlacedTile_00636AB0> mTiles;                // +0x098
	std::hash_set<int> mAffectedCells;              // +0x0a4
	std::hash_set<int> mAffectedVertices;           // +0x0b8
	char pad_0x0cc[0x240 - 0xcc];
	uint32_t mCityWidth, mCityDepth;                // +0x240
	uint32_t mVertexColumns, mVertexRows;           // +0x248
};

#pragma code_seg(".text$00636AB0")
void cSC4NetworkTool_00636AB0::CollectAffectedArea(int radius)
{
	mAffectedCells.clear();
	mAffectedVertices.clear();

	if (field_0x70 == field_0x74 && mTiles.size() == field_0x70)
	{
		int minX = 10000, maxX = -1, minZ = 10000, maxZ = -1;
		for (int segment = 0; segment < mSegmentCount; ++segment)
		{
			for (uint32_t i = mSegments[segment].first; i <= mSegments[segment].last; ++i)
			{
				int x = mCells[i].x;
				int z = mCells[i].z;
				if (x < minX)
					minX = x;
				if (x > maxX)
					maxX = x;
				if (z < minZ)
					minZ = z;
				if (z > maxZ)
					maxZ = z;
			}
		}
		minX -= radius;
		maxX += radius + 1;
		minZ -= radius;
		maxZ += radius + 1;
		if (minX < 0)
			minX = 0;
		if (minZ < 0)
			minZ = 0;
		if (maxX > mCityWidth)
			maxX = mVertexColumns - 1;
		if (maxZ > mCityDepth)
			maxZ = mVertexRows - 1;
		for (int z = minZ; z <= maxZ; ++z)
		{
			for (int x = minX; x <= maxX; ++x)
			{
				int cell = (z << 16) + x;
				tNetworkCellInfo_00636AB0 *info = GetCellInfo_00636AB0(cell);
				if (info && !info->field_0x55)
					mAffectedCells.insert(cell);
				if (x == minX || x == maxX || z == minZ || z == maxZ)
				{
					if (x != 0 && x != mVertexColumns - 1 && z != 0 && z != mVertexRows - 1)
						mAffectedVertices.insert(mTerrain->GetVertIndex(x, z));
				}
			}
		}
	}
	else if (mTiles.size() != 0)
	{
		int minZ = 10000, maxZ = -1;
		for (uint32_t row = 0; row < mVertexRows; ++row)
		{
			gRowSpans_00636AB0[row].first = 10000;
			gRowSpans_00636AB0[row].last = -1;
		}
		for (std::vector<tPlacedTile_00636AB0>::iterator tile = mTiles.begin(); tile != mTiles.end(); ++tile)
		{
			tNetworkCellInfo_00636AB0 *info = GetCellInfo_00636AB0(tile->cell);
			if (info)
			{
				int x = info->x;
				int z = info->z;
				int firstRow = z - radius;
				int lastRow = z + radius + 1;
				if (firstRow < 0)
					firstRow = 0;
				if (lastRow >= mVertexRows)
					lastRow = mVertexRows - 1;
				if (minZ > firstRow)
					minZ = firstRow;
				if (maxZ < lastRow)
					maxZ = lastRow;
				int firstColumn = x - radius;
				int lastColumn = x + radius + 1;
				if (firstColumn < 0)
					firstColumn = 0;
				if (lastColumn >= mVertexColumns)
					lastColumn = mVertexColumns - 1;
				for (int row = firstRow; row <= lastRow; ++row)
				{
					if (gRowSpans_00636AB0[row].first > firstColumn)
						gRowSpans_00636AB0[row].first = firstColumn;
					if (gRowSpans_00636AB0[row].last < lastColumn)
						gRowSpans_00636AB0[row].last = lastColumn;
				}
			}
		}

		for (int z = minZ; z < maxZ; ++z)
		{
			int last = gRowSpans_00636AB0[z].last;
			for (int x = gRowSpans_00636AB0[z].first; x < last; ++x)
			{
				int cell = (z << 16) + x;
				tNetworkCellInfo_00636AB0 *info = GetCellInfo_00636AB0(cell);
				if (info && !info->field_0x55)
					mAffectedCells.insert(cell);
			}
		}

		if (minZ != 0)
		{
			for (int x = gRowSpans_00636AB0[minZ].first; x <= gRowSpans_00636AB0[minZ].last; ++x)
			{
				if (x != 0 && x != mVertexColumns - 1)
					mAffectedVertices.insert(mTerrain->GetVertIndex(x, minZ));
			}
		}
		if (maxZ != mVertexRows - 1)
		{
			for (int x = gRowSpans_00636AB0[maxZ].first; x <= gRowSpans_00636AB0[maxZ].last; ++x)
			{
				if (x != 0 && x != mVertexColumns - 1)
					mAffectedVertices.insert(mTerrain->GetVertIndex(x, maxZ));
			}
		}

		for (int z = minZ + 1; z <= maxZ - 1; ++z)
		{
			int first = gRowSpans_00636AB0[z].first;
			int last = gRowSpans_00636AB0[z].last;
			if (gRowSpans_00636AB0[z].last < 0)
				continue;
			int bounds[4];
			bounds[0] = gRowSpans_00636AB0[z - 1].first;
			bounds[1] = gRowSpans_00636AB0[z - 1].last;
			bounds[2] = gRowSpans_00636AB0[z + 1].first;
			bounds[3] = gRowSpans_00636AB0[z + 1].last;
			if (bounds[1] >= 0 && bounds[3] >= 0)
			{
				if (first != 0)
					mAffectedVertices.insert(mTerrain->GetVertIndex(first, z));
				if (last != mVertexColumns - 1)
					mAffectedVertices.insert(mTerrain->GetVertIndex(last, z));
				for (int i = 0; i < 4; ++i)
				{
					int bound = bounds[i];
					if (bound > first && bound < last)
					{
						if (i & 1)
						{
							for (int x = bound; x < last; ++x)
								mAffectedVertices.insert(mTerrain->GetVertIndex(x, z));
						}
						else
						{
							for (int x = first + 1; x <= bound; ++x)
								mAffectedVertices.insert(mTerrain->GetVertIndex(x, z));
						}
					}
				}
			}
			else
			{
				for (int x = first != 0 ? first : 1; x <= last && x < mVertexColumns - 1; ++x)
					mAffectedVertices.insert(mTerrain->GetVertIndex(x, z));
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// improves: 00636AB0
// submitted: noratheexplora; model Claude Opus 5.6
