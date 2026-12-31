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
#include "cIGZCOM.h"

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
	operator cIGZWin *() const { return p; }
	cIGZWin *operator->() const { return p; }
	~cWinRefW()
	{
		if (p)
			p->Release();
	}
	cIGZWin *p;
};

cIGZCOM *GZCOM();   // 0x0090DDF1

// (the message box window object: the interface sits 0xDC into it)
class cIGZMsgBoxW
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZWin *GetWin();   // slot 3
	virtual void Unused04();
	virtual bool Show(const cIGZString &a, const cIGZString &b, uint32_t c);   // slot 5
};
class cMsgBoxBaseW
{
public:
	virtual void Unused0();
	uint8_t pad[0xd8];
};
class cMsgBoxObjW : public cMsgBoxBaseW, public cIGZMsgBoxW
{
public:
	cMsgBoxObjW();   // 0x009CDBA5
	uint8_t pad2[0x118 - 0xe0];
};

class cWinHoldW
{
public:
	cWinHoldW(const cWinRefW &o);   // 0x004E4BB0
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
	virtual void ProcessPostedMessages() = 0;   // 16
	virtual bool ProcessMouseMessage(cGZMessage &msg) = 0;
	virtual bool ProcessKeyboardMessage(cGZMessage &msg) = 0;
	virtual bool FlushInputMessageQueue() = 0;
	virtual bool AddWindowToValidList(cIGZWin *win) = 0;   // 20
	virtual bool RemoveWindowFromValidList(cIGZWin *win) = 0;
	virtual void CleanUpWindowReferences(cIGZWin *win) = 0;
	virtual bool DestroyWindow(cIGZWin *win) = 0;
	virtual bool IsWindowValid(cIGZWin *win) = 0;   // 24
	virtual cIGZWin *GetWindowFromPoint(int32_t x, int32_t z) = 0;
	virtual bool SetCurrentMouseWin(cIGZWin *win) = 0;
	virtual void *GetCanvas() = 0;   // 27
	virtual cIGZWin *GZGetCapture() = 0;
	virtual bool GZSetCapture(cIGZWin *win) = 0;
	virtual bool GZReleaseCapture(cIGZWin *win) = 0;
	virtual uint32_t GZShowCursor(bool show) = 0;   // 31
	virtual cIGZCursorManager *GetCursorManager() = 0;
	virtual void GetCursorScreenPosition(int32_t &x, int32_t &z) = 0;
	virtual void GetCursorRelativePosition(cIGZWin *win, int32_t &x, int32_t &z) = 0;
	virtual bool SetCursorPosition(int32_t x, int32_t z) = 0;
	virtual cIGZWin *GZGetFocus() = 0;   // 36
	virtual cIGZWin *GZSetFocus(cIGZWin *win) = 0;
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
	virtual void Slot55() = 0;
	virtual bool DestroyWindowAbsolute(cIGZWin *win) = 0;   // 56
	virtual bool Slot57() = 0;
	virtual bool Slot58(cIGZWin *win) = 0;
	virtual uint32_t IncrementBusyCount() = 0;   // 59
	virtual uint32_t DecrementBusyCount() = 0;
	virtual bool RunKeyFilters(cGZMessage *msg) = 0;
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
	cMsgTargetInfoW()
	{
		win = 0;
		msg.type = 0;
		msg.data1 = 0;
		msg.data2 = 0;
		msg.data3 = 0;
	}
	cMsgTargetInfoW(cIGZWin *w, const cGZMessage &m);   // 0x009DB1A1
	cMsgTargetInfoW &operator=(const cMsgTargetInfoW &o);   // 0x009DB646
	cIGZWin *win;
	cGZMessage msg;
};
struct cMsgNodeW
{
	cMsgNodeW *next;
	cMsgNodeW *prev;
	cMsgTargetInfoW info;
};
struct cMsgListW
{
	void PushBack(const cMsgTargetInfoW &info);   // 0x009DC0AB
	void PopFront();   // 0x009D6185
	cMsgNodeW *head;
};

class cKeyboardW
{
public:
	virtual void K0();
	virtual void K1();
	virtual void K2();
	virtual void K3();
	virtual void K4();
	virtual void K5();
	virtual void K6();
	virtual void ProcessKeyDown(uint32_t key);   // slot 7
	virtual void ProcessKeyUp(uint32_t key);   // slot 8
};

// (the system-service base of the window manager at +4: a class with its own QueryInterface, the service slots 10 and 11 initialise and shut down, 12 ticks)
class cRZSysBaseW
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0091DD67
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick(uint32_t tick);
};

// (the tick service of the framework: slots 9 and 10 register and unregister a service)
class cIGZTickSvcW
{
public:
	virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
	virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8();
	virtual void Register(cRZSysBaseW *svc);
	virtual void Unregister(cRZSysBaseW *svc);
};
cIGZTickSvcW *GetTickSvcW();   // 0x008793EC

// (the main window and the cursor manager object, built here)
class cGZMainWinW
{
public:
	cGZMainWinW(cIGZWinMgrB *mgr, void *keyboard);   // 0x0099DA5A
	uint8_t pad[0xd8];
};
class cCursorMgrObjW
{
public:
	cCursorMgrObjW();   // 0x00892792
	uint8_t pad[0x44];
};

// (a list of windows as the manager keeps them: a circular chain with a sentinel,
// each node holds next, previous and the window)
struct cWinListW
{
	struct Node
	{
		Node *next;
		Node *prev;
		cIGZWin *win;
	};
	Node *head;
	bool Empty() const { return head->next == head; }
	cIGZWin *Front() const { return head->next->win; }
	void Clear();       // 0x0050A2A0
	void PopFront();    // 0x00427470
	void PushBack(cIGZWin *const &w);   // 0x0099D291
};
// (the set of valid windows: a hash table keyed by the window pointer)
struct cHashNodeW
{
	cHashNodeW *next;
	cIGZWin *win;
};
struct cHashIterW
{
	cHashNodeW *cur;
	void *table;
	cHashIterW &Next();   // 0x009DBC2D
};
struct cHashItW
{
	cHashNodeW *cur;
	bool operator==(const cHashItW &o) const { return cur == o.cur; }
	bool operator!=(const cHashItW &o) const { return !(*this == o); }
};
struct cWinHashW
{
	cHashNodeW *Find(cIGZWin *const *key);   // 0x009DB9B1
	uint32_t Erase(cIGZWin *const *key);   // 0x009DBCDB
	cHashIterW Begin();   // 0x0097C081
	uint8_t raw[0x14];
};
struct cFilterListW
{
	struct Node
	{
		Node *next;
		Node *prev;
		cIGZWinMessageFilter *filter;
	};
	Node *head;
};

class cGZWinMgrBase : public cIGZWinMgrB, public cRZSysBaseW
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x009DAF24
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick(uint32_t tick);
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
	virtual bool Slot57();
	virtual void ProcessPostedMessages();
	virtual bool IsWindowValid(cIGZWin *win);
	virtual bool RemoveWindowFromValidList(cIGZWin *win);
	virtual void Slot55();
	virtual bool DestroyWindow(cIGZWin *win);
	virtual bool Slot58(cIGZWin *win);
	virtual void Plot();
	virtual bool ExecutePlotStrategy();
	virtual bool RunKeyFilters(cGZMessage *msg);
	virtual uint32_t IncrementBusyCount();
	virtual uint32_t DecrementBusyCount();
	virtual bool ProcessMouseMessage(cGZMessage &msg);
	virtual bool ProcessKeyboardMessage(cGZMessage &msg);
	virtual bool GZSetCapture(cIGZWin *win);
	virtual bool GZReleaseCapture(cIGZWin *win);
	virtual void CleanUpWindowReferences(cIGZWin *win);
	virtual cIGZWin *GetWindowFromPoint(int32_t x, int32_t z);
	virtual int32_t GZMsgBox(const cIGZString &a, const cIGZString &b, uint32_t c, bool d, uint32_t e);
	virtual uint32_t GZShowCursor(bool show);
	virtual bool SetCurrentMouseWin(cIGZWin *win);
	virtual cIGZWin *GZSetFocus(cIGZWin *win);

	uint8_t pad08[0x18];
	cMsgListW pending;       // +0x20
	cCritSecW crit;          // +0x24 (holds its own vptr)
	uint8_t pad28[4];
	bool inited;             // +0x2C
	uint8_t pad2d[3];
	cWinRefW capture;        // +0x30
	cWinRefW focus;          // +0x34
	cWinRefW modalWin;       // +0x38
	cWinRefW mouseWin;       // +0x3C
	cWinRefW mainWin;        // +0x40
	cWinHashW validSet;      // +0x44
	cIGZTickSvcW *tickSvc;   // +0x58
	cKeyboardW keyboard;     // +0x5C
	uint8_t pad60[0x164 - 0x60];
	cIGZCursorManager *cursorMgr;   // +0x164
	int32_t cursorX, cursorZ;   // +0x168
	uint8_t pad170[0x178 - 0x170];
	uint32_t mouseButtons;   // +0x178
	uint32_t modalDepth;     // +0x17C
	bool plotEnabled;        // +0x180
	uint8_t pad181[3];
	cWinListW plotList;      // +0x184
	bool plotting;           // +0x188
	uint8_t pad189[3];
	int32_t busyCount;       // +0x18C
	cWinListW condemned;     // +0x190
	uint8_t pad194[0x1a4 - 0x194];
	cFilterListW keyFilters;   // +0x1A4
	bool captureAnyway;      // +0x1A8
	bool hoverFallback;      // +0x1A9
};

// (the key-message prefilter: offers a message to a window and then its parents)
#pragma code_seg(".text$009DAFA4")
static bool ProcessKeyboardMessagePrefilter(cIGZWin *win, cGZMessage *msg)
{
	if (win)
		return win->DoMessage(*msg) || ProcessKeyboardMessagePrefilter(win->GetParentWin(), msg);
	return false;
}

#pragma code_seg(".text$009DB0FD")
bool cGZWinMgrBase::DestroyWindowAbsolute(cIGZWin *win)
{
	bool valid = IsWindowValid(win);
	cIGZWin *parent = 0;
	CleanUpWindowReferences(win);
	if (valid)
		parent = win->GetParentWin();
	if (IsWindowValid(parent))
		return parent->ChildDeleteAbsolute(win);
	if (valid)
	{
		win->AddRef();
		win->Shutdown();
		win->Release();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009DB16E")
uint32_t cGZWinMgrBase::DecrementBusyCount()
{
	if (busyCount <= 0)
	{
		busyCount = 0;
		return 0;
	}
	if (--busyCount == 0)
		Slot57();
	return busyCount;
}

#pragma code_seg(".text$009DB37E")
bool cGZWinMgrBase::GetMainWinAs(uint32_t riid, void **ppvObj)
{
	cIGZWin *w = mainWin;
	if (w)
		return w->QueryInterface(riid, ppvObj);
	return false;
}

#pragma code_seg(".text$009DB553")
bool cGZWinMgrBase::ProcessKeyboardMessage(cGZMessage &msg)
{
	if (msg.type == 5)
		keyboard.ProcessKeyDown(msg.data1);
	else if (msg.type == 6)
		keyboard.ProcessKeyUp(msg.data1);
	cIGZWin *w;
	cIGZWin *f = focus;
	if (f && f->IsEnabled())
		w = focus;
	else
	{
		cIGZWin *mw = mainWin;
		if (mw && mw->IsEnabled())
			w = mainWin;
		else
			return false;
	}
	if (w)
	{
		cGZMessage m;
		m.type = 0x1a;
		m.data1 = (uint32_t)w;
		m.data2 = msg.type;
		m.data3 = (uint32_t)&msg;
		if (RunKeyFilters(&m) || ProcessKeyboardMessagePrefilter(w, &m) || w->DoMessage(msg))
			return true;
		m.type = 0x1b;
		do
		{
			if (w->DoMessage(m))
				return true;
		} while (w != modalWin && (w = w->GetParentWin()) != 0);
		if (RunKeyFilters(&m))
			return true;
	}
	return false;
}

#pragma code_seg(".text$009DB6F3")
bool cGZWinMgrBase::GZReleaseCapture(cIGZWin *win)
{
	if (win != capture)
		return false;
	GZSetCapture(0);
	GZWinMsgPost_Mouse(13, cursorX, cursorZ, mouseButtons);
	return true;
}


#pragma code_seg(".text$009DB72D")
uint32_t cGZWinMgrBase::GZShowCursor(bool show)
{
	cGraphicSystemPtr gs;
	return ((cIGZGraphicSystem *)gs)->ShowCursor(show);
}

#pragma code_seg(".text$009DB756")
bool cGZWinMgrBase::SetCurrentMouseWin(cIGZWin *win)
{
	if (mouseWin.p != win)
	{
		cWinRefW keep(win);
		cGZMessage m;
		m.type = 0;
		m.data1 = 0;
		m.data2 = 0;
		m.data3 = 0;
		if (!IsWindowValid(mouseWin))
			mouseWin = 0;
		if (!IsWindowValid(win))
			win = 0;
		cIGZWin *cur = mouseWin.p;
		if (cur)
		{
			m.type = 0x14;
			m.data1 = (uint32_t)win;
			cur->DoMessage(m);
		}
		if (win)
		{
			m.data1 = (uint32_t)mouseWin.p;
			m.type = 0x13;
			win->DoMessage(m);
		}
		mouseWin = win;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009DB804")
cIGZWin *cGZWinMgrBase::GZSetFocus(cIGZWin *win)
{
	if (win != focus.p && IsWindowValid(win))
	{
		cWinRefW keep(win);
		if (!win || win->GetFlag(0x8000))
		{
			cWinRefW old(focus);
			if (old.p)
				SendMessageToTarget(old.p, 0x10, (uint32_t)win, 0, 0);
			focus = win;
			if (focus.p)
				SendMessageToTarget(focus.p, 0x11, (uint32_t)old.p, 0, 0);
		}
	}
	return focus.p;
}

#pragma code_seg(".text$009DB04A")
int32_t cGZWinMgrBase::GZMsgBox(const cIGZString &a, const cIGZString &b, uint32_t c, bool d, uint32_t e)
{
	cIGZMsgBoxW *box = 0;
	int32_t result = -1;
	if (!GZCOM()->GetClassObject(0x593, 0x57c, (void **)&box))
	{
		box = new cMsgBoxObjW;
		box->AddRef();
	}
	if (box->Show(a, b, c))
	{
		cIGZWin *win = box->GetWin();
		if (win)
		{
			win->AddRef();
			result = DoModalWin(win);
			win->Shutdown();
			win->Release();
		}
	}
	box->Release();
	return result;
}

#pragma code_seg(".text$009DB957")
cIGZWin *cGZWinMgrBase::GetWindowFromPoint(int32_t x, int32_t z)
{
	if (mainWin)
		return mainWin->GetChildWindowFromPoint(x, z);
	return 0;
}

#pragma code_seg(".text$009DAF24")
bool cGZWinMgrBase::QueryInterface(uint32_t riid, void **ppvObj)
{
	if (riid != 0x5A4)
		return cRZSysBaseW::QueryInterface(riid, ppvObj);
	*ppvObj = this;
	AddRef();
	return true;
}

#pragma code_seg(".text$009DAF46")
bool cGZWinMgrBase::OnTick(uint32_t tick)
{
	ProcessPostedMessages();
	return true;
}

#pragma code_seg(".text$009DB1BC")
bool cGZWinMgrBase::Init()
{
	if (!inited)
	{
		inited = true;
		if (!mainWin.p)
		{
			mainWin = (cIGZWin *)new cGZMainWinW(this, &keyboard);
			mainWin->Init();
		}
		if (!tickSvc)
			tickSvc = GetTickSvcW();
		tickSvc->Register(this);
		if (!cursorMgr)
		{
			if (!GZCOM()->GetClassObject(0x4352FEF3, 0xA34C498A, (void **)&cursorMgr))
			{
				cursorMgr = (cIGZCursorManager *)new cCursorMgrObjW;
				cursorMgr->AddRef();
			}
			cursorMgr->Init();
		}
	}
	return true;
}

#pragma code_seg(".text$009DB279")
bool cGZWinMgrBase::Shutdown()
{
	if (inited)
	{
		inited = false;
		cWinRefW keepCapture(capture);
		cWinRefW keepFocus(focus);
		cWinRefW keepModal(modalWin);
		cWinRefW keepMouse(mouseWin);
		cWinRefW keepMain(mainWin);
		capture = 0;
		modalWin = 0;
		mouseWin = 0;
		if (mainWin.p)
		{
			mainWin->Shutdown();
			mainWin = 0;
		}
		if (cursorMgr)
		{
			cursorMgr->Shutdown();
			cursorMgr->Release();
			cursorMgr = 0;
		}
		focus = 0;
		tickSvc->Unregister(this);
	}
	return true;
}

#pragma code_seg(".text$009DB9E3")
void cGZWinMgrBase::Plot()
{
	if (plotEnabled)
	{
		plotList.Clear();
		plotting = true;
		if (AppendToPlotStrategy(mainWin))
			ExecutePlotStrategy();
		plotting = false;
	}
}

#pragma code_seg(".text$009DBA20")
bool cGZWinMgrBase::RunKeyFilters(cGZMessage *msg)
{
	cFilterListW::Node *end = keyFilters.head;
	for (cFilterListW::Node *n = end->next; n != end; n = n->next)
	{
		if (n->filter->DoMessage(0, *msg))
			return true;
	}
	return false;
}

#pragma code_seg(".text$009DBA4F")
extern int g_condemnedGuardW;   // 0x00BAC138
extern int g_postedCountW;   // 0x00BAC13C

bool cGZWinMgrBase::Slot57()
{
	if (g_condemnedGuardW <= 0)
	{
		g_condemnedGuardW++;
		if (busyCount <= 0)
		{
			cWinListW::Node **pHead = &condemned.head;
			for (cWinListW::Node *n = (*pHead)->next; n != *pHead; n = n->next)
				DestroyWindowAbsolute(n->win);
			condemned.Clear();
		}
		g_condemnedGuardW--;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009DBAA4")
bool cGZWinMgrBase::Slot58(cIGZWin *win)
{
	cWinListW::Node *end = condemned.head;
	for (cWinListW::Node *n = end->next; n != end; n = n->next)
	{
		cIGZWin *c = n->win;
		for (cIGZWin *w = win; w; w = w->GetParentWin())
		{
			if (w == c)
				return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009DBD68")
bool cGZWinMgrBase::ExecutePlotStrategy()
{
	bool r = false;
	if (plotting)
	{
		while (!plotList.Empty())
		{
			cIGZWin *w = plotList.Front();
			plotList.PopFront();
			w->Plot();
		}
		r = true;
	}
	return r;
}

#pragma code_seg(".text$009DC451")
bool cGZWinMgrBase::RemoveWindowFromValidList(cIGZWin *win)
{
	cHashItW it = { validSet.Find(&win) };
	cHashItW none = { 0 };
	if (it != none)
	{
		validSet.Erase(&win);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009DC47B")
void cGZWinMgrBase::Slot55()
{
	for (cHashIterW it = validSet.Begin(); it.cur; it.Next())
		it.cur->win->InvalidateSelf();
}

#pragma code_seg(".text$009DC4AC")
bool cGZWinMgrBase::DestroyWindow(cIGZWin *win)
{
	if (busyCount > 0)
	{
		if (!Slot58(win))
			condemned.PushBack(win);
		return true;
	}
	return DestroyWindowAbsolute(win);
}

#pragma code_seg()
