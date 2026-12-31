// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
};


typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// (a buffer's drawing access: slot 4)
class cIGZBufferPixels : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;   // slot 4
};

#include <string>
#pragma warning(disable: 4716)

// ---- nsGZWinUtils (named after the Mac build): helpers that find a child
// window by ID and change one thing on it.

class cIGZWinBtnT : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual bool ToggleOn() = 0;    // slot 6
	virtual bool ToggleOff() = 0;   // slot 7
	virtual bool IsOn() = 0;     // slot 8
};

class cIGZWinSpinnerT : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0; virtual void Unused17() = 0;
	virtual void Unused18() = 0; virtual void Unused19() = 0; virtual void Unused20() = 0;
	virtual void Unused21() = 0; virtual void Unused22() = 0; virtual void Unused23() = 0;
	virtual void Unused24() = 0; virtual void Unused25() = 0; virtual void Unused26() = 0;
	virtual void Unused27() = 0; virtual void Unused28() = 0; virtual void Unused29() = 0;
	virtual void Unused30() = 0; virtual void Unused31() = 0; virtual void Unused32() = 0;
	virtual void Unused33() = 0; virtual void Unused34() = 0; virtual void Unused35() = 0;
	virtual void Unused36() = 0; virtual void Unused37() = 0; virtual void Unused38() = 0;
	virtual void Unused39() = 0; virtual void Unused40() = 0; virtual void Unused41() = 0;
	virtual void Unused42() = 0; virtual void Unused43() = 0; virtual void Unused44() = 0;
	virtual void Unused45() = 0; virtual void Unused46() = 0; virtual void Unused47() = 0;
	virtual void SetValue(int32_t value, bool notify) = 0;   // slot 48
};

class cIGZWinTextT : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void SetText(cIGZString *text) = 0;   // slot 9
};

#pragma code_seg(".text$009AFCDE")
bool __cdecl nsGZWinUtils_FindSiblingAs(cIGZWin *win, uint32_t id, uint32_t iid, void **outPtr)
{
	return win->GetParentWin()->GetChildAs(id, iid, outPtr);
}

#pragma code_seg(".text$009AFCFE")
bool __cdecl nsGZWinUtils_SetWindowVisible(cIGZWin *win, uint32_t id, bool visible, bool invalidate)
{
	cIGZWin *child = win->GetChildWindowFromIDRecursive(id);
	if (child)
	{
		if (child->GetFlag(1) != visible)
		{
			child->SetFlag(1, visible);
			if (invalidate)
				child->InvalidateSelfAndParents();
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$009AFD4F")
bool __cdecl nsGZWinUtils_GetWindowVisible(cIGZWin *win, uint32_t id)
{
	cIGZWin *child = win->GetChildWindowFromIDRecursive(id);
	if (child)
		return child->GetFlag(1);
	return false;
}

#pragma code_seg(".text$009AFD73")
bool __cdecl nsGZWinUtils_SetWindowEnabled(cIGZWin *win, uint32_t id, bool enabled)
{
	cIGZWin *child = win->GetChildWindowFromIDRecursive(id);
	if (child)
	{
		child->SetFlag(2, enabled);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009AFD9D")
bool __cdecl nsGZWinUtils_SetWindowCaption(cIGZWin *win, uint32_t id, cIGZString *caption)
{
	cIGZWin *child = win->GetChildWindowFromIDRecursive(id);
	if (child)
	{
		child->SetCaption(*caption);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009AFDC5")
bool __cdecl nsGZWinUtils_SetWindowNotificationTarget(cIGZWin *win, uint32_t id, cIGZWin *target)
{
	cIGZWin *child = win->GetChildWindowFromIDRecursive(id);
	if (child)
	{
		child->SetNotificationTarget(target);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009AFDED")
bool __cdecl nsGZWinUtils_NotificationTargetCallback(cIGZWin *parent, uint32_t id, void *object, void *context)
{
	cIGZWin *win = static_cast<cIGZWin *>(object);
	win->SetNotificationTarget(static_cast<cIGZWin *>(context));
	win->EnumChildren(0x22BA0121, nsGZWinUtils_NotificationTargetCallback, context);
	return true;
}

#pragma code_seg(".text$009AFE1C")
bool __cdecl nsGZWinUtils_SetWindowNotificationTargetRecursive(cIGZWin *win, cIGZWin *target)
{
	return win->EnumChildren(0x22BA0121, nsGZWinUtils_NotificationTargetCallback, target);
}

#pragma code_seg(".text$009AFE37")
bool __cdecl nsGZWinUtils_SetWindowNotificationTargetRecursiveByID(cIGZWin *win, uint32_t id, cIGZWin *target)
{
	cIGZWin *child = win->GetChildWindowFromIDRecursive(id);
	if (child)
	{
		child->EnumChildren(0x22BA0121, nsGZWinUtils_NotificationTargetCallback, target);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009AFE69")
bool __cdecl nsGZWinUtils_SetButtonToggleState(cIGZWin *win, uint32_t id, bool on)
{
	cIGZWinBtnT *button = 0;
	if (win->GetChildAsRecursive(id, 0x8810, reinterpret_cast<void **>(&button)))
	{
		if (on)
			button->ToggleOn();
		else
			button->ToggleOff();
		if (button)
			button->Release();
		return true;
	}
	if (button)
		button->Release();
	return false;
}

#pragma code_seg(".text$009AFEBC")
bool __cdecl nsGZWinUtils_GetButtonToggleState(cIGZWin *win, uint32_t id)
{
	cIGZWinBtnT *button = 0;
	if (win->GetChildAsRecursive(id, 0x8810, reinterpret_cast<void **>(&button)))
	{
		bool result = button->IsOn();
		if (button)
			button->Release();
		return result;
	}
	if (button)
		button->Release();
	return false;
}

#pragma code_seg(".text$009AFF08")
void __cdecl nsGZWinUtils_ExcludeButtonByRange(cIGZWin *win, uint32_t first, uint32_t count, uint32_t selected)
{
	for (uint32_t id = first; id < first + count; ++id)
		nsGZWinUtils_SetButtonToggleState(win, id, id == selected);
}

#pragma code_seg(".text$009AFF38")
bool __cdecl nsGZWinUtils_SetSpinnerValue(cIGZWin *win, uint32_t id, int32_t value)
{
	cIGZWinSpinnerT *spinner = 0;
	if (win->GetChildAsRecursive(id, 0x231A1C57, reinterpret_cast<void **>(&spinner)))
	{
		spinner->SetValue(value, false);
		if (spinner)
			spinner->Release();
		return true;
	}
	if (spinner)
		spinner->Release();
	return false;
}

#pragma code_seg(".text$009AFF88")
bool __cdecl nsGZWinUtils_SetEditText(cIGZWin *win, uint32_t id, cIGZString *text)
{
	cIGZWinTextT *edit = 0;
	if (win->GetChildAsRecursive(id, 0x612CE0C3, reinterpret_cast<void **>(&edit)))
	{
		edit->SetText(text);
		if (edit)
			edit->Release();
		return true;
	}
	if (edit)
		edit->Release();
	return false;
}

#pragma code_seg()
