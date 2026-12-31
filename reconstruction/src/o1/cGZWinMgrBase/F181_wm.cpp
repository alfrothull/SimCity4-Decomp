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
	virtual uint32_t GZShowCursor(uint32_t show) = 0;   // 31
	virtual cIGZCursorManager *GetCursorManager() = 0;
	virtual void GetCursorScreenPosition(int32_t &x, int32_t &z) = 0;
	virtual void GetCursorRelativePosition(cIGZWin *win, int32_t &x, int32_t &z) = 0;
	virtual bool SetCursorPosition(int32_t x, int32_t z) = 0;
	virtual cIGZWin *GZGetFocus() = 0;   // 36
	virtual cIGZWin *GZSetFocus(cIGZWin *win) = 0;
	virtual cIGZKeyboard *GetKeyboard() = 0;
	virtual void GZRegisterKeyFilter(cIGZWinMessageFilter *filter) = 0;   // 39
	virtual void GZUnregisterKeyFilter(cIGZWinMessageFilter *filter) = 0;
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
struct cHashTblW { uint32_t x0; cHashNodeW **bBegin; cHashNodeW **bEnd; };
struct cHashIterW
{
	cHashNodeW *cur;
	void *table;
	cHashIterW &Next();   // 0x009DBC2D
	cHashNodeW *Advance147();   // 0x009DBB42
};
struct cHashItW
{
	cHashNodeW *cur;
	bool operator==(const cHashItW &o) const { return cur == o.cur; }
	bool operator!=(const cHashItW &o) const { return !(*this == o); }
};
struct cHashInsRetW
{
	cHashNodeW *node;
	void *table;
	bool inserted;
};
struct cWinHashW
{
	cHashInsRetW Insert(cIGZWin *const *key);   // 0x009DC543
	cHashNodeW *Find(cIGZWin *const *key);   // 0x009DB9B1
	uint32_t Erase(cIGZWin *const *key);   // 0x009DBCDB
	cHashIterW Begin();   // 0x0097C081
	uint8_t raw[0x14];
};
// (a reference to a key filter: AddRef on construction (0x004F20C0), Release on destruction)
class cFilterRefW
{
public:
	cFilterRefW(cIGZWinMessageFilter *q);   // 0x004F20C0
	~cFilterRefW()
	{
		if (p)
			p->Release();
	}
	cIGZWinMessageFilter *p;
};
struct cFilterListW
{
	struct Node
	{
		Node *next;
		Node *prev;
		cIGZWinMessageFilter *filter;
	};
	// (an iterator with a user-written copy constructor, so it is built in place when passed by value)
	struct Iter
	{
		Iter(Node *n) : node(n) {}
		Iter(const Iter &o) : node(o.node) {}
		Node *node;
	};
	Iter Begin() { return Iter(head->next); }
	Iter End() { return Iter(head); }
	Iter Erase(Iter pos);   // 0x00968C53
	void PushBack(const cFilterRefW &r);   // 0x0090DBCD
	Node *head;
};
cFilterListW::Iter __cdecl FindFilter(cFilterListW::Iter first, cFilterListW::Iter last, const cFilterRefW &value);   // 0x009D07A0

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
	virtual uint32_t GZShowCursor(uint32_t show);
	virtual bool SetCurrentMouseWin(cIGZWin *win);
	virtual cIGZWin *GZSetFocus(cIGZWin *win);
	virtual bool AddWindowToValidList(cIGZWin *win);   // 0x009DC586 (not defined in this file)
	virtual void GZRegisterKeyFilter(cIGZWinMessageFilter *filter);
	virtual void GZUnregisterKeyFilter(cIGZWinMessageFilter *filter);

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
	uint32_t nextWinId;     // +0x194
	uint8_t pad198[0x1a4 - 0x198];
	cFilterListW keyFilters;   // +0x1A4
	bool captureAnyway;      // +0x1A8
	bool hoverFallback;      // +0x1A9
};

struct cPostW
{
	uint32_t id;
	cGZMessage msg;
	cPostW &operator=(const cPostW &o);   // 0x009DB646
};

#pragma code_seg(".text$009DC3E1")
void cGZWinMgrBase::GZRegisterKeyFilter(cIGZWinMessageFilter *filter)
{
	cFilterListW::Iter it = FindFilter(keyFilters.Begin(), keyFilters.End(), cFilterRefW(filter));
	if (it.node == keyFilters.head)
	{
		cFilterRefW tmp(filter);
		keyFilters.PushBack(tmp);
	}
}

#pragma code_seg(".text$009DBBB9")
void cGZWinMgrBase::GZUnregisterKeyFilter(cIGZWinMessageFilter *filter)
{
	cFilterListW::Iter it = FindFilter(keyFilters.Begin(), keyFilters.End(), cFilterRefW(filter));
	if (it.node != keyFilters.head)
		keyFilters.Erase(it);
}

#pragma code_seg()
