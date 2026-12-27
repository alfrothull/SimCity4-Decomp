#include "cRZAutoRefCount.h"
class cIGZUnknown
{
public:
	virtual bool QueryInterface(unsigned long riid, void **out);
	virtual unsigned long AddRef();
	virtual unsigned long Release();
};
struct cDrawArea_005BCD00 { int left, top, right, bottom; };
class cISC4EffectMaps_005BCD00 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_005BCD00(); virtual void vfn_0x10_005BCD00(); virtual void vfn_0x14_005BCD00(); virtual void vfn_0x18_005BCD00(); virtual void vfn_0x1c_005BCD00(); virtual void vfn_0x20_005BCD00();
	virtual void Draw(int id, const cDrawArea_005BCD00 *area, int mode, int size);	// +0x24
};
extern cIGZUnknown *DAT_00b43d1c_005BCD00;
struct cDrawSource_005BCD00
{
	char pad_0x00[0x38];
	int field_0x38;
	int field_0x3c;
	char pad_0x40[8];
	float field_0x48;
};
class cDrawControl_005BCD00
{
public:
	void Update();
private:
	char pad_0x00[0xc];
	cDrawSource_005BCD00 *mSource;		// +0x0C
	char pad_0x10[0x20];
	cDrawArea_005BCD00 mArea;			// +0x30
	bool mDrawn;				// +0x40
	cDrawArea_005BCD00 mDrawnArea;		// +0x44
	int mDrawnMode;				// +0x54
};
inline int RoundHalfDown_005BCD00(float value)
{
	float half = value + 0.5f;
	float shifted = half + 12582912.0f;
	int rounded = *reinterpret_cast<int *>(&shifted) - 0x4b400000;
	int lower = rounded - 1;
	if (value == static_cast<float>(lower)) rounded = lower;
	return rounded;
}
inline cISC4EffectMaps_005BCD00 *QueryDrawTarget_005BCD00(cIGZUnknown *source)	// also expanded in 0x005BCDD0
{
	cRZAutoRefCount<cISC4EffectMaps_005BCD00> target;
	source->QueryInterface(0xa5eaa1a, target.AsPPVoid());
	cISC4EffectMaps_005BCD00 *result = target;
	if (result)
		result->AddRef();
	return result;			// the caller owns this reference
}

#pragma code_seg(".text$005BCD00")
void cDrawControl_005BCD00::Update()
{
	cISC4EffectMaps_005BCD00 *target = QueryDrawTarget_005BCD00(DAT_00b43d1c_005BCD00);
	target->Draw(mSource->field_0x38, &mArea, mSource->field_0x3c, RoundHalfDown_005BCD00(mSource->field_0x48));
	mDrawnMode = mSource->field_0x3c;
	mDrawnArea = mArea;
	mDrawn = true;
	target->Release();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
