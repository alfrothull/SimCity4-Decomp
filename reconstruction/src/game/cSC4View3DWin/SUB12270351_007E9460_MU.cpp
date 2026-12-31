// cSC4View3DWin_007E9460::GZOnMouseMove: passes the mouse move to the view input controls and scrolls the view at the window edges
#include <stdlib.h>
#include <vector>
#include "gzcom.h"
#pragma intrinsic(abs)
#include "cRZAutoRefCount.h"
#include "cISC4City.h"
#include "cISC4TutorialSystem.h"
#define SLOT_(n) virtual void vfn_##n();
#define SLOT_007E9460(n) SLOT_(n)
#define SLOT4_007E9460(n) SLOT_007E9460(n##0) SLOT_007E9460(n##4) SLOT_007E9460(n##8) SLOT_007E9460(n##c)

// as cRZAutoRefCount.h, with a copy constructor that adds a reference (the loops copy an element)

class cIViewInputControl_007E9460 : public cIGZUnknown
{
public:
	SLOT_007E9460(0x0c) SLOT4_007E9460(0x1) SLOT_007E9460(0x20) SLOT_007E9460(0x24) SLOT_007E9460(0x28)
	virtual bool vfn_0x2c();
	SLOT4_007E9460(0x3) SLOT4_007E9460(0x4)
	virtual bool OnMouseMove(int32_t x, int32_t z, uint32_t flags);              // +0x50
	SLOT_007E9460(0x54) SLOT_007E9460(0x58) SLOT_007E9460(0x5c) SLOT_007E9460(0x60)
	virtual bool ShouldScroll();                                                 // +0x64, the name is a guess
};

extern cISC4City *gCity_007E9460;                                                             // 0x00B43CEC

struct tGameSettings_007E9460
{
	char pad_0x00[0xf09];
	bool edgeScrolling;                // +0xf09
};
extern tGameSettings_007E9460 *gGameSettings_007E9460;                                                 // 0x00B43CD8

class cEdgeScrollHost_007E9460                                                                // neutral name, the class is not known
{
public:
	SLOT4_007E9460(0x0) SLOT4_007E9460(0x1) SLOT4_007E9460(0x2)
	virtual bool vfn_0x30();
};
extern cEdgeScrollHost_007E9460 *gEdgeScrollHost_007E9460;                                                            // 0x00B43C9C

class cISC4View3DWin_007E9460
{
public:
	SLOT4_007E9460(0x0) SLOT4_007E9460(0x1) SLOT4_007E9460(0x2) SLOT4_007E9460(0x3) SLOT4_007E9460(0x4) SLOT4_007E9460(0x5)
	virtual cIViewInputControl_007E9460 *GetCurrentViewInputControl_007E9460();                    // +0x60

	uint32_t pad_0x04[2];
};

class cGZWin
{
public:
	SLOT4_007E9460(0x0) SLOT4_007E9460(0x1) SLOT4_007E9460(0x2) SLOT4_007E9460(0x3) SLOT4_007E9460(0x4) SLOT4_007E9460(0x5) SLOT4_007E9460(0x6) SLOT4_007E9460(0x7)
	SLOT4_007E9460(0x8) SLOT4_007E9460(0x9) SLOT_007E9460(0xa0)
	virtual int32_t GetW();                                                      // +0xa4
	virtual int32_t GetH();                                                      // +0xa8
	SLOT_007E9460(0xac) SLOT4_007E9460(0xb) SLOT4_007E9460(0xc) SLOT4_007E9460(0xd) SLOT4_007E9460(0xe) SLOT4_007E9460(0xf)
	SLOT4_007E9460(0x10) SLOT4_007E9460(0x11) SLOT4_007E9460(0x12) SLOT4_007E9460(0x13) SLOT4_007E9460(0x14) SLOT4_007E9460(0x15) SLOT4_007E9460(0x16) SLOT4_007E9460(0x17)
	SLOT4_007E9460(0x18) SLOT4_007E9460(0x19) SLOT4_007E9460(0x1a) SLOT4_007E9460(0x1b) SLOT4_007E9460(0x1c) SLOT4_007E9460(0x1d) SLOT4_007E9460(0x1e) SLOT4_007E9460(0x1f)
	SLOT4_007E9460(0x20) SLOT4_007E9460(0x21) SLOT_007E9460(0x220) SLOT_007E9460(0x224)
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);            // +0x228

	char pad_0x04[0x110 - 4];
	uint32_t mouseFlags;               // +0x110
};

class cSC4View3DWin_007E9460 : public cISC4View3DWin_007E9460, public cGZWin
{
public:
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	void SetCursorPosition_007E9460(int32_t x, int32_t z);                                // 0x007E9090
	void RecalcScrollVelocity_007E9460();                                                 // 0x007E6C60

	char pad_0x120[0x134 - 0x120];
	std::vector<cRZAutoRefCount<cIViewInputControl_007E9460> > persistentControls; // +0x134
	std::vector<cRZAutoRefCount<cIViewInputControl_007E9460> > controls;           // +0x140
	char pad_0x14c[0x350 - 0x14c];
	int32_t edgeScrollX, edgeScrollZ;      // +0x350
	int32_t mouseDownX, mouseDownZ;        // +0x358
	bool mouseMoved;                       // +0x360
};

#pragma code_seg(".text$007E9460")
bool cSC4View3DWin_007E9460::GZOnMouseMove(int32_t x, int32_t z, uint32_t flags)
{
	mouseFlags = flags;
	bool allowScrolling = true;
	if (gCity_007E9460)
	{
		cISC4TutorialSystem *tutorial = gCity_007E9460->GetTutorialSystem();
		if (tutorial && tutorial->IsTutorial())
		{
			if (!tutorial->FilterLeftMouseClick(x, z, 0))
				return true;
			allowScrolling = tutorial->IsEdgeScrollingAllowed();
		}
	}
	if (abs(mouseDownX - x) > 3 || abs(mouseDownZ - z) > 3)
		mouseMoved = true;
	SetCursorPosition_007E9460(x, z);

	for (int i = (int)controls.size() - 1; i >= 0 && i < controls.size(); --i)
	{
		cRZAutoRefCount<cIViewInputControl_007E9460> control(controls[i]);
		control->OnMouseMove(x, z, flags);
	}
	for (int i = (int)persistentControls.size() - 1; i >= 0 && i < persistentControls.size(); --i)
	{
		cRZAutoRefCount<cIViewInputControl_007E9460> control(persistentControls[i]);
		if (control->OnMouseMove(x, z, flags))
			break;
	}

	cIViewInputControl_007E9460 *current = GetCurrentViewInputControl_007E9460();
	if (allowScrolling && gGameSettings_007E9460->edgeScrolling)
	{
		if ((!current || !current->vfn_0x2c()) && (gEdgeScrollHost_007E9460->vfn_0x30() || (current && current->ShouldScroll())))
		{
			if (x <= 1)
				edgeScrollX = -1;
			else
				edgeScrollX = x >= GetW() - 1 ? 1 : 0;
			if (z <= 1)
				edgeScrollZ = -1;
			else
				edgeScrollZ = z >= GetH() - 1 ? 1 : 0;
			RecalcScrollVelocity_007E9460();
		}
		else if (!gEdgeScrollHost_007E9460->vfn_0x30() && (edgeScrollX != 0 || edgeScrollZ != 0))
		{
			edgeScrollX = 0;
			edgeScrollZ = 0;
			RecalcScrollVelocity_007E9460();
		}
	}
	else
	{
		edgeScrollX = 0;
		edgeScrollZ = 0;
		RecalcScrollVelocity_007E9460();
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
