// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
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

// ---- f45: cGZWinMgrBase (Mac symbol name): the window manager base class, cIGZWinMgr at +0 (vtable 0xAE4910).
// auto-reference with out-of-line members (copy 0x4E4BB0, from-pointer 0x4F20C0, assign 0x5447B0)
class cWinRefW
{
public:
	cWinRefW() : p(0) {}
	cWinRefW(cIGZWin *q);   // 0x004F20C0
	cWinRefW(const cWinRefW &o);   // 0x004E4BB0
	cWinRefW &operator=(cIGZWin *q);   // 0x005447B0
	~cWinRefW()
	{
		if (p)
			p->Release();
	}
	cIGZWin *p;
};

class cIGZWinMgrB : public cIGZUnknown
{
public:
	virtual cIGZWin *GetMainWindow() = 0;   // 3
	virtual bool SetMainWindow(cIGZWin *win) = 0;
	virtual bool GetMainWinAs(uint32_t riid, void **ppvObj) = 0;
	virtual void Plot() = 0;
	virtual bool AppendToPlotStrategy(cIGZWin *win) = 0;
	virtual bool ExecutePlotStrategy() = 0;
	virtual bool GZWinMsgPost(uint32_t a, uint32_t b, uint32_t c) = 0;   // 9
	virtual bool GZWinMsgPost_Mouse(uint32_t a, int32_t x, int32_t z, uint32_t flags) = 0;
	virtual bool GZWinMsgPost_Keyboard(uint32_t a, uint32_t b, uint32_t c) = 0;
	virtual bool SendMessageToTarget(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3) = 0;   // 12
	virtual bool SendMessageToTargetMsg(cIGZWin *win, cGZMessage &msg) = 0;
	virtual void PostMessageToTarget(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3) = 0;
	virtual void PostMessageToTargetMsg(cIGZWin *win, const cGZMessage &msg) = 0;
	virtual bool ProcessPostedMessages() = 0;   // 16
	virtual bool ProcessMouseMessage(cGZMessage &msg) = 0;
	virtual bool ProcessKeyboardMessage(cGZMessage &msg) = 0;
	virtual bool FlushInputMessageQueue() = 0;
	virtual bool AddWindowToValidList(cIGZWin *win) = 0;   // 20
	virtual bool RemoveWindowFromValidList(cIGZWin *win) = 0;
	virtual bool CleanUpWindowReferences(cIGZWin *win) = 0;
	virtual bool DestroyWindow(cIGZWin *win) = 0;
	virtual bool IsWindowValid(cIGZWin *win) = 0;   // 24
	virtual cIGZWin *GetWindowFromPoint(int32_t x, int32_t z) = 0;
	virtual bool SetCurrentMouseWin(cIGZWin *win) = 0;
	virtual void *GetCanvas() = 0;   // 27
	virtual cIGZWin *GZGetCapture() = 0;
	virtual bool GZSetCapture(cIGZWin *win) = 0;
	virtual bool GZReleaseCapture(cIGZWin *win) = 0;
	virtual bool GZShowCursor(bool show) = 0;   // 31
	virtual cIGZCursorManager *GetCursorManager() = 0;
	virtual void GetCursorScreenPosition(int32_t &x, int32_t &z) = 0;
	virtual void GetCursorRelativePosition(cIGZWin *win, int32_t &x, int32_t &z) = 0;
	virtual bool SetCursorPosition(int32_t x, int32_t z) = 0;
	virtual cIGZWin *GZGetFocus() = 0;   // 36
	virtual bool GZSetFocus(cIGZWin *win) = 0;
	virtual cIGZKeyboard *GetKeyboard() = 0;
	virtual bool GZRegisterKeyFilter(cIGZWinMessageFilter *filter) = 0;   // 39
	virtual bool GZUnregisterKeyFilter(cIGZWinMessageFilter *filter) = 0;
	virtual int32_t DoModalWin(cIGZWin *win) = 0;
	virtual bool IsModal() = 0;   // 42
	virtual int32_t GetModalNestCount() = 0;
	virtual int32_t GZMsgBox(const cIGZString &a, const cIGZString &b, uint32_t c, bool d, uint32_t e) = 0;   // 44
	virtual bool SetGZMsgBoxCMDID(uint32_t a, uint32_t b, bool c) = 0;
	virtual bool GetGZMsgBoxCMDID(uint32_t &a, uint32_t &b, bool &c) = 0;
	virtual bool DebugIsFocusGadgetVisible() = 0;   // 47
	virtual void DebugSetFocusGadgetVisible(bool v) = 0;
	virtual bool DebugIsCaptureGadgetVisible() = 0;
	virtual void DebugSetCaptureGadgetVisible(bool v) = 0;
	virtual bool DebugIsInvalidateGadgetVisible() = 0;
	virtual void DebugSetInvalidateGadgetVisible(bool v) = 0;
	virtual void DebugDumpWindowList() = 0;   // 53
	virtual bool EndModal(cIGZWin *win, uint32_t code) = 0;   // 54
	virtual bool Slot55() = 0;
	virtual bool DestroyWindowAbsolute(cIGZWin *win) = 0;   // 56
	virtual void Slot57() = 0;
	virtual void Slot58() = 0;
	virtual uint32_t IncrementBusyCount() = 0;   // 59
	virtual uint32_t DecrementBusyCount() = 0;
	virtual void Slot61() = 0;
	virtual void Slot62() = 0;
	virtual void Slot63() = 0;
};

// (a critical section as the window manager holds it: vptr, slots 1 and 2 enter and leave)
class cCritSecW
{
public:
	virtual void S0();
	virtual void Enter();
	virtual void Leave();
};

// (a pending message with its target window; the list that holds them is the game's own)
struct cMsgTargetInfoW
{
	cMsgTargetInfoW() {}
	cMsgTargetInfoW(cIGZWin *w, const cGZMessage &m);   // 0x009DB1A1
	cIGZWin *win;
	cGZMessage msg;
};
struct cMsgListW
{
	void PushBack(const cMsgTargetInfoW &info);   // 0x009DC0AB
	void *head;
};

class cGZWinMgrBase : public cIGZWinMgrB
{
public:
	virtual cIGZWin *GetMainWindow();
	virtual bool GetMainWinAs(uint32_t riid, void **ppvObj);
	virtual bool GZWinMsgPost_Mouse(uint32_t a, int32_t x, int32_t z, uint32_t flags);
	virtual bool GZWinMsgPost_Keyboard(uint32_t a, uint32_t b, uint32_t c);
	virtual bool SendMessageToTarget(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3);
	virtual bool SendMessageToTargetMsg(cIGZWin *win, cGZMessage &msg);
	virtual void PostMessageToTarget(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3);
	virtual void PostMessageToTargetMsg(cIGZWin *win, const cGZMessage &msg);
	virtual cIGZWin *GZGetCapture();
	virtual void GetCursorScreenPosition(int32_t &x, int32_t &z);
	virtual void GetCursorRelativePosition(cIGZWin *win, int32_t &x, int32_t &z);
	virtual cIGZWin *GZGetFocus();
	virtual cIGZKeyboard *GetKeyboard();
	virtual bool IsModal();
	virtual int32_t GetModalNestCount();
	virtual bool EndModal(cIGZWin *win, uint32_t code);
	virtual bool DestroyWindowAbsolute(cIGZWin *win);
	virtual void Slot57();
	virtual uint32_t IncrementBusyCount();
	virtual uint32_t DecrementBusyCount();

	uint8_t pad04[0x1c];
	cMsgListW pending;       // +0x20
	cCritSecW crit;          // +0x24 (holds its own vptr)
	uint8_t pad28[0x30 - 0x28];
	cIGZWin *capture;        // +0x30
	cIGZWin *focus;          // +0x34
	cIGZWin *modalWin;       // +0x38
	cIGZWin *mouseWin;       // +0x3C
	cIGZWin *mainWin;        // +0x40
	uint8_t pad44[0x5c - 0x44];
	uint8_t keyboard[4];     // +0x5C
	uint8_t pad60[0x168 - 0x60];
	int32_t cursorX, cursorZ;   // +0x168
	uint8_t pad170[0x17c - 0x170];
	uint32_t modalDepth;     // +0x17C
	uint8_t pad180[0x18c - 0x180];
	int32_t busyCount;       // +0x18C
};

#pragma code_seg(".text$009DAF53")
bool cGZWinMgrBase::GZWinMsgPost_Mouse(uint32_t a, int32_t x, int32_t z, uint32_t flags)
{
	return GZWinMsgPost(a, flags, (z << 16) | (x & 0xFFFF));
}

#pragma code_seg(".text$009DAF79")
bool cGZWinMgrBase::GZWinMsgPost_Keyboard(uint32_t a, uint32_t b, uint32_t c)
{
	return GZWinMsgPost(a, b, c);
}

#pragma code_seg(".text$009DAF7E")
bool cGZWinMgrBase::SendMessageToTargetMsg(cIGZWin *win, cGZMessage &msg)
{
	if (win && IsWindowValid(win))
		return win->DoMessage(msg);
	return false;
}

#pragma code_seg(".text$009DAFE0")
void cGZWinMgrBase::GetCursorRelativePosition(cIGZWin *win, int32_t &x, int32_t &z)
{
	GetCursorScreenPosition(x, z);
	win->ScreenToWindowCoordinates(x, z);
}

#pragma code_seg(".text$009DB006")
void cGZWinMgrBase::GetCursorScreenPosition(int32_t &x, int32_t &z)
{
	x = cursorX;
	z = cursorZ;
}

#pragma code_seg(".text$009DB021")
cIGZKeyboard *cGZWinMgrBase::GetKeyboard()
{
	return (cIGZKeyboard *)keyboard;
}

#pragma code_seg(".text$009DB025")
bool cGZWinMgrBase::IsModal()
{
	return modalDepth != 0;
}

#pragma code_seg(".text$009DB031")
int32_t cGZWinMgrBase::GetModalNestCount()
{
	return modalDepth;
}

#pragma code_seg(".text$009DB038")
bool cGZWinMgrBase::EndModal(cIGZWin *win, uint32_t code)
{
	return GZWinMsgPost(15, (uint32_t)win, code);
}

#pragma code_seg(".text$009DB163")
uint32_t cGZWinMgrBase::IncrementBusyCount()
{
	return ++busyCount;
}

#pragma code_seg(".text$009DB37A")
cIGZWin *cGZWinMgrBase::GetMainWindow()
{
	return mainWin;
}

#pragma code_seg(".text$009DB38E")
bool cGZWinMgrBase::SendMessageToTarget(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3)
{
	if (IsWindowValid(win))
	{
		cGZMessage m;
		m.type = type;
		m.data1 = d1;
		m.data2 = d2;
		m.data3 = d3;
		return win->DoMessage(m);
	}
	return false;
}

#pragma code_seg(".text$009DB663")
cIGZWin *cGZWinMgrBase::GZGetCapture()
{
	return capture;
}

#pragma code_seg(".text$009DB800")
cIGZWin *cGZWinMgrBase::GZGetFocus()
{
	return focus;
}

#pragma code_seg(".text$009DC24E")
void cGZWinMgrBase::PostMessageToTargetMsg(cIGZWin *win, const cGZMessage &msg)
{
	crit.Enter();
	pending.PushBack(cMsgTargetInfoW(win, msg));
	crit.Leave();
}

#pragma code_seg(".text$009DC286")
void cGZWinMgrBase::PostMessageToTarget(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3)
{
	crit.Enter();
	cMsgTargetInfoW info;
	info.win = win;
	info.msg.type = type;
	info.msg.data1 = d1;
	info.msg.data2 = d2;
	info.msg.data3 = d3;
	pending.PushBack(info);
	crit.Leave();
}

#pragma code_seg()

