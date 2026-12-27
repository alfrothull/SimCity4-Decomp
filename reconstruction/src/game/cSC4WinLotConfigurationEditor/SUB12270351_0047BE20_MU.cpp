typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef int int32_t;

template <class T> struct SC4Rect_0047BE20
{
	SC4Rect_0047BE20() {}
	SC4Rect_0047BE20(const T &l, const T &t, const T &r, const T &b) : left(l), top(t), right(r), bottom(b) {}
	T left, top, right, bottom;
};
typedef SC4Rect_0047BE20<int32_t> tCellRect_0047BE20;

class cRZCellMapBool_0047BE20
{
public:
	cRZCellMapBool_0047BE20(uint32_t width, uint32_t height, const bool &fill);   // 0x4422A0
	virtual ~cRZCellMapBool_0047BE20() { DestroyData_0047BE20(); }
	void DestroyData_0047BE20();                                             // 0x441A60
private:
	uint32_t mWidth, mHeight, mWordsPerColumn;
	uint32_t **mData;
};
class cSC4CellRegion_0047BE20
{
public:
	cSC4CellRegion_0047BE20(const tCellRect_0047BE20 &cells, bool fill)          // 0x442640, visible as in 005C5380 (not byte-verified here)
		: mBounds_0047BE20(cells), mCells_0047BE20(cells.right - cells.left + 1, cells.bottom - cells.top + 1, fill)
	{
	}
private:
	tCellRect_0047BE20 mBounds_0047BE20;
	cRZCellMapBool_0047BE20 mCells_0047BE20;
};

class cISC4OccupantFilter_0047BE20
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_0047BE20(); virtual void vfn_0x10_0047BE20(); virtual void vfn_0x14_0047BE20();
};
class cIOccupantFilterSource_0047BE20
{
public:
	virtual void vfn_0x00_0047BE20(); virtual void vfn_0x04_0047BE20(); virtual void vfn_0x08_0047BE20(); virtual void vfn_0x0c_0047BE20();
	virtual void vfn_0x10_0047BE20(); virtual void vfn_0x14_0047BE20();
};
class cSC4OccupantFilter_0047BE20 : public cISC4OccupantFilter_0047BE20, public cIOccupantFilterSource_0047BE20
{
public:
	cSC4OccupantFilter_0047BE20();   // 0x5EA080
private:
	uint32_t mRefCount;
};
class cLotEditorFilter_0047BE20 : public cSC4OccupantFilter_0047BE20   // vtables 0xA8D424, 0xA8D40C
{
public:
	virtual void vfn_0x10_0047BE20();
	virtual void vfn_0x14_0047BE20();
};

class cISC4Demolition_0047BE20
{
public:
	virtual void vfn_0x00_0047BE20(); virtual void vfn_0x04_0047BE20(); virtual void vfn_0x08_0047BE20(); virtual void vfn_0x0c_0047BE20();
	virtual void vfn_0x10_0047BE20(); virtual void vfn_0x14_0047BE20();
	virtual void vfn_0x18(int, const cSC4CellRegion_0047BE20 &region, int, int flags, int, int, int, int, int, int, int);
};
class cISC4Lot_0047BE20
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_0047BE20(); virtual void vfn_0x10_0047BE20(); virtual void vfn_0x14_0047BE20(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20_0047BE20(); virtual void vfn_0x24_0047BE20(); virtual void vfn_0x28_0047BE20(); virtual void vfn_0x2c_0047BE20(); virtual void vfn_0x30_0047BE20();
	virtual void vfn_0x34_0047BE20(); virtual void vfn_0x38(); virtual void vfn_0x3c_0047BE20(); virtual void vfn_0x40_0047BE20(); virtual void vfn_0x44_0047BE20();
	virtual void vfn_0x48_0047BE20(); virtual void vfn_0x4c_0047BE20(); virtual void vfn_0x50_0047BE20(); virtual void vfn_0x54_0047BE20(); virtual void vfn_0x58();
	virtual void vfn_0x5c_0047BE20(); virtual void vfn_0x60_0047BE20(); virtual void vfn_0x64(); virtual void vfn_0x68_0047BE20(); virtual void vfn_0x6c_0047BE20();
	virtual void vfn_0x70_0047BE20(); virtual void vfn_0x74_0047BE20(); virtual void vfn_0x78_0047BE20(); virtual void vfn_0x7c_0047BE20(); virtual void vfn_0x80_0047BE20();
	virtual void vfn_0x84_0047BE20(); virtual void vfn_0x88_0047BE20(); virtual void vfn_0x8c_0047BE20();
	virtual void vfn_0x90(int value);
};
class cSC4LotConfiguration_0047BE20
{
public:
	virtual void vfn_0x00_0047BE20(); virtual void vfn_0x04_0047BE20(); virtual void vfn_0x08_0047BE20(); virtual void vfn_0x0c_0047BE20();
	virtual void vfn_0x10_0047BE20(); virtual void vfn_0x14_0047BE20(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20_0047BE20(); virtual void vfn_0x24_0047BE20(); virtual void vfn_0x28_0047BE20(); virtual void vfn_0x2c_0047BE20();
	virtual void vfn_0x30_0047BE20(); virtual void vfn_0x34_0047BE20();
	virtual uint8_t vfn_0x38();
	char pad_0x04[0x1c];
	uint8_t mWidth, mDepth;      // +0x20, in tiles
};
class cISC4LotManager_0047BE20
{
public:
	virtual void vfn_0x00_0047BE20(); virtual void vfn_0x04_0047BE20(); virtual void vfn_0x08_0047BE20(); virtual void vfn_0x0c_0047BE20();
	virtual void vfn_0x10_0047BE20(); virtual void vfn_0x14_0047BE20(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20_0047BE20(); virtual void vfn_0x24_0047BE20(); virtual void vfn_0x28_0047BE20(); virtual void vfn_0x2c_0047BE20();
	virtual void vfn_0x30_0047BE20(); virtual void vfn_0x34_0047BE20(); virtual void vfn_0x38(); virtual void vfn_0x3c_0047BE20();
	virtual void vfn_0x40_0047BE20(); virtual void vfn_0x44_0047BE20(); virtual void vfn_0x48_0047BE20(); virtual void vfn_0x4c_0047BE20();
	virtual void vfn_0x50_0047BE20(); virtual void vfn_0x54_0047BE20();
	virtual bool vfn_0x58(int cellX, int cellZ, int width, int depth, int, cISC4Lot_0047BE20 **lot, int, uint8_t, cSC4LotConfiguration_0047BE20 *configuration);
	virtual void vfn_0x5c_0047BE20(); virtual void vfn_0x60_0047BE20();
	virtual void vfn_0x64(int left, int top, int right, int bottom);
};
class cISC4BuildingDeveloper_0047BE20
{
public:
	virtual void vfn_0x00_0047BE20(); virtual void vfn_0x04_0047BE20(); virtual void vfn_0x08_0047BE20(); virtual void vfn_0x0c_0047BE20();
	virtual void vfn_0x10_0047BE20(); virtual void vfn_0x14_0047BE20(); virtual void vfn_0x18();
	virtual void vfn_0x1c(cISC4Lot_0047BE20 *lot, cSC4LotConfiguration_0047BE20 *configuration, int, int);
};
class cISC4BuildingDevelopmentSimulator_0047BE20
{
public:
	virtual void vfn_0x00_0047BE20(); virtual void vfn_0x04_0047BE20(); virtual void vfn_0x08_0047BE20(); virtual void vfn_0x0c_0047BE20();
	virtual void vfn_0x10_0047BE20(); virtual void vfn_0x14_0047BE20(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20_0047BE20(); virtual void vfn_0x24_0047BE20(); virtual void vfn_0x28_0047BE20(); virtual void vfn_0x2c_0047BE20();
	virtual void vfn_0x30_0047BE20(); virtual void vfn_0x34_0047BE20(); virtual void vfn_0x38(); virtual void vfn_0x3c_0047BE20();
	virtual void vfn_0x40_0047BE20(); virtual void vfn_0x44_0047BE20(); virtual void vfn_0x48_0047BE20(); virtual void vfn_0x4c_0047BE20();
	virtual void vfn_0x50_0047BE20(); virtual void vfn_0x54_0047BE20(); virtual void vfn_0x58(); virtual void vfn_0x5c_0047BE20();
	virtual void vfn_0x60_0047BE20(); virtual void vfn_0x64(); virtual void vfn_0x68_0047BE20(); virtual void vfn_0x6c_0047BE20();
	virtual void vfn_0x70_0047BE20(); virtual void vfn_0x74_0047BE20(); virtual void vfn_0x78_0047BE20(); virtual void vfn_0x7c_0047BE20();
	virtual void vfn_0x80_0047BE20(); virtual void vfn_0x84_0047BE20(); virtual void vfn_0x88_0047BE20(); virtual void vfn_0x8c_0047BE20();
	virtual cISC4BuildingDeveloper_0047BE20 *vfn_0x90();
};
class cGridLineLayer_0047BE20   // name inferred: draws the four edges of the lot
{
public:
	virtual void vfn_0x00_0047BE20(); virtual void vfn_0x04_0047BE20(); virtual void vfn_0x08_0047BE20(); virtual void vfn_0x0c_0047BE20();
	virtual void vfn_0x10_0047BE20(); virtual void vfn_0x14_0047BE20(); virtual void vfn_0x18();
	virtual void vfn_0x1c(int x0, int z0, int x1, int z1, int, cGridLineLayer_0047BE20 *, int, int);
};
extern cISC4Demolition_0047BE20 *DAT_00b43d00_0047BE20;
extern cISC4LotManager_0047BE20 *DAT_00b43d08_0047BE20;
extern cISC4BuildingDevelopmentSimulator_0047BE20 *DAT_00b43d68_0047BE20;

class cSC4WinLotConfigurationEditor_0047BE20
{
public:
	void Refresh3DView();
private:
	char pad_0x000[0x190];
	cSC4LotConfiguration_0047BE20 *mLotConfiguration;   // +0x190
	char pad_0x194[4];
	cGridLineLayer_0047BE20 *field_0x198;
	char pad_0x19c[0x40];
	uint8_t field_0x1dc;
	int field_0x1e0, field_0x1e4;
};

#pragma code_seg(".text$0047BE20")
void cSC4WinLotConfigurationEditor_0047BE20::Refresh3DView()
{
	cISC4LotManager_0047BE20 *lotManager = DAT_00b43d08_0047BE20;
	cISC4Demolition_0047BE20 *lotDeveloper = DAT_00b43d00_0047BE20;
	if (mLotConfiguration)
	{
		cSC4CellRegion_0047BE20 region(tCellRect_0047BE20(0, 0, 26, 26), true);
		cISC4OccupantFilter_0047BE20 *filter = new cLotEditorFilter_0047BE20;
		// the binary builds this filter but does not pass it on
		filter->AddRef();
		lotDeveloper->vfn_0x18(1, region, 0, 0x2000, 0, 0, 0, 0, 0, 0, 0);
		filter->Release();
		lotManager->vfn_0x64(0, 0, 26, 26);
		cISC4BuildingDevelopmentSimulator_0047BE20 *city = DAT_00b43d68_0047BE20;
		cISC4Lot_0047BE20 *lot = 0;
		uint8_t zone = mLotConfiguration->vfn_0x38();
		if (field_0x1e0 == 0)
		{
			field_0x198->vfn_0x1c(0, 0, mLotConfiguration->mWidth + 1, 0, 9, field_0x198, 1, -1);
			field_0x198->vfn_0x1c(0, 0, 0, mLotConfiguration->mDepth + 1, 9, field_0x198, 1, -1);
			field_0x198->vfn_0x1c(0, mLotConfiguration->mDepth + 1, mLotConfiguration->mWidth + 1, mLotConfiguration->mDepth + 1, 9, field_0x198, 1, -1);
			field_0x198->vfn_0x1c(mLotConfiguration->mWidth + 1, 0, mLotConfiguration->mWidth + 1, mLotConfiguration->mDepth + 1, 9, field_0x198, 1, -1);
		}
		if (lotManager->vfn_0x58(1, 1, mLotConfiguration->mWidth, mLotConfiguration->mDepth, 2, &lot, 1, zone, mLotConfiguration))
		{
			city->vfn_0x90()->vfn_0x1c(lot, mLotConfiguration, field_0x1e4, 0);
			lot->vfn_0x90(field_0x1dc);
			lot->Release();
		}
	}
	else
	{
		cSC4CellRegion_0047BE20 region(tCellRect_0047BE20(0, 0, 26, 26), true);
		lotDeveloper->vfn_0x18(1, region, 0, 0x2000, 0, 0, 0, 0, 0, 0, 0);
		lotManager->vfn_0x64(0, 0, 26, 26);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
