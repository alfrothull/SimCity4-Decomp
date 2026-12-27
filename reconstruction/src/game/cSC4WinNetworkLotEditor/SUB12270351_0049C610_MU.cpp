typedef unsigned int uint32_t;

struct cCellRect_0049C610
{
	int left, top, right, bottom;
	cCellRect_0049C610(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
	int Width() const { return right - left + 1; }
	int Height() const { return bottom - top + 1; }
};

// One bit per cell, a column of 32-bit words for each x.
class cRZCellMapBool_0049C610
{
public:
	cRZCellMapBool_0049C610(uint32_t width, uint32_t height, const bool &fill);   // 0x004422A0
	virtual ~cRZCellMapBool_0049C610() { DestroyData_0049C610(); }
	void DestroyData_0049C610();                                                  // 0x00441A60
private:
	uint32_t mWidth, mHeight, mWordsPerColumn;
	uint32_t **mColumns;
};
class cSC4CellRegion_0049C610
{
public:
	cSC4CellRegion_0049C610(const cCellRect_0049C610 &bounds, bool fill) : mBounds_0049C610(bounds), mCells_0049C610(bounds.Width(), bounds.Height(), fill) {}
private:
	cCellRect_0049C610 mBounds_0049C610;
	cRZCellMapBool_0049C610 mCells_0049C610;
};

class cISC4Demolition_0049C610
{
public:
	virtual void vfn_0x00_0049C610(); virtual void vfn_0x04_0049C610(); virtual void vfn_0x08_0049C610(); virtual void vfn_0x0c_0049C610(); virtual void vfn_0x10_0049C610(); virtual void vfn_0x14_0049C610(); 
	virtual void DemolishRegion(int kind, const cSC4CellRegion_0049C610 *region, int, int flags, int, int, int, int, int, int, int);   // +0x18
};
extern cISC4Demolition_0049C610 *gService_00B43D00_0049C610;
class cISC4LotManager_0049C610
{
public:
	virtual void vfn_0x00_0049C610(); virtual void vfn_0x04_0049C610(); virtual void vfn_0x08_0049C610(); virtual void vfn_0x0c_0049C610(); virtual void vfn_0x10_0049C610(); virtual void vfn_0x14_0049C610(); virtual void vfn_0x18_0049C610(); virtual void vfn_0x1c_0049C610(); virtual void vfn_0x20(); virtual void vfn_0x24_0049C610(); virtual void vfn_0x28_0049C610(); virtual void vfn_0x2c_0049C610(); virtual void vfn_0x30_0049C610(); virtual void vfn_0x34(); virtual void vfn_0x38_0049C610(); virtual void vfn_0x3c_0049C610(); virtual void vfn_0x40_0049C610(); virtual void vfn_0x44_0049C610(); virtual void vfn_0x48_0049C610(); virtual void vfn_0x4c_0049C610(); virtual void vfn_0x50_0049C610(); virtual void vfn_0x54_0049C610(); virtual void vfn_0x58_0049C610(); virtual void vfn_0x5c_0049C610(); virtual void vfn_0x60_0049C610(); 
	virtual void vfn_0x64(int left, int top, int right, int bottom);
};
extern cISC4LotManager_0049C610 *gLotManager_0049C610;   // 0x00B43D08
class cNetworkLotTarget_0049C610
{
public:
	virtual void vfn_0x00_0049C610(); virtual void vfn_0x04_0049C610(); virtual void vfn_0x08_0049C610(); virtual void vfn_0x0c_0049C610(); virtual void vfn_0x10_0049C610(); virtual void vfn_0x14_0049C610(); virtual void vfn_0x18_0049C610(); virtual void vfn_0x1c_0049C610(); virtual void vfn_0x20(); virtual void vfn_0x24_0049C610(); virtual void vfn_0x28_0049C610(); virtual void vfn_0x2c_0049C610(); virtual void vfn_0x30_0049C610(); 
	virtual void vfn_0x34(class cNetworkLotConfiguration_0049C610 *configuration);
};
class cNetworkLotPicker_0049C610
{
public:
	virtual void vfn_0x00_0049C610(); virtual void vfn_0x04_0049C610(); virtual void vfn_0x08_0049C610(); virtual void vfn_0x0c_0049C610(); virtual void vfn_0x10_0049C610(); virtual void vfn_0x14_0049C610(); virtual void vfn_0x18_0049C610(); virtual void vfn_0x1c_0049C610(); 
	virtual void vfn_0x20(int x, int z, uint32_t id, int, int);
};
class cNetworkLotConfiguration_0049C610
{
public:
	uint32_t GetID() const { return mID; }
private:
	char pad_0x00[0x28];
	uint32_t mID;   // +0x28
};

class cSC4WinNetworkLotEditor_0049C610
{
public:
	void Refresh3DView();
private:
	void UpdateNetworkLotConfiguration_0049C610();       // 0x0049C3A0
	char pad_0x000[0x190];
	int mActive;                                // +0x190, name inferred
	char pad_0x194[4];
	cNetworkLotPicker_0049C610 *mLotPicker;              // +0x198
	char pad_0x19c[0x1ec - 0x19c];
	cNetworkLotConfiguration_0049C610 *mConfiguration;   // +0x1ec
	cNetworkLotTarget_0049C610 *mTarget;                 // +0x1f0
	cNetworkLotPicker_0049C610 *mPiecePicker;            // +0x1f4, for ids 0x02xxxxxx
};

#pragma code_seg(".text$0049C610")
void cSC4WinNetworkLotEditor_0049C610::Refresh3DView()
{
	cISC4Demolition_0049C610 *highlighter = gService_00B43D00_0049C610;
	cISC4LotManager_0049C610 *lotManager = gLotManager_0049C610;
	if (mActive)
	{
		cSC4CellRegion_0049C610 region(cCellRect_0049C610(0, 0, 3, 3), true);
		highlighter->DemolishRegion(1, &region, 0, 0x2000, 0, 0, 0, 0, 0, 0, 0);
		lotManager->vfn_0x64(0, 0, 3, 3);
		UpdateNetworkLotConfiguration_0049C610();
		mTarget->vfn_0x34(mConfiguration);
		uint32_t id = mConfiguration->GetID();
		if ((id & 0xff000000) == 0x02000000)
			mPiecePicker->vfn_0x20(1, 1, id, 1, 0);
		else
			mLotPicker->vfn_0x20(1, 1, id, 1, 0);
	}
	else
	{
		cSC4CellRegion_0049C610 region(cCellRect_0049C610(0, 0, 3, 3), true);
		highlighter->DemolishRegion(1, &region, 0, 0x2000, 0, 0, 0, 0, 0, 0, 0);
		lotManager->vfn_0x64(0, 0, 3, 3);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
