// cSC4ViewInputControlLabelTool_004BD5A0::OnMouseMove
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cISC43DRender.h"

// default fill value of an unset vector component
extern float gUnsetViewInputComponent_004BD5A0;   // 0x00B21830

class cISC4TextDecalOccupant_004BD5A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004BD5A0() = 0; virtual void vfn_0x10_004BD5A0() = 0; virtual void vfn_0x14_004BD5A0() = 0; virtual void vfn_0x18_004BD5A0() = 0;
	virtual void vfn_0x1c(bool value) = 0;   // +0x1c
};

#undef SLOT4
extern cISC43DRender *g3DRender_004BD5A0;   // 0x00B43DD0

class cSC4ViewInputControlLabelTool_004BD5A0
{
public:
	enum State { kStateIdle = 0, kStatePressed = 1, kStateDragging = 2 };
	bool OnMouseMove(int x, int z, uint32_t modifiers);
	void UpdateTextDecal_004BD5A0(cS3DVector3 position, cISC4TextDecalOccupant_004BD5A0 *decal);    // 0x004BD320
	cISC4TextDecalOccupant_004BD5A0 *GetDecalOccupantAt_004BD5A0(const cS3DVector3 &position);      // 0x004BCDC0
	void SetSelection_004BD5A0(cISC4TextDecalOccupant_004BD5A0 *decal);                             // 0x004BCE80

	virtual void vfn_0x00_004BD5A0();
	char pad_0x04[0x2c - 4];
	int state;                       // +0x2C
	cISC4TextDecalOccupant_004BD5A0 *label;   // +0x30
};

#pragma code_seg(".text$004BD5A0")
bool cSC4ViewInputControlLabelTool_004BD5A0::OnMouseMove(int x, int z, uint32_t modifiers)
{
	if (state == kStatePressed && label)
	{
		state = kStateDragging;
		label->vfn_0x1c(true);
	}
	if (state == kStateDragging)
	{
		cISC43DRender *view = g3DRender_004BD5A0;
		if (view)
		{
		cS3DVector3 position(gUnsetViewInputComponent_004BD5A0);
		if (view->PickTerrain(x, z, reinterpret_cast<float *>(&position), false, true))
			UpdateTextDecal_004BD5A0(position, label);
	}
	}
	if (state == kStateIdle)
	{
		cISC43DRender *view = g3DRender_004BD5A0;
		if (view)
		{
		cS3DVector3 position(gUnsetViewInputComponent_004BD5A0);
		cRZAutoRefCount<cISC4TextDecalOccupant_004BD5A0> decal;
		if (view->PickTerrain(x, z, reinterpret_cast<float *>(&position), false, true))
			decal = GetDecalOccupantAt_004BD5A0(position);
		SetSelection_004BD5A0(decal);
	}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
