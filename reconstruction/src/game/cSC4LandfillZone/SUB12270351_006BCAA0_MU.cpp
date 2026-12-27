#include <vector>
#include "cRZAutoRefCount.h"
typedef unsigned int uint32_t;
#define SLOTS4_006BCAA0(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define SLOTS16_006BCAA0(a) SLOTS4_006BCAA0(a##0) SLOTS4_006BCAA0(a##1) SLOTS4_006BCAA0(a##2) SLOTS4_006BCAA0(a##3)

struct cRZRect
{
	int left, top, right, bottom;
	cRZRect() {}
	cRZRect(int left_, int top_, int right_, int bottom_) : left(left_), top(top_), right(right_), bottom(bottom_) {}
	int Width() const { return right - left + 1; }
	int Height() const { return bottom - top + 1; }
};
void *GameNew_006BCAA0(uint32_t size);   // 0x005E55E0
void GameDelete_006BCAA0(void *p);       // 0x005E5620
// one bit for each cell
class cRZCellMapBool_006BCAA0
{
public:
	cRZCellMapBool_006BCAA0(uint32_t width, uint32_t height, const bool &fill);   // 0x004422A0
	virtual ~cRZCellMapBool_006BCAA0() { DestroyData_006BCAA0(); }                         // vtable 0x00A86364
	void DestroyData_006BCAA0();                                                  // 0x00441A60
	bool GetValue(uint32_t x, uint32_t z) const { return (mColumns[x][z >> 5] & (1 << (z & 31))) != 0; }
	void SetValue(uint32_t x, uint32_t z, bool value)
	{
		uint32_t index = z >> 5;
		if (value)
			mColumns[x][index] |= 1 << (z & 31);
		else
			mColumns[x][index] &= ~(1 << (z & 31));
	}

	uint32_t mWidth, mHeight, mWordsPerColumn;
	uint32_t **mColumns;
};
class cSC4CellRegion_006BCAA0
{
public:
	cSC4CellRegion_006BCAA0(const cRZRect &bounds, bool fill) : mBounds_006BCAA0(bounds), mCells_006BCAA0(bounds.Width(), bounds.Height(), fill) {}
	void *operator new(size_t size) { return GameNew_006BCAA0(size); }
	void operator delete(void *p) { GameDelete_006BCAA0(p); }
	bool Contains(int x, int z) const
	{
		uint32_t column = x - mBounds_006BCAA0.left, row = z - mBounds_006BCAA0.top;
		if (column < mCells_006BCAA0.mWidth && row < mCells_006BCAA0.mHeight)
			return mCells_006BCAA0.GetValue(column, row);
		return false;
	}

	void SetCell(int x, int z, bool value)
	{
		uint32_t column = x - mBounds_006BCAA0.left, row = z - mBounds_006BCAA0.top;
		mCells_006BCAA0.SetValue(column, row, value);
	}

	cRZRect mBounds_006BCAA0;
	cRZCellMapBool_006BCAA0 mCells_006BCAA0;   // +0x10
};
struct tCell_006BCAA0
{
	tCell_006BCAA0() {}
	tCell_006BCAA0(const tCell_006BCAA0 &src) : x(src.x), z(src.z) {}
	int x, z;
};
class cGarbageHeap_006BCAA0   // Read is 0x006BA2A0
{
public:
	cGarbageHeap_006BCAA0() : isValid_006BCAA0(true), field_0x0d_006BCAA0(false), field_0x10_006BCAA0(0), field_0x14_006BCAA0(0), field_0x18_006BCAA0(0) {}
	virtual ~cGarbageHeap_006BCAA0() {}   // vtable 0x00AB15DC

	tCell_006BCAA0 cell;
	bool isValid_006BCAA0, field_0x0d_006BCAA0;
	int field_0x10_006BCAA0, field_0x14_006BCAA0, field_0x18_006BCAA0;
	int field_0x1c;
};
class cISC4Zot_006BCAA0
{
public:
	virtual void vfn_0x00_006BCAA0();
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cISC4ZotManager_006BCAA0   // TODO(names): the object that the city returns at +0x8c
{
public:
	SLOTS16_006BCAA0(vfn_a) SLOTS4_006BCAA0(vfn_b) SLOTS4_006BCAA0(vfn_c) SLOTS4_006BCAA0(vfn_d) virtual void vfn_0x70_006BCAA0();
	virtual void Remove(cISC4Zot_006BCAA0 *zot);   // +0x74
};
class cISC4ZoneManager_006BCAA0
{
public:
	SLOTS4_006BCAA0(vfn_a) SLOTS4_006BCAA0(vfn_b) virtual void vfn_0x20_006BCAA0(); virtual void vfn_0x24_006BCAA0(); virtual void vfn_0x28_006BCAA0();
	virtual bool PlaceZone(const cSC4CellRegion_006BCAA0 &region, int a, int b, int c, int d, int e, int f, int g, int h, int i);   // +0x2c
};
class cISC4City_006BCAA0
{
public:
	SLOTS16_006BCAA0(vfn_a) SLOTS16_006BCAA0(vfn_b) virtual void vfn_0x80_006BCAA0(); virtual void vfn_0x84_006BCAA0(); virtual void vfn_0x88_006BCAA0();
	virtual cISC4ZotManager_006BCAA0 *vfn_0x8c();   // +0x8c
	virtual cISC4ZoneManager_006BCAA0 *GetZoneManager();   // +0x90
};

class cSC4LandfillZone_006BCAA0
{
public:
	void RemoveCell(int x, int z, bool demolish, bool removeOccupants);
	void FUN_006ba120_006BCAA0(int x, int z);
	void FUN_006bc930_006BCAA0(int x, int z);
	void LevelRect_006BCAA0(const cRZRect &cells, float height, bool immediate);   // 0x006BA6B0
	void InvalidateSurroundingHeaps_006BCAA0(int x, int z);                        // 0x006BA5C0

	char pad_0x00[0x0c];
	cSC4CellRegion_006BCAA0 *mRegion;              // +0x0c
	int mHeapCount;                       // +0x10
	int mDepth, mWidth;                   // +0x14
	std::vector<cGarbageHeap_006BCAA0> mHeaps;     // +0x1c
	char pad_0x28[8];
	bool mChanged;                        // +0x30
	char pad_0x31[7];
	float mLevel;                         // +0x38
	char pad_0x3c[8];
	cRZAutoRefCount<cISC4Zot_006BCAA0> mZot;       // +0x44
	char pad_0x48[0x14];
	cISC4City_006BCAA0 *mCity;                     // +0x5c
};

#pragma code_seg(".text$006BCAA0")
void cSC4LandfillZone_006BCAA0::RemoveCell(int x, int z, bool demolish, bool removeOccupants)
{
	if (mZot)
	{
		if (mCity)
		{
			cISC4ZotManager_006BCAA0 *manager = mCity->vfn_0x8c();
			if (manager)
				manager->Remove(mZot);
		}
		mZot = 0;
	}
	if (removeOccupants)
	{
		FUN_006ba120_006BCAA0(x, z);
		FUN_006bc930_006BCAA0(x, z);
	}
	mRegion->SetCell(x, z, false);
	InvalidateSurroundingHeaps_006BCAA0(x, z);
	if (demolish)
	{
		mCity->GetZoneManager()->PlaceZone(cSC4CellRegion_006BCAA0(cRZRect(x, z, x, z), true), 0, 1, 1, 0, 1, 0, 0, 0, 0);
	}
	mChanged = true;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
