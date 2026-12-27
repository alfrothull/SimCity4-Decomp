#include <vector>
#include "cRZAutoRefCount.h"
void *OperatorNew_005E55E0_0061F7C0(unsigned int size);   // 0x005E55E0
struct cCell_0061F7C0 { int x, z; };
typedef unsigned int uint32_t;
// region classes as in the matched 0072B180
struct tCellRect_0061F7C0
{
	int left, top, right, bottom;
	tCellRect_0061F7C0() {}
	tCellRect_0061F7C0(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
	int Width() const { return right - left + 1; }
	int Height() const { return bottom - top + 1; }
};
class cRZCellMapBool_0061F7C0
{
public:
	cRZCellMapBool_0061F7C0(uint32_t width, uint32_t height, const bool &fill);   // 0x4422A0
	virtual ~cRZCellMapBool_0061F7C0() { DestroyData_0061F7C0(); }
	void DestroyData_0061F7C0();   // 0x441A60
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
class cSC4CellRegion_0061F7C0
{
public:
	cSC4CellRegion_0061F7C0(const tCellRect_0061F7C0 &bounds, bool fill) : mBounds_0061F7C0(bounds), mCells_0061F7C0(bounds.Width(), bounds.Height(), fill) {}

	void SetCell(int x, int z, bool value)
	{
		uint32_t column = x - mBounds_0061F7C0.left, row = z - mBounds_0061F7C0.top;
		mCells_0061F7C0.SetValue(column, row, value);
	}

	static void *operator new(unsigned int size) { return OperatorNew_005E55E0_0061F7C0(size); }

	tCellRect_0061F7C0 mBounds_0061F7C0;
	cRZCellMapBool_0061F7C0 mCells_0061F7C0;   // +0x10
};
struct tDemolishResult_0061F7C0 { int field_0x00, field_0x04; };
class cIGZUnknown { public: virtual void vfn_0x0_0061F7C0(); virtual void AddRef(); virtual void Release(); };
class cLot_0061F7C0 { public: virtual void vfn_0x0_0061F7C0(); virtual void vfn_0x4_0061F7C0(); virtual void vfn_0x8_0061F7C0(); virtual void vfn_0xc_0061F7C0();
    virtual void vfn_0x10_0061F7C0(); virtual void vfn_0x14_0061F7C0(); virtual void vfn_0x18_0061F7C0(); virtual void vfn_0x1c_0061F7C0();
    virtual void vfn_0x20_0061F7C0(); virtual void vfn_0x24_0061F7C0(); virtual void vfn_0x28_0061F7C0(); virtual void vfn_0x2c_0061F7C0();
    virtual void vfn_0x30_0061F7C0(); virtual void vfn_0x34_0061F7C0(); virtual void GetBounds(tCellRect_0061F7C0 *bounds); };
class cISC4LotManager_0061F7C0 { public: virtual void vfn_0x0_0061F7C0(); virtual void vfn_0x4_0061F7C0(); virtual void vfn_0x8_0061F7C0(); virtual void vfn_0xc_0061F7C0();
    virtual void vfn_0x10_0061F7C0(); virtual void vfn_0x14_0061F7C0(); virtual cLot_0061F7C0 *GetLot(int x, int z, int flags); };
class cISC4City_0061F7C0 { public: virtual void vfn_0x0_0061F7C0(); virtual void vfn_0x4_0061F7C0(); virtual void vfn_0x8_0061F7C0(); virtual void vfn_0xc_0061F7C0();
    virtual void vfn_0x10_0061F7C0(); virtual void vfn_0x14_0061F7C0(); virtual void vfn_0x18_0061F7C0(); virtual void vfn_0x1c_0061F7C0();
    virtual void vfn_0x20_0061F7C0(); virtual void vfn_0x24_0061F7C0(); virtual void vfn_0x28_0061F7C0(); virtual void vfn_0x2c_0061F7C0();
    virtual void vfn_0x30_0061F7C0(); virtual void vfn_0x34_0061F7C0(); virtual void vfn_0x38_0061F7C0(); virtual void vfn_0x3c_0061F7C0();
    virtual void vfn_0x40_0061F7C0(); virtual void vfn_0x44_0061F7C0(); virtual void vfn_0x48_0061F7C0(); virtual void vfn_0x4c_0061F7C0();
    virtual void vfn_0x50_0061F7C0(); virtual void vfn_0x54_0061F7C0(); virtual void vfn_0x58_0061F7C0(); virtual void vfn_0x5c_0061F7C0();
    virtual void vfn_0x60_0061F7C0(); virtual void vfn_0x64_0061F7C0(); virtual void vfn_0x68_0061F7C0(); virtual void vfn_0x6c_0061F7C0();
    virtual void vfn_0x70_0061F7C0(); virtual void vfn_0x74_0061F7C0(); virtual void vfn_0x78_0061F7C0(); virtual void vfn_0x7c_0061F7C0();
    virtual void vfn_0x80_0061F7C0(); virtual cISC4LotManager_0061F7C0 *GetLotManager(); };
class cISC4ZoneManager_0061F7C0 { public: virtual void vfn_0x0_0061F7C0(); virtual void vfn_0x4_0061F7C0(); virtual void vfn_0x8_0061F7C0(); virtual void vfn_0xc_0061F7C0();
    virtual void vfn_0x10_0061F7C0(); virtual void vfn_0x14_0061F7C0(); virtual void vfn_0x18_0061F7C0(); virtual void vfn_0x1c_0061F7C0();
    virtual void vfn_0x20_0061F7C0(); virtual void vfn_0x24_0061F7C0(); virtual void vfn_0x28_0061F7C0(); virtual void vfn_0x2c_0061F7C0();
    virtual int GetZoneType(int x, int z); };
class cISC4OccupantManager_0061F7C0 { public: virtual void vfn_0x0_0061F7C0(); virtual void vfn_0x4_0061F7C0(); virtual void vfn_0x8_0061F7C0(); virtual void vfn_0xc_0061F7C0();
    virtual void vfn_0x10_0061F7C0(); virtual void vfn_0x14_0061F7C0(); virtual void vfn_0x18_0061F7C0(); virtual void vfn_0x1c_0061F7C0();
    virtual void vfn_0x20_0061F7C0(); virtual void vfn_0x24_0061F7C0(); virtual void vfn_0x28_0061F7C0(); virtual void vfn_0x2c_0061F7C0();
    virtual void vfn_0x30_0061F7C0(); virtual void vfn_0x34_0061F7C0(); virtual void vfn_0x38_0061F7C0(); virtual void vfn_0x3c_0061F7C0();
    virtual void vfn_0x40_0061F7C0(); virtual void vfn_0x44_0061F7C0(); virtual void vfn_0x48_0061F7C0(); virtual void vfn_0x4c_0061F7C0();
    virtual void vfn_0x50_0061F7C0(); virtual void vfn_0x54_0061F7C0(); virtual void vfn_0x58_0061F7C0(); virtual void vfn_0x5c_0061F7C0();
    virtual void vfn_0x60_0061F7C0(); virtual void vfn_0x64_0061F7C0(); virtual void vfn_0x68_0061F7C0(); virtual void vfn_0x6c_0061F7C0();
    virtual void vfn_0x70_0061F7C0(); virtual void vfn_0x74_0061F7C0(); virtual void vfn_0x78_0061F7C0(); virtual void vfn_0x7c_0061F7C0();
    virtual bool CanDemolish(cIGZUnknown **blocker, int x, int z, int p5); };
// occupant filter base (0x005EA080 ctor): two vtables and one int
class cFilterBaseA_0061F7C0 { public: virtual void a0_0061F7C0(); };
class cFilterBaseB_0061F7C0 { public: cFilterBaseB_0061F7C0() {} virtual void b0_0061F7C0(); };
class cSC4OccupantFilter_0061F7C0 : public cFilterBaseA_0061F7C0, public cFilterBaseB_0061F7C0 { public: cSC4OccupantFilter_0061F7C0(); virtual void a0_0061F7C0(); virtual void b0_0061F7C0(); int x; };
class cDemolitionFilter_0061F7C0 : public cSC4OccupantFilter_0061F7C0   // vtables 0x00AA825C / 0x00AA8244
{
public:
    virtual void AddRef();
    virtual void Release();
    static void *operator new(unsigned int size) { return OperatorNew_005E55E0_0061F7C0(size); }
};
class cISC4Demolition_0061F7C0 { public: virtual void vfn_0x0_0061F7C0(); virtual void vfn_0x4_0061F7C0(); virtual void vfn_0x8_0061F7C0(); virtual void vfn_0xc_0061F7C0();
    virtual void vfn_0x10_0061F7C0(); virtual void vfn_0x14_0061F7C0();
    virtual bool DemolishRegion(int a, cSC4CellRegion_0061F7C0 *m, int b, unsigned __int64 flags, cDemolitionFilter_0061F7C0 *f, tDemolishResult_0061F7C0 *result, int p4, int e, int g, int h); };
extern cISC4City_0061F7C0 *DAT_00b43cec_0061F7C0;   // 0x00B43CEC
extern cISC4OccupantManager_0061F7C0 *DAT_00b43d0c_0061F7C0;   // 0x00B43D0C
extern cISC4ZoneManager_0061F7C0 *DAT_00b43d14_0061F7C0; // 0x00B43D14
extern cISC4Demolition_0061F7C0 *DAT_00b43d00_0061F7C0;       // 0x00B43D00
// Collects the cells to demolish: every cell of the lots under the given cells that cannot be cleared by the demolisher is marked
// in a new region, which is then handed to the demolish tool. Returns true when there was nothing to do or the tool succeeded.
#pragma code_seg(".text$0061F7C0")
bool ComputeDemolition_0061F7C0(const std::vector<cCell_0061F7C0> &cells, cSC4CellRegion_0061F7C0 **region, tDemolishResult_0061F7C0 *result, int arg4, int arg5)
{
	std::vector<tCellRect_0061F7C0> rects;
	tCellRect_0061F7C0 bounds;
	bounds.left = 0x7fffffff;
	bounds.top = 0x7fffffff;
	bounds.right = 0;
	bounds.bottom = 0;
	std::vector<cCell_0061F7C0>::const_iterator it = cells.begin();
	std::vector<cCell_0061F7C0>::const_iterator end = cells.end();
	cISC4LotManager_0061F7C0 *grid = DAT_00b43cec_0061F7C0->GetLotManager();
	for (; it != end; ++it)
	{
		int x = it->x;
		int z = it->z;
		if (x < bounds.left)
			bounds.left = x;
		if (x >= bounds.right)
			bounds.right = x + 1;
		if (z < bounds.top)
			bounds.top = z;
		if (z >= bounds.bottom)
			bounds.bottom = z + 1;
		cLot_0061F7C0 *lot = grid->GetLot(x, z, 0);
		if (lot)
		{
			tCellRect_0061F7C0 lotRect;
			lot->GetBounds(&lotRect);
			lotRect.bottom++;
			lotRect.right++;
			if (bounds.left >= lotRect.left)
				bounds.left = lotRect.left;
			if (bounds.top >= lotRect.top)
				bounds.top = lotRect.top;
			if (bounds.right <= lotRect.right)
				bounds.right = lotRect.right;
			if (bounds.bottom <= lotRect.bottom)
				bounds.bottom = lotRect.bottom;
			rects.push_back(lotRect);
		}
	}
	if (bounds.right < bounds.left)
		return true;
	*region = new cSC4CellRegion_0061F7C0(bounds, false);
	// both are kept in slots of their own over the loops ([esp+0x1c], [esp+0x18])
	cISC4OccupantManager_0061F7C0 *demolisher = DAT_00b43d0c_0061F7C0;
	cISC4ZoneManager_0061F7C0 *checker = DAT_00b43d14_0061F7C0;
	unsigned int types = 0;
	for (std::vector<tCellRect_0061F7C0>::iterator rect = rects.begin(); rect != rects.end(); ++rect)
	{
		for (int x = rect->left; x < rect->right; ++x)
		{
			for (int z = rect->top; z < rect->bottom; ++z)
			{
				int type = checker->GetZoneType(x, z);
				if (type)
				{
					cIGZUnknown *blocker = 0;
					if (!demolisher->CanDemolish(&blocker, x, z, arg5))
					{
						(*region)->SetCell(x, z, true);
						types |= 1 << type;
					}
					if (blocker)
						blocker->Release();
				}
			}
		}
	}
	if (types & 0xfc00)
		return false;
	result->field_0x00 = 0;
	result->field_0x04 = 0;
	cISC4Demolition_0061F7C0 *tool = DAT_00b43d00_0061F7C0;
	cRZAutoRefCount<cDemolitionFilter_0061F7C0> filter(new cDemolitionFilter_0061F7C0);
	return tool->DemolishRegion(0, *region, 1, 0x2001, filter, result, arg4, 0, 0, 0);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
