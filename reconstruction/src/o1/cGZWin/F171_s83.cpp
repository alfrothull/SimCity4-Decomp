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

// 0x0099D40B: routes a mouse message (data1/data2 = x/y) to the
// topmost enabled child under the point, else handles it here.
#pragma code_seg(".text$0099D40B")
bool cGZWin::ProcessCursorMessage(cGZMessage &msg)
{
	uint32_t type = msg.type;
	cGZWinChildList *list = childList;
	list->lockCount++;
	ChildIterator end = list->children.end();
	for (ChildIterator it = list->children.begin(); it != end; ++it)
	{
		cIGZWin *child = *it;
		if (child->IsVisible() && !child->GetFlag(0x200000)
			&& child->IsPointInWindowScreenCoordinates(msg.data1, msg.data2)
			&& (type == 0xd || child->IsEnabled()))
		{
			UnlockChildren(list);
			return child->ProcessCursorMessage(msg);
		}
	}
	UnlockChildren(list);
	if (GetFlag(0x200000) || !IsVisible())
		return false;
	if (IsEnabled())
	{
		if (type == 7 || type == 8 || type == 9)
		{
			PullToFront();
			SetFocusSelf();
		}
		ScreenToWindowCoordinates((int32_t &)msg.data1, (int32_t &)msg.data2);
		if (type == 0xd)
			UpdateCursor();
	}
	else
	{
		if (type != 0xd)
			return false;
		ScreenToWindowCoordinates((int32_t &)msg.data1, (int32_t &)msg.data2);
	}
	winMgr->SetCurrentMouseWin(this);
	return DoMessage(msg);
}
#pragma code_seg()
