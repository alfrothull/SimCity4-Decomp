#include <list>
#include <vector>
typedef unsigned int uint32_t;

template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount(T *p) : object(p) { if (object) object->AddRef(); }
	cRZAutoRefCount(const cRZAutoRefCount &other) : object(other.object) { if (object) object->AddRef(); }
	~cRZAutoRefCount() { if (object) object->Release(); }
	T *object;
};
struct cRZRect
{
	int left, top, right, bottom;
	cRZRect() {}
	cRZRect(int left_, int top_, int right_, int bottom_) : left(left_), top(top_), right(right_), bottom(bottom_) {}
	bool Contains(int x, int y) const { return x >= left && y >= top && x <= right && y <= bottom; }
};
class cISC4Lot_0072E080
{
public:
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_0072E080(); virtual void vfn_0x10_0072E080(); virtual void vfn_0x14_0072E080(); virtual void vfn_0x18_0072E080(); virtual void vfn_0x1c_0072E080();
	virtual void vfn_0x20_0072E080(); virtual void vfn_0x24_0072E080(); virtual void vfn_0x28_0072E080(); virtual void vfn_0x2c_0072E080(); virtual void vfn_0x30_0072E080();
	virtual void vfn_0x34_0072E080(); virtual void vfn_0x38_0072E080(); virtual void vfn_0x3c_0072E080(); virtual void vfn_0x40_0072E080(); virtual void vfn_0x44_0072E080();
	virtual void vfn_0x48_0072E080(); virtual void vfn_0x4c_0072E080(); virtual void vfn_0x50_0072E080();
	virtual void GetLocation(int &cellX, int &cellZ);   // +0x54
};
typedef std::list<cRZAutoRefCount<cISC4Lot_0072E080> > tLotList_0072E080;
typedef std::vector<cISC4Lot_0072E080 *> tLotColumn_0072E080;

// walks the cells of an area row by row
class cScanningIterator_0072E080
{
public:
	cScanningIterator_0072E080();                                // 0x60CE90
	void SetArea(const cRZRect &newArea);               // 0x60C890
	void Start(int startX, int startZ)
	{
		x = startX;
		z = startZ;
		state = 0;
		if (!area.Contains(x, z))
			state = 2;
	}
	bool GetNext(int &cellX, int &cellZ)
	{
		if (state == 2)
			return false;
		if (state == 0)
			state = 1;
		else
		{
			x += step;
			if (x > area.right)
			{
				x = area.left;
				z += step;
				if (z > area.bottom)
				{
					state = 2;
					return false;
				}
			}
		}
		cellX = x;
		cellZ = z;
		return true;
	}
	char state;               // 0 not started, 1 running, 2 done
	int x, z;                 // +0x04
	int step;                 // +0x0c
	cRZRect area;             // +0x10
};
// codegen-only: visible bodies of 0x60CE90 and 0x60C890 (both integrated, not byte-verified here), so that the iterator does
// not escape and its members stay in registers, as in the integrated 0x60FC30; plain declarations of each tested alone, worse
inline __declspec(noinline) cScanningIterator_0072E080::cScanningIterator_0072E080()
	: x(0), z(0), step(1), area((int)0x80000000, (int)0x80000000, 0x7fffffff, 0x7fffffff)
{
	Start(0, 0);
}
inline __declspec(noinline) void cScanningIterator_0072E080::SetArea(const cRZRect &newArea)
{
	area = newArea;
	if (area.right < area.left)
		area.right = area.left;
	if (area.bottom < area.top)
		area.bottom = area.top;
}

class cSC4LotManager_0072E080
{
public:
	int GetLotsInCellRect(tLotList_0072E080 &lots, int minX, int minZ, int maxX, int maxZ, bool onlyOrigins);
	char pad_0x00[0x24];
	int cellCountX, cellCountZ;                         // +0x24
	char pad_0x2c[0x50 - 0x2c];
	std::vector<tLotColumn_0072E080> lotGrid;                    // +0x50
};
#pragma code_seg(".text$0072E080")
int cSC4LotManager_0072E080::GetLotsInCellRect(tLotList_0072E080 &lots, int minX, int minZ, int maxX, int maxZ, bool onlyOrigins)
{
	int count = 0;
	lots.clear();
	if (minX < 0)
		minX = 0;
	if (minZ < 0)
		minZ = 0;
	if (maxX >= cellCountX)
		maxX = cellCountX - 1;
	if (maxZ >= cellCountZ)
		maxZ = cellCountZ - 1;
	if (minX > maxX || minZ > maxZ)
		return 0;
	if (onlyOrigins)
	{
		cRZRect area(minX, minZ, maxX, maxZ);
		cScanningIterator_0072E080 iterator;
		iterator.SetArea(area);
		iterator.Start(minX, minZ);
		int x, z;
		while (iterator.GetNext(x, z))
		{
			cISC4Lot_0072E080 *lot = lotGrid[x][z];
			if (lot)
			{
				int lotX, lotZ;
				lot->GetLocation(lotX, lotZ);
				if (lotX == x && lotZ == z)
				{
					lots.push_back(lot);
					++count;
				}
			}
		}
	}
	else
	{
		const tLotColumn_0072E080 *previousColumn = 0;
		for (int x = minX; x <= maxX; ++x)
		{
			cISC4Lot_0072E080 *previousLot = 0;
			const tLotColumn_0072E080 &column = lotGrid[x];
			for (int z = minZ; z <= maxZ; ++z)
			{
				cISC4Lot_0072E080 *lot = column[z];
				if (lot && lot != previousLot && (!previousColumn || lot != (*previousColumn)[z]))
				{
					lots.push_back(lot);
					++count;
				}
				previousLot = lot;
			}
			previousColumn = &column;
		}
	}
	return count;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
