#include "cRZAutoRefCount.h"

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

struct cS3DVector3
{
	float x, y, z;

	cS3DVector3(float a, float b, float c) : x(a), y(b), z(c) {}
	cS3DVector3(const cS3DVector3 &other) : x(other.x), y(other.y), z(other.z) {}
	cS3DVector3 &operator-=(const cS3DVector3 &other)
	{
		x -= other.x;
		y -= other.y;
		z -= other.z;
		return *this;
	}
};

class cISC4Occupant
{
public:
	V4 V4
	virtual bool GetPosition(cS3DVector3 *position);                        // +0x20
};
class cSC4TextDecalOccupant
{
public:
	cSC4TextDecalOccupant();                                                // 0x005F8300
	void *operator new(unsigned int size);                                  // 0x005F7D80

	V1
	virtual unsigned int AddRef();                                          // +0x04
	virtual unsigned int Release();                                         // +0x08
	virtual cISC4Occupant *AsOccupant();                                    // +0x0c

private:
	char pad_0x04[0xb8];
};

struct SC4DrawContext
{
	char pad_0x00[0x18];
	int rotation;                                                           // +0x18
};
class cISC43DRender
{
public:
	V4 V4 V1 V1
	virtual SC4DrawContext *GetDrawContext();                              // +0x28
	V16 V16 V16 V1
	virtual bool PickTerrain(int x, int y, cS3DVector3 *position, bool, bool); // +0xf0
};
class cISC4PropManager
{
public:
	V16 V1 V1 V1
	virtual bool AddCityProp(cISC4Occupant *occupant);                      // +0x4c
	V4 V4 V1
	virtual bool RemovePropA(cISC4Occupant *occupant);                      // +0x74
};
class cIGZAudioSystem
{
public:
	V4 V4 V1 V1 V1
	virtual void SendAudioMessage(unsigned int message, unsigned int sound, int, int, int);   // +0x2c
};
extern cISC43DRender *DAT_00b43dd0;
extern cISC4PropManager *DAT_00b43d10;
extern cIGZAudioSystem *DAT_00b43cb8;
extern float DAT_00b21830;                                                  // fill value of an unset vector component

class cSC4ViewInputControlLabelTool
{
public:
	enum State { kStateIdle, kStatePressed, kStateDragging };
	bool OnMouseDownL(int x, int y, int keys);

private:
	cSC4TextDecalOccupant *GetDecalOccupantAt(cS3DVector3 *position);   // 0x004BCDC0
	void SetSelection(cSC4TextDecalOccupant *decal);   // 0x004BCE80
	bool DoEditLabelUI(cSC4TextDecalOccupant *decal);   // 0x004BD6B0
	void UpdateTextDecal(cS3DVector3 position, cSC4TextDecalOccupant *decal);   // 0x004BD320

	char pad_0x00[0x2c];
	int mState;                                                             // +0x2c
	cSC4TextDecalOccupant *mSelectedDecal;                                  // +0x30
	cS3DVector3 mDragOffset;                                                // +0x34
	int mOrientation;                                                       // +0x40, of a label that is not on a road
};

// codegen-only: the pointer locals propManager and manager; known only from the bytes
// Left click with the label tool: picks up the label under the mouse, or places a new one and
// asks for its text.
#pragma code_seg(".text$004BD890")
bool cSC4ViewInputControlLabelTool::OnMouseDownL(int x, int y, int keys)
{
	if (DAT_00b43dd0)
	{
		cS3DVector3 position(DAT_00b21830, DAT_00b21830, DAT_00b21830);
		if (!DAT_00b43dd0->PickTerrain(x, y, &position, false, true))
			return false;

		cRZAutoRefCount<cSC4TextDecalOccupant> decal(GetDecalOccupantAt(&position));
		if (!decal)
		{
			cSC4TextDecalOccupant *newDecal = new cSC4TextDecalOccupant;
			if (newDecal)
				newDecal->AddRef();
			cISC4PropManager *propManager = DAT_00b43d10;
			propManager->AddCityProp(newDecal->AsOccupant());
			if (!DoEditLabelUI(newDecal))
			{
				cISC4PropManager *manager = DAT_00b43d10;
				manager->RemovePropA(newDecal->AsOccupant());
			}
			else
			{
				int rotation = DAT_00b43dd0->GetDrawContext()->rotation;
				mOrientation = (rotation == 0 || rotation == 2);
				UpdateTextDecal(position, newDecal);
				SetSelection(newDecal);
			}
			newDecal->Release();
		}
		else
		{
			mState = kStatePressed;
			SetSelection(decal);
			mSelectedDecal->AsOccupant()->GetPosition(&mDragOffset);
			mDragOffset -= position;
			if (DAT_00b43cb8)
				DAT_00b43cb8->SendAudioMessage(0xea451903, 0x2c16da45, 0, 0, 0);
		}
	}
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
