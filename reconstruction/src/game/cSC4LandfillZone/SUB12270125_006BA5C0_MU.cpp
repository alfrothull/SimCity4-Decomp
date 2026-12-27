//@@block 006BA5C0
// Marks the four landfill cells that touch the corner (x, z) as not valid. Class layout as in 006BBEF0.
#include <vector>

struct tCellRect_006BA5C0
{
	int left, top, right, bottom;
};
class cRZCellMapBool_006BA5C0
{
public:
	virtual ~cRZCellMapBool_006BA5C0();
	unsigned int mWidth, mHeight, mWordsPerColumn;
	unsigned int **mData;
};
class cSC4CellRegion_006BA5C0
{
public:
	tCellRect_006BA5C0 mBounds;
	cRZCellMapBool_006BA5C0 mCells;
};
class cLandfillCell_006BA5C0   // the class name is inferred, as in 006BBEF0
{
public:
	virtual ~cLandfillCell_006BA5C0() {}
	int x, z;
	bool field_0x0c, field_0x0d;
	int field_0x10, field_0x14, field_0x18;
	int field_0x1c;
};
class cSC4LandfillZone_006BA5C0
{
public:
	virtual void vfn_0x00_006BA5C0();
	void InvalidateSurroundingHeaps(int x, int z);
	bool IsHeapValid_006BA5C0(int x, int z) const   // the method name is inferred
	{
		return x >= 0 && x < width && z >= 0 && z < depth && cells[width * z + x].field_0x0c;
	}

	int refCount;
	bool field_0x08;
	cSC4CellRegion_006BA5C0 *region;             // +0x0c
	int cellCount;                      // +0x10
	int depth;                          // +0x14
	int width;                          // +0x18
	std::vector<cLandfillCell_006BA5C0> cells;   // +0x1c
};

#pragma code_seg(".text$006BA5C0")
void cSC4LandfillZone_006BA5C0::InvalidateSurroundingHeaps(int x, int z)
{
	int cellX = x - region->mBounds.left;
	int cellZ = z - region->mBounds.top;
	if (IsHeapValid_006BA5C0(cellX, cellZ))
		cells[cellZ * width + cellX].field_0x0c = false;
	if (IsHeapValid_006BA5C0(cellX, cellZ - 1))
		cells[(cellZ - 1) * width + cellX].field_0x0c = false;
	if (IsHeapValid_006BA5C0(cellX - 1, cellZ))
		cells[cellZ * width + cellX - 1].field_0x0c = false;
	if (IsHeapValid_006BA5C0(cellX - 1, cellZ - 1))
		cells[(cellZ - 1) * width + cellX - 1].field_0x0c = false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
