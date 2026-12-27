// cSC4ViewInputControlLabelTool_004BD5A0::OnMouseMove
#include "gzcom.h"
#include "cRZAutoRefCount.h"

// default fill value of an unset vector component
extern float gUnsetViewInputComponent_004BD5A0;   // 0x00B21830

struct cS3DVector3_004BD5A0
{
	float x, y, z;
	cS3DVector3_004BD5A0() : x(gUnsetViewInputComponent_004BD5A0), y(gUnsetViewInputComponent_004BD5A0), z(gUnsetViewInputComponent_004BD5A0) {}
	cS3DVector3_004BD5A0(const cS3DVector3_004BD5A0 &other) : x(other.x), y(other.y), z(other.z) {}
};

#define SLOT4_004BD5A0(a, b, c, d) virtual void vfn_##a() = 0; virtual void vfn_##b() = 0; virtual void vfn_##c() = 0; virtual void vfn_##d() = 0;

class cISC4TextDecalOccupant_004BD5A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004BD5A0() = 0; virtual void vfn_0x10_004BD5A0() = 0; virtual void vfn_0x14_004BD5A0() = 0; virtual void vfn_0x18_004BD5A0() = 0;
	virtual void vfn_0x1c(bool value) = 0;   // +0x1c
};

class cISC43DRender_004BD5A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004BD5A0() = 0;
	SLOT4_004BD5A0(0x10, 0x14, 0x18, 0x1c) SLOT4_004BD5A0(0x20, 0x24, 0x28, 0x2c) SLOT4_004BD5A0(0x30, 0x34, 0x38, 0x3c) SLOT4_004BD5A0(0x40, 0x44, 0x48, 0x4c)
	SLOT4_004BD5A0(0x50, 0x54, 0x58, 0x5c) SLOT4_004BD5A0(0x60, 0x64, 0x68, 0x6c) SLOT4_004BD5A0(0x70, 0x74, 0x78, 0x7c) SLOT4_004BD5A0(0x80, 0x84, 0x88, 0x8c)
	SLOT4_004BD5A0(0x90, 0x94, 0x98, 0x9c) SLOT4_004BD5A0(0xa0, 0xa4, 0xa8, 0xac) SLOT4_004BD5A0(0xb0, 0xb4, 0xb8, 0xbc) SLOT4_004BD5A0(0xc0, 0xc4, 0xc8, 0xcc)
	SLOT4_004BD5A0(0xd0, 0xd4, 0xd8, 0xdc) SLOT4_004BD5A0(0xe0, 0xe4, 0xe8, 0xec)
	virtual bool PickTerrain(int x, int z, cS3DVector3_004BD5A0 &position, bool flag, bool flag2) = 0;   // +0xf0
};
#undef SLOT4
extern cISC43DRender_004BD5A0 *g3DRender_004BD5A0;   // 0x00B43DD0

class cSC4ViewInputControlLabelTool_004BD5A0
{
public:
	enum State { kStateIdle = 0, kStatePressed = 1, kStateDragging = 2 };
	bool OnMouseMove(int x, int z, uint32_t modifiers);
	void UpdateTextDecal_004BD5A0(cS3DVector3_004BD5A0 position, cISC4TextDecalOccupant_004BD5A0 *decal);    // 0x004BD320
	cISC4TextDecalOccupant_004BD5A0 *GetDecalOccupantAt_004BD5A0(const cS3DVector3_004BD5A0 &position);      // 0x004BCDC0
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
		cISC43DRender_004BD5A0 *view = g3DRender_004BD5A0;
		if (view)
		{
		cS3DVector3_004BD5A0 position;
		if (view->PickTerrain(x, z, position, false, true))
			UpdateTextDecal_004BD5A0(position, label);
	}
	}
	if (state == kStateIdle)
	{
		cISC43DRender_004BD5A0 *view = g3DRender_004BD5A0;
		if (view)
		{
		cS3DVector3_004BD5A0 position;
		cRZAutoRefCount<cISC4TextDecalOccupant_004BD5A0> decal;
		if (view->PickTerrain(x, z, position, false, true))
			decal = GetDecalOccupantAt_004BD5A0(position);
		SetSelection_004BD5A0(decal);
	}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
