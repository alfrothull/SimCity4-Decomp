#include "cS3DVector3.h"
#include "cISC43DRender.h"

struct cFloatRect_0048F660 { float left, top, right, bottom; };
struct cCellRect_0048F660
{
	int left, top, right, bottom;
	void Inflate(int cells) { left -= cells; top -= cells; right += cells; bottom += cells; }
};
class cSC4ModelBackgroundLoader_0048F660 { public: void ExpandLoadRect(cCellRect_0048F660 *rect, int zoom); };   // 0x0048CA40
class cSC4CameraControl_0048F660
{
public:
	char pad_0x00[0xc];
	int mZoom;                    // +0x0c
	char pad_0x10[0x3cc];
	cS3DVector3 mTarget;          // +0x3dc
	float field_0x3e8;
	cFloatRect_0048F660 mViewRect;         // +0x3ec
};
extern cSC4CameraControl_0048F660 *DAT_00b43dd8_0048F660;
extern cISC43DRender *DAT_00b43dd0_0048F660;
extern float DAT_00b216f8_0048F660;   // 0xB216F8, not in the image: set at start-up

// codegen-only: __forceinline; with plain inline cl calls both helpers out of line (415 B, rel 0.51)
__forceinline int FloorToInt_0048F660(float value)
{
	float biased = (value - 0.5f) + 12582912.0f;
	int result = reinterpret_cast<int &>(biased) - 0x4b400000;
	if (value == static_cast<float>(result + 1))
		result = result + 1;
	return result;
}
__forceinline int CeilToInt_0048F660(float value)
{
	float biased = (value + 0.5f) + 12582912.0f;
	int result = reinterpret_cast<int &>(biased) - 0x4b400000;
	if (value == static_cast<float>(result - 1))
		result = result - 1;
	return result;
}

class cSC4ModelMaker_0048F660
{
public:
	void UpdateModelLoadRect();
private:
	char pad_0x00[0x28];
	int mCityWidth, mCityDepth;                     // +0x28
	char pad_0x30[0x48];
	int mLimits[5];                                 // +0x78
	cCellRect_0048F660 mUpdateRect;                          // +0x8c
	int field_0x9c, field_0xa0;
	bool field_0xa4;
	int field_0xa8, field_0xac;
	uint32_t mLimitMask;                            // +0xb0
	uint32_t mActiveMask;                           // +0xb4
	bool field_0xb8;
	cSC4ModelBackgroundLoader_0048F660 *field_0xbc;
};
#pragma code_seg(".text$0048F660")
void cSC4ModelMaker_0048F660::UpdateModelLoadRect()
{
	cSC4CameraControl_0048F660 *camera = DAT_00b43dd8_0048F660;
	cISC43DRender *render = DAT_00b43dd0_0048F660;
	if (camera && render)
	{
		int zoom = camera->mZoom;
		cFloatRect_0048F660 view = camera->mViewRect;
		mUpdateRect.left = FloorToInt_0048F660(view.left * 0.0625f);
		mUpdateRect.right = CeilToInt_0048F660(view.right * 0.0625f);
		mUpdateRect.top = FloorToInt_0048F660(view.top * 0.0625f);
		mUpdateRect.bottom = CeilToInt_0048F660(view.bottom * 0.0625f);
		cS3DVector3 target = camera->mTarget;
		target += cS3DVector3(DAT_00b216f8_0048F660 * 2.0f, 0.0f, DAT_00b216f8_0048F660 * 2.0f);
		render->GetCameraControl();
		field_0x9c = FloorToInt_0048F660(target.x * 0.0625f);
		field_0xa0 = FloorToInt_0048F660(target.z * 0.0625f);
		if (field_0xb8 && field_0xbc)
			field_0xbc->ExpandLoadRect(&mUpdateRect, zoom);
		else
			mUpdateRect.Inflate(mLimits[zoom]);
		if (mUpdateRect.left < 0)
			mUpdateRect.left = 0;
		if (mUpdateRect.top < 0)
			mUpdateRect.top = 0;
		if (mUpdateRect.right >= mCityWidth)
			mUpdateRect.right = mCityWidth - 1;
		if (mUpdateRect.bottom >= mCityDepth)
			mUpdateRect.bottom = mCityDepth - 1;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
