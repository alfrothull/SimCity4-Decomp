#include "cISC4View3DWin.h"
class cISTETerrain_004BC870;

class cSC4GameOfLifeSimulator_004BC870
{
public:
	bool SetCell(int x, int z);                           // 0x004BBF00
	char GetCell(int x, int z) const { return mCells[z * mWidth + x]; }
	int field_0x00;
	int mMode;                                            // +0x04
private:
	int mWidth, mHeight;                                  // +0x08
	char *mCells, *mNextCells;                            // +0x10
	void *mOnSet, *mOnClear;                              // +0x18
	void *mContext;                                       // +0x20
};

struct cCellPoint_004BC870
{
	cCellPoint_004BC870(int cellX, int cellZ) : x(cellX), z(cellZ) {}
	void Set(int cellX, int cellZ) { x = cellX; z = cellZ; }
	int x, z;
};

class cSC4ViewInputControl_004BC870
{
public:
	virtual void vfn_0x00_004BC870();
	void SetCapture_004BC870();                                    // 0x005FB130
protected:
	bool mInitialized;                                    // +0x04
	char pad_0x05[0x17];
	cISC4View3DWin *mView3D;                              // +0x1c
	char pad_0x20[8];
};
class cSC4ViewInputControlGameOfLife_004BC870 : public cSC4ViewInputControl_004BC870
{
public:
	bool OnMouseDownL(int x, int y, uint32_t modifiers);
	void Refresh_004BC870();                                       // 0x004BC4D0
private:
	int mMessageTarget;                                   // +0x28, TODO(layout): registered as a message target
	cISTETerrain_004BC870 *mTerrain;                               // +0x2c
	float mCellSize, mInverseCellSize;                    // +0x30
	cCellPoint_004BC870 mLastCell;                                 // +0x38
	cSC4GameOfLifeSimulator_004BC870 mSimulator;                   // +0x40
};

#pragma code_seg(".text$004BC870")
bool cSC4ViewInputControlGameOfLife_004BC870::OnMouseDownL(int x, int y, uint32_t modifiers)
{
	float position[3];
	if (mView3D->PickTerrain(x, y, position, false))
	{
		SetCapture_004BC870();
		mLastCell.x = -1;
		mLastCell.z = -1;
		int cellX = (int)(position[0] * mInverseCellSize);
		int cellZ = (int)(position[2] * mInverseCellSize);
		mLastCell.Set(cellX, cellZ);
		mSimulator.mMode = mSimulator.GetCell(cellX, cellZ) != 0;
		mSimulator.SetCell(cellX, cellZ);
		Refresh_004BC870();
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
