#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include <vector>
#include "cISC4City.h"

struct cS3DVector3_004E92A0
{
	float fX, fY, fZ;
	float &operator[](int i) { return (&fX)[i]; }
	const float &operator[](int i) const { return (&fX)[i]; }
	cS3DVector3_004E92A0 &operator=(const cS3DVector3_004E92A0 &o)
	{
		for (int i = 0; i < 3; ++i)
			(*this)[i] = o[i];
		return *this;
	}
};

// Axis-aligned rectangle on the ground plane, in metres.
struct cGroundRect_004E92A0
{
	float left, top, right, bottom;

	bool Intersect(const cGroundRect_004E92A0 &a, const cGroundRect_004E92A0 &b);  // 0x004E8380
};

// The same rectangle in cells.
struct cCellRect_004E92A0
{
	int left, top, right, bottom;

	void Set(int x0, int z0, int x1, int z1)
	{
		left = x0;
		top = z0;
		right = x1;
		bottom = z1;
	}
};

class cAudioListener_004E92A0 : public cIGZUnknown
{
public:
	uint8_t pad_0x04[0x08];
	cS3DVector3_004E92A0 mDirection;  // +0x0C
	uint8_t pad_0x18[0x0C];
	cS3DVector3_004E92A0 mPosition;   // +0x24
};

class cSC4AudioCOMDirector_004E92A0
{
public:
	uint8_t pad_0x00[0x64];
	cRZAutoRefCount<cAudioListener_004E92A0> mListener;  // +0x64
};
cSC4AudioCOMDirector_004E92A0 *GetSC4AudioCOMDirector_004E92A0();

#define VFN_004E92A0(n) virtual void vfn_##n();
#define VFN4_004E92A0(n) VFN_004E92A0(n##0) VFN_004E92A0(n##4) VFN_004E92A0(n##8) VFN_004E92A0(n##C)
#define VFN16(n) VFN4_004E92A0(n##0) VFN4_004E92A0(n##1) VFN4_004E92A0(n##2) VFN4_004E92A0(n##3)

class cCellGrid_004E92A0   // class not identified
{
public:
	VFN4_004E92A0(0x0) VFN4_004E92A0(0x1) VFN4_004E92A0(0x2) VFN4_004E92A0(0x3) VFN_004E92A0(0x40) VFN_004E92A0(0x44) VFN_004E92A0(0x48)
	virtual void PositionToCell(float x, float z, int *cellX, int *cellZ);  // +0x4C
};

extern cISC4City *DAT_00b43cec_004E92A0;

struct SC4ViewUtilities_004E92A0
{
	uint8_t pad_0x00[0x0C];
	int mZoom;  // +0x0C
};
extern SC4ViewUtilities_004E92A0 *DAT_00b43dd8_004E92A0;
extern bool DAT_00b09824_004E92A0;

class cSC4AudioAmbienceManager_004E92A0
{
public:
	void _UpdateAttentionRect();

private:
	uint8_t pad_0x00[0x24];
	cCellGrid_004E92A0 *mGrid;       // +0x24
	uint8_t pad_0x28[0x08];
	int mZoom;                    // +0x30
	cS3DVector3_004E92A0 mPosition;        // +0x34
	cS3DVector3_004E92A0 mDirection;       // +0x40
	uint8_t pad_0x4C[0x08];
	std::vector<float> mRadii;    // +0x54
	std::vector<uint32_t> mLayerIds;  // +0x60
	cCellRect_004E92A0 mCells;             // +0x6C
	cCellRect_004E92A0 mPreviousCells;     // +0x7C
	cGroundRect_004E92A0 mAudible;         // +0x8C
	cGroundRect_004E92A0 mCityBounds;      // +0x9C
};

#pragma code_seg(".text$004E92A0")
void cSC4AudioAmbienceManager_004E92A0::_UpdateAttentionRect()
{
	cSC4AudioCOMDirector_004E92A0 *director = GetSC4AudioCOMDirector_004E92A0();
	cAudioListener_004E92A0 *listener = director ? director->mListener : cRZAutoRefCount<cAudioListener_004E92A0>();
	mPosition = listener->mPosition;
	mDirection = listener->mDirection;
	mZoom = DAT_00b43dd8_004E92A0->mZoom;
	const float &radius = mRadii[mZoom];
	cGroundRect_004E92A0 range;
	range.left = mPosition[0] - radius;
	range.top = mPosition[2] - radius;
	range.right = radius + mPosition[0];
	range.bottom = radius + mPosition[2];
	mAudible.Intersect(range, mCityBounds);

	int x0, z0, x1, z1;
	mGrid->PositionToCell(mAudible.left, mAudible.top, &x0, &z0);
	mGrid->PositionToCell(mAudible.right, mAudible.bottom, &x1, &z1);
	int countX = DAT_00b43cec_004E92A0->CellCountX();
	int countZ = DAT_00b43cec_004E92A0->CellCountZ();
	x0 = std::max(x0, 0);
	x1 = std::min(x1, countX - 1);
	z0 = std::max(z0, 0);
	z1 = std::min(z1, countZ - 1);
	x0 &= ~1;
	z0 &= ~1;
	x1 &= ~1;
	z1 &= ~1;
	if (DAT_00b09824_004E92A0)
	{
		mPreviousCells.Set(x0, z0, x1, z1);
		mCells.Set(x0, z0, x1, z1);
		DAT_00b09824_004E92A0 = false;
	}
	else
	{
		mPreviousCells = mCells;
		mCells.Set(x0, z0, x1, z1);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
