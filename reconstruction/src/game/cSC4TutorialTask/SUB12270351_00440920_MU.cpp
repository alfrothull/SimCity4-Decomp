// returns the building of the first lot found on a spiral from the centre of an area (class and method names inferred from the use)
typedef unsigned int uint32_t;
struct cRZPoint
{
	int x, y;
	cRZPoint(int newX, int newY) : x(newX), y(newY) {}
};
struct cRZRect
{
	cRZRect(int newLeft, int newTop, int newRight, int newBottom) : left(newLeft), top(newTop), right(newRight), bottom(newBottom) {}
	int left, top, right, bottom;
};
class SpiralIterator_00440920
{
public:
	SpiralIterator_00440920() : range(0x80000000, 0x80000000, 0x7fffffff, 0x7fffffff), clockwise_00440920(true), steps(0)
	{
		Reset(0, 0);
	}
	void SetBounds(int left, int top, int right, int bottom)
	{
		range = cRZRect(left, top, right, bottom);
		if (range.right < range.left)
			range.right = range.left;
		if (range.bottom < range.top)
			range.bottom = range.top;
	}
	void Reset(int x, int z);              // 0x0043FE10
	bool GetNext(int &cellX, int &cellZ);  // 0x00440850
private:
	int x, z;
	int ringX, ringZ;
	cRZRect range;                  // +0x10
	bool clockwise_00440920;                 // +0x20
	bool boundsChanged;             // +0x21
	int direction;                  // +0x24
	char state, alongX, finished;   // +0x28
	int steps;                      // +0x2c
};
class cISC4LotBuilding_00440920
{
public:
	virtual void vfn_0x00_00440920();
	virtual void AddRef();   // 0x04
	virtual void Release();  // 0x08
	virtual void vfn_0x0c_00440920();
	virtual void vfn_0x10_00440920();
	virtual void vfn_0x14_00440920();
	virtual void vfn_0x18_00440920();
	virtual void vfn_0x1c_00440920();
	virtual void vfn_0x20_00440920();
	virtual void vfn_0x24_00440920();
	virtual void vfn_0x28_00440920();
	virtual void vfn_0x2c_00440920();
	virtual void vfn_0x30_00440920();
	virtual void vfn_0x34_00440920();
	virtual void vfn_0x38_00440920();
	virtual void vfn_0x3c_00440920();
	virtual void vfn_0x40_00440920();
	virtual void vfn_0x44_00440920();
	virtual void vfn_0x48_00440920();
	virtual void vfn_0x4c_00440920();
	virtual void vfn_0x50_00440920();
	virtual void vfn_0x54_00440920();
	virtual void vfn_0x58_00440920();
	virtual void vfn_0x5c_00440920();
	virtual void vfn_0x60_00440920();
	virtual void vfn_0x64_00440920();
	virtual void vfn_0x68_00440920();
	virtual void vfn_0x6c_00440920();
	virtual void vfn_0x70_00440920();
	virtual void vfn_0x74_00440920();
	virtual void vfn_0x78_00440920();
	virtual void vfn_0x7c_00440920();
	virtual void vfn_0x80_00440920();
	virtual void vfn_0x84_00440920();
	virtual void vfn_0x88_00440920();
	virtual void vfn_0x8c_00440920();
	virtual void vfn_0x90_00440920();
	virtual void vfn_0x94_00440920();
	virtual void vfn_0x98_00440920();
	virtual void vfn_0x9c_00440920();
	virtual void vfn_0xa0_00440920();
	virtual void vfn_0xa4_00440920();
	virtual void vfn_0xa8_00440920();
	virtual void vfn_0xac_00440920();
	virtual void vfn_0xb0_00440920();
	virtual void vfn_0xb4_00440920();
	virtual void vfn_0xb8_00440920();
	virtual void vfn_0xbc_00440920();
	virtual int GetBuilding();   // 0xc0
};
class cISC4LotManager_00440920
{
public:
	virtual void vfn_0x00_00440920();
	virtual void vfn_0x04_00440920();
	virtual void vfn_0x08_00440920();
	virtual void vfn_0x0c_00440920();
	virtual void vfn_0x10_00440920();
	virtual void vfn_0x14_00440920();
	virtual cISC4LotBuilding_00440920 *GetLot(int cellX, int cellZ, int flags);   // 0x18
};
extern cISC4LotManager_00440920 *gLotManager_00440920;   // 0x00B43D08
class cFinder_00440920
{
public:
	int FindNearestBuilding(const cRZRect &area);
};
#pragma code_seg(".text$00440920")
int cFinder_00440920::FindNearestBuilding(const cRZRect &area)
{
	int left = area.left, top = area.top;
	int right = area.right, bottom = area.bottom;
	SpiralIterator_00440920 spiral;
	spiral.SetBounds(left, top, right, bottom);
	spiral.Reset((right + left) / 2, (bottom + top) / 2);
	int cellX, cellZ;
	while (spiral.GetNext(cellX, cellZ))
	{
		cISC4LotBuilding_00440920 *lot = gLotManager_00440920->GetLot(cellX, cellZ, 0);
		if (lot)
		{
			lot->AddRef();
			int building = lot->GetBuilding();
			lot->Release();
			if (building)
				return building;
		}
	}
	return 0;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
