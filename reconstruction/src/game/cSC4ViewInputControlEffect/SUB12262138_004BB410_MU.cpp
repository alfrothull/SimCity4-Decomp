#include "gzcom.h"
#include "cS3DTransform.h"
#include "cISC4View3DWin.h"
#include "cISC4VisualEffect.h"

// Layout of the integrated cS3DTransform (0x005D00F0).

class cSC4ViewInputControlEffect_004BB410
{
public:
	virtual void vfn_0x00_004BB410();
	virtual void vfn_0x04_004BB410();
	virtual void vfn_0x08_004BB410();
	virtual void vfn_0x0c_004BB410();
	virtual void vfn_0x10_004BB410();
	virtual void vfn_0x14_004BB410();
	virtual void vfn_0x18_004BB410();
	virtual void vfn_0x1c_004BB410();
	virtual void SetCursor_004BB410(int parameter);   // 0x20
	bool OnMouseDownL(int x, int y, uint32_t modifiers);
private:
	void PlayTriggerEffect_004BB410(const cS3DTransform &transform);   // 0x004BB360
	bool SetCapture_004BB410();                                        // 0x005FB130

	char pad_0x04[0x0c];
	int mParameter;                          // 0x10
	char pad_0x14[0x08];
	cISC4View3DWin *mView3D;                 // 0x1c
	char pad_0x20[0x08];
	bool mbActive;                           // 0x28
	bool mbPlaced;                           // 0x29
	bool mbEffectFinished;                   // 0x2a
	cS3DVector3 mPosition;                   // 0x2c
	cS3DTransform mTransform;                // 0x38
	char pad_0x70[0x1e];
	bool mbPlayTrigger;                      // 0x8e
	bool mbSnap;                             // 0x8f
	cISC4VisualEffect *mEffect_0x90;
	cISC4VisualEffect *mEffect_0x94;
	cISC4VisualEffect *mEffect_0x98;
	cISC4VisualEffect *mEffect_0x9c;
	cISC4VisualEffect *mEffect_0xa0;
};

#pragma code_seg(".text$004BB410")
bool cSC4ViewInputControlEffect_004BB410::OnMouseDownL(int x, int y, uint32_t modifiers)
{
	if (!mView3D)
		return false;

	if (mView3D->PickTerrain(x, y, reinterpret_cast<float *>(&mPosition), mbSnap))
	{
		mTransform.SetPosition(mPosition);
		if (mbPlayTrigger)
			PlayTriggerEffect_004BB410(mTransform);
		mbPlaced = true;
		if (mEffect_0x9c)
		{
			mEffect_0x9c->SetSourceTransform(mTransform);
			mEffect_0x9c->Start(0);
		}
		if (mEffect_0xa0)
			mEffect_0xa0->Stop(0);
		if (mEffect_0x98)
		{
			mEffect_0x98->SetSourceTransform(mTransform);
			if (mEffect_0x98->IsStarted())
				mEffect_0x98->Stop(0);
			mEffect_0x98->Start(0);
		}
		mbEffectFinished = mEffect_0x94 && !mEffect_0x94->IsStarted();
		if (!mbEffectFinished)
		{
			float strength = 1.0f;
			if (mEffect_0x94)
			{
				mEffect_0x94->SetFloatParams(11, &strength, 1);
				mEffect_0x94->SetVectorParams(10, &mPosition, 1);
			}
			if (mEffect_0x90)
			{
				mEffect_0x90->SetFloatParams(11, &strength, 1);
				mEffect_0x90->SetVectorParams(10, &mPosition, 1);
			}
		}
		mbActive = true;
		SetCapture_004BB410();
		SetCursor_004BB410(mParameter);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
