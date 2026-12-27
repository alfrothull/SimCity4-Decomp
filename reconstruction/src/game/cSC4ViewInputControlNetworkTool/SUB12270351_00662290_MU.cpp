#include <math.h>
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
#include "cRZAutoRefCount.h"
#pragma intrinsic(fabs)

// default fill value of an unset vector component
extern float gUnsetComponent_00B46894_00662290_00662290;

struct cS3DVector3_00662290_00662290
{
	float x, y, z;
	cS3DVector3_00662290_00662290() : x(gUnsetComponent_00B46894_00662290_00662290), y(gUnsetComponent_00B46894_00662290_00662290), z(gUnsetComponent_00B46894_00662290_00662290) {}
	cS3DVector3_00662290_00662290(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_00662290_00662290(const cS3DVector3_00662290_00662290 &other) : x(other.x), y(other.y), z(other.z) {}
	cS3DVector3_00662290_00662290 &operator=(const cS3DVector3_00662290_00662290 &other) { x = other.x; y = other.y; z = other.z; return *this; }
};

// codegen-only: the three __forceinline marks; plain inline leaves calls the original does not have (rel 0.17 to 0.32).
struct cS3DMatrix3_00662290_00662290
{
	cS3DVector3_00662290_00662290 rows[3];
	__forceinline cS3DMatrix3_00662290_00662290() {}
	cS3DMatrix3_00662290_00662290 &operator=(const cS3DMatrix3_00662290_00662290 &other) { rows[0] = other.rows[0]; rows[1] = other.rows[1]; rows[2] = other.rows[2]; return *this; }
	void SetColumn_00662290(int i, const cS3DVector3_00662290_00662290 &column) { (&rows[0].x)[i] = column.x; (&rows[1].x)[i] = column.y; (&rows[2].x)[i] = column.z; }
	void SetIdentity()
	{
		SetColumn_00662290(0, cS3DVector3_00662290_00662290(1.0f, 0.0f, 0.0f));
		SetColumn_00662290(1, cS3DVector3_00662290_00662290(0.0f, 1.0f, 0.0f));
		SetColumn_00662290(2, cS3DVector3_00662290_00662290(0.0f, 0.0f, 1.0f));
	}
};

struct cS3DTransform_00662290_00662290
{
	uint8_t changeCount;
	uint8_t changeFlags;     // 1: moved, 2: scaled, 4: rotated
	cS3DMatrix3_00662290_00662290 rotation;    // +0x04
	cS3DVector3_00662290_00662290 position;    // +0x28
	float scale;             // +0x34
	__forceinline cS3DTransform_00662290_00662290()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position = cS3DVector3_00662290_00662290(0.0f, 0.0f, 0.0f);
		changeFlags = 0;
		changeCount = 0;
	}
	void SetPosition(const cS3DVector3_00662290_00662290 &newPosition)
	{
		position = newPosition;
		changeFlags |= 1;
		changeCount++;
	}
	__forceinline void SetScale(float newScale)
	{
		scale = newScale;
		if (newScale == 1.0f)
			changeFlags &= ~2;
		else
			changeFlags |= 2;
		changeCount++;
	}
};

class cISC4Effect_00662290_00662290
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Start(int transition);                                // +0x0c
	virtual void Stop(int transition);                                 // +0x10
	virtual bool IsRunning();                                          // +0x14
	virtual void vfn_0x18_00662290(); virtual void vfn_0x1c_00662290();
	virtual void SetMarkerTransform(const cS3DTransform_00662290_00662290 &transform);   // +0x20
};

class cSC4LocalGridHelper_00662290_00662290
{
public:
	void SetPosition(const cS3DVector3_00662290_00662290 &position);            // 0x005FB360
	void Show(bool show);                                              // 0x005FB2D0
private:
	cISC4Effect_00662290_00662290 *mGrid;
};

class cISC4Camera_00662290_00662290
{
public:
	int GetRotation() const { return mRotation; }
private:
	char pad_0x00[0x10c];
	int mRotation;                                                     // +0x10c
};
class cISC43DRender_00662290_00662290
{
public:
	virtual void vfn_0x00_00662290(); virtual void vfn_0x04_00662290(); virtual void vfn_0x08_00662290(); virtual void vfn_0x0c_00662290(); virtual void vfn_0x10_00662290(); virtual void vfn_0x14_00662290();
	virtual void vfn_0x18_00662290(); virtual void vfn_0x1c_00662290(); virtual void vfn_0x20_00662290(); virtual void vfn_0x24_00662290(); virtual void vfn_0x28_00662290(); virtual void vfn_0x2c_00662290();
	virtual void vfn_0x30_00662290(); virtual void vfn_0x34_00662290(); virtual void vfn_0x38_00662290(); virtual void vfn_0x3c_00662290();
	virtual cISC4Camera_00662290_00662290 *GetCameraControl();                         // +0x40
};
class cISC4View3DWin_00662290_00662290
{
public:
	virtual void vfn_0x00_00662290(); virtual void vfn_0x04_00662290(); virtual void vfn_0x08_00662290(); virtual void vfn_0x0c_00662290();
	virtual cISC43DRender_00662290_00662290 *GetRenderer();                     // +0x10
	virtual void vfn_0x14_00662290(); virtual void vfn_0x18_00662290(); virtual void vfn_0x1c_00662290(); virtual void vfn_0x20_00662290(); virtual void vfn_0x24_00662290(); virtual void vfn_0x28_00662290();
	virtual void vfn_0x2c_00662290(); virtual void vfn_0x30_00662290(); virtual void vfn_0x34_00662290(); virtual void vfn_0x38_00662290(); virtual void vfn_0x3c_00662290(); virtual void vfn_0x40_00662290();
	virtual void vfn_0x44_00662290(); virtual void vfn_0x48_00662290(); virtual void vfn_0x4c_00662290(); virtual void vfn_0x50_00662290(); virtual void vfn_0x54_00662290(); virtual void vfn_0x58_00662290();
	virtual void vfn_0x5c_00662290(); virtual void vfn_0x60_00662290(); virtual void vfn_0x64_00662290(); virtual void vfn_0x68_00662290(); virtual void vfn_0x6c_00662290(); virtual void vfn_0x70_00662290();
	virtual void vfn_0x74_00662290(); virtual void vfn_0x78_00662290(); virtual void vfn_0x7c_00662290(); virtual void vfn_0x80_00662290(); virtual void vfn_0x84_00662290(); virtual void vfn_0x88_00662290();
	virtual void vfn_0x8c_00662290();
	virtual bool PickTerrain(int x, int y, cS3DVector3_00662290_00662290 *position, bool ignoreWater);   // +0x90
};
class cISC4CursorMode_00662290_00662290
{
public:
	virtual void vfn_0x00_00662290(); virtual void vfn_0x04_00662290(); virtual void vfn_0x08_00662290(); virtual void vfn_0x0c_00662290(); virtual void vfn_0x10_00662290(); virtual void vfn_0x14_00662290();
	virtual void vfn_0x18_00662290(); virtual void vfn_0x1c_00662290(); virtual void vfn_0x20_00662290(); virtual void vfn_0x24_00662290(); virtual void vfn_0x28_00662290(); virtual void vfn_0x2c_00662290();
	virtual void vfn_0x30_00662290(); virtual void vfn_0x34_00662290(); virtual void vfn_0x38_00662290(); virtual void vfn_0x3c_00662290(); virtual void vfn_0x40_00662290(); virtual void vfn_0x44_00662290();
	virtual void vfn_0x48_00662290(); virtual void vfn_0x4c_00662290();
	virtual bool IsHidden();                                           // +0x50
};

// the placement logic the tool forwards its input to
class cINetworkPlacement_00662290_00662290
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_00662290(); virtual void vfn_0x10_00662290(); virtual void vfn_0x14_00662290();
	virtual void GetCellCount(int &countX, int &countZ);               // +0x18
	virtual void vfn_0x1c_00662290(); virtual void vfn_0x20_00662290(); virtual void vfn_0x24_00662290(); virtual void vfn_0x28_00662290();
	virtual bool OnMouseMove(int x, int y, uint32_t modifiers);        // +0x2c
	virtual void Rotate();                                             // +0x30
	virtual bool CanRotate();                                          // +0x34
	virtual int GetCursorBase();                                       // +0x38
	virtual int GetDirection();                                        // +0x3c
};

inline double RoundDown_00662290_00662290(double value, double step) { return floor(value / step) * step; }

// The original sets the result on both exits of this comparison (0 on one, 1 on the other): an expanded function.
inline bool IsDifferentPosition_00662290_00662290(const cS3DVector3_00662290_00662290 &left, const cS3DVector3_00662290_00662290 &right)
{
	if (fabs(left.x - right.x) < 0.0001f && fabs(left.y - right.y) < 0.0001f && fabs(left.z - right.z) < 0.0001f)
		return false;
	return true;
}

class cSC4ViewInputControlNetworkTool_00662290_00662290
{
public:
	virtual void vfn_0x00_00662290(); virtual void vfn_0x04_00662290(); virtual void vfn_0x08_00662290(); virtual void vfn_0x0c_00662290(); virtual void vfn_0x10_00662290(); virtual void vfn_0x14_00662290();
	virtual void vfn_0x18_00662290(); virtual void vfn_0x1c_00662290();
	virtual void SetCursor(uint32_t id);                               // +0x20
	virtual void vfn_0x24_00662290(); virtual void vfn_0x28_00662290(); virtual void vfn_0x2c_00662290(); virtual void vfn_0x30_00662290(); virtual void vfn_0x34_00662290(); virtual void vfn_0x38_00662290();
	virtual void vfn_0x3c_00662290(); virtual void vfn_0x40_00662290(); virtual void vfn_0x44_00662290(); virtual void vfn_0x48_00662290(); virtual void vfn_0x4c_00662290();
	virtual bool OnMouseMove(int x, int y, uint32_t modifiers);        // +0x50
	virtual void vfn_0x54_00662290(); virtual void vfn_0x58_00662290(); virtual void vfn_0x5c_00662290(); virtual void vfn_0x60_00662290();
	virtual bool AmCapturing_00662290();                                        // +0x64

private:
	char pad_0x04[0x1c - 4];
	cISC4View3DWin_00662290_00662290 *mView;                                    // +0x1c
	char pad_0x20[0x2c - 0x20];
	cISC4CursorMode_00662290_00662290 *mMode;                                   // +0x2c
	float mGridSize;                                                   // +0x30
	cS3DVector3_00662290_00662290 mPosition;                                    // +0x34
	cRZAutoRefCount<cISC4Effect_00662290_00662290> mMarker;                     // +0x40
	cSC4LocalGridHelper_00662290_00662290 mGridHelper;                          // +0x44
	int field_0x48;
	cRZAutoRefCount<cINetworkPlacement_00662290_00662290> mPlacement;           // +0x4c
	int field_0x50;
	bool mShowDirection;                                               // +0x54
};

#pragma code_seg(".text$00662290")
bool cSC4ViewInputControlNetworkTool_00662290_00662290::OnMouseMove(int x, int y, uint32_t modifiers)
{
	cS3DVector3_00662290_00662290 position = mPosition;
	bool onTerrain = false;
	if (mView->PickTerrain(x, y, &position, false))
	{
		onTerrain = true;
		position.x = (float)(RoundDown_00662290_00662290(position.x, mGridSize) + mGridSize * 0.5);
		position.z = (float)(RoundDown_00662290_00662290(position.z, mGridSize) + mGridSize * 0.5);
	}
	bool moved = IsDifferentPosition_00662290_00662290(position, mPosition);
	mPosition = position;
	if (onTerrain && !AmCapturing_00662290())
	{
		if (moved)
		{
			mGridHelper.SetPosition(position);
			mGridHelper.Show(!mMode->IsHidden());
			if (mMarker)
			{
				cS3DTransform_00662290_00662290 transform;
				int countX, countZ;
				mPlacement->GetCellCount(countX, countZ);
				if (countX > 1)
				{
					float offset = (float)(countX - 1) * mGridSize * 0.5f;
					position.x -= offset;
					position.z -= offset;
				}
				transform.SetScale((float)countX * mGridSize);
				transform.SetPosition(position);
				mMarker->SetMarkerTransform(transform);
				if (!mMarker->IsRunning())
					mMarker->Start(0);
			}
		}
	}
	else
	{
		if (mMarker && mMarker->IsRunning())
			mMarker->Stop(0);
		mGridHelper.Show(false);
	}

	cINetworkPlacement_00662290_00662290 *placement = mPlacement;
	bool result = placement->OnMouseMove(x, y, modifiers);
	if (onTerrain && mShowDirection)
	{
		int cursorBase = placement->GetCursorBase();
		if (!(modifiers & 0x10))
		{
			if (mPlacement && mPlacement->CanRotate())
				mPlacement->Rotate();
			return true;
		}
		if (cursorBase)
		{
			int direction = placement->GetDirection();
			if (direction >= 0)
				SetCursor(((direction - mView->GetRenderer()->GetCameraControl()->GetRotation() * 2) & 7) + cursorBase);
		}
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
