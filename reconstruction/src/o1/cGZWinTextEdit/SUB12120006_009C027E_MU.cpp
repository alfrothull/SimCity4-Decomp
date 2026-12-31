// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include <vector>
#include <new>
#include "cIGZString.h"
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZUnknown.h"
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
#include "cRZTimer.h"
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

class cIGZScheduler_009C027E;
typedef void (__cdecl *TimerFunc)(void *arg);
class cRZCallbackTimer_009C027E
{
public:
	cRZCallbackTimer_009C027E();   // 0x00932C23
	virtual ~cRZCallbackTimer_009C027E();
	virtual bool SetPeriod_009C027E(uint32_t period);
	virtual bool GetPeriod_009C027E(uint32_t *out);
	virtual bool SetInterval_009C027E(uint32_t interval);
	virtual bool GetInterval_009C027E(uint32_t *out);
	virtual bool StartPeriodic(uint32_t interval, cIGZUnknown *userObj);
	virtual bool StartOneShot_009C027E(uint32_t delay, cIGZUnknown *userObj);
	virtual bool Stop_009C027E();
	virtual bool IsRunning_009C027E();
	virtual bool SetCallback_009C027E(TimerFunc func, void *arg);
	virtual bool SetCallback2_009C027E(TimerFunc func, void *arg);
	virtual bool SetEnabled_009C027E(bool enable);
	virtual bool Unused12();
private:
	bool enabled;
	TimerFunc func;
	void *arg;
	uint32_t period;
	uint32_t interval;
	bool running;
	bool oneShot;
	uint32_t handle;
	cIGZScheduler_009C027E *scheduler;
	cIGZUnknown *userObj;
};


struct cTEColor_009C027E
{
	cTEColor_009C027E() : value(0xFF000000) {}   // 0x008FE5AC
	uint32_t value;
};

struct cTEPtrVec_009C027E
{
	cTEPtrVec_009C027E() : start(0), finish(0), endOfStorage_009C027E(0) {}
	uint32_t *start, *finish, *endOfStorage_009C027E;
};

// (std::string's layout in this build: three pointers; calls bound by address)
struct cTEStr_009C027E
{
	void erase(uint32_t pos, uint32_t n);   // 0x004425C0
	cTEStr_009C027E &insert(uint32_t pos, const cTEStr_009C027E *s);   // 0x0044D330
	cTEStr_009C027E &assign(const char *first, const char *last);   // 0x0044D3A0
	void push_back(char c);   // 0x00417A70
	bool empty() const { return start == finish; }
	uint32_t size() const { return finish - start; }
	char *start, *finish, *endOfStorage_009C027E;
};
struct cTEVBase_009C027E { virtual void v0_009C027E(); };
void __cdecl RZSTLFree_009C027E(void *p);   // 0x0090CF63
// (a temporary string whose destructor is inline and leaves its vptr alone)
struct cTETmpStr_009C027E
{
	void *vptr;
	cTETmpStr_009C027E(char c, uint32_t count);   // 0x004D7ED0
	~cTETmpStr_009C027E() { if (start) RZSTLFree_009C027E(start); }
	char *start, *finish, *endOfStorage_009C027E;
	uint32_t refCount;
};
class cMsgStr_009C027E : public cTEVBase_009C027E, public cTEStr_009C027E
{
public:
	cMsgStr_009C027E();   // 0x00578390 (a cRZString)
	~cMsgStr_009C027E();   // 0x00414250
	cMsgStr_009C027E &operator=(const cTETmpStr_009C027E &src);   // 0x00424380
	uint32_t refCount;
};
class cIGZKbdX_009C027E
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsKeyDown_009C027E(uint32_t vk);   // 3
};
bool __cdecl RZIsLeadByte_009C027E(uint8_t ch, int32_t mode);   // 0x009108B4
uint32_t __cdecl RZFollowByteCount_009C027E(char ch, int32_t mode);   // 0x009108ED
struct cTESel_009C027E { uint32_t v[5]; };

// one undo/redo record (0x3C bytes)
struct cTEElem_009C027E
{
	cTEElem_009C027E();   // 0x009BE9CE
	cTEElem_009C027E(const cTEElem_009C027E &other);   // 0x009BF530
	cTEElem_009C027E &operator=(const cTEElem_009C027E &other);   // 0x009BFF03
	bool hasErase;       // +0
	int32_t erasePos;    // +4
	int32_t eraseLen;    // +8
	bool hasInsert;      // +0xC
	int32_t insertPos;   // +0x10
	cMsgStr_009C027E insertText;  // +0x14
	cTESel_009C027E sel;          // +0x28
	cTEElem_009C027E *Dtor(int flags);   // 0x009BE9AF
};

struct cTETag_009C027E {};
cTEElem_009C027E * __cdecl TECopyPtrs_009C027E(cTEElem_009C027E *first, cTEElem_009C027E *last, cTEElem_009C027E *result, const cTETag_009C027E &tag, int *dist);   // 0x009C017D
cTEElem_009C027E * __cdecl TECopy_009C027E(cTEElem_009C027E *first, cTEElem_009C027E *last, cTEElem_009C027E *result, const cTETag_009C027E &tag);   // 0x009C04AE
void __cdecl TEDestroyRange_009C027E(cTEElem_009C027E *first, cTEElem_009C027E *last);   // 0x009BF518

struct cTEVec_009C027E
{
	cTEVec_009C027E() : start(0), finish(0), endOfStorage_009C027E(0) {}
	void push_back(const cTEElem_009C027E &x);   // 0x009C0145
	cTEElem_009C027E *erase(cTEElem_009C027E *first, cTEElem_009C027E *last);   // 0x009C04CB
	void InsertOverflow_009C027E(cTEElem_009C027E *pos, const cTEElem_009C027E &x, const cTETag_009C027E &tag, uint32_t n, bool atEnd);   // 0x009BFE4B
	uint32_t size() const { return finish - start; }
	bool empty() const { return start == finish; }
	cTEElem_009C027E &back() { return *(finish - 1); }
	void pop_back() { --finish; finish->Dtor(0); }
	cTEElem_009C027E *begin() { return start; }
	cTEElem_009C027E *end() { return finish; }
	cTEElem_009C027E *start, *finish, *endOfStorage_009C027E;
};

class cIGZWinTextEditY_009C027E
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void if03_009C027E() = 0;
	virtual void if04_009C027E() = 0;
	virtual void if05_009C027E() = 0;
	virtual void if06_009C027E() = 0;
	virtual void if07_009C027E() = 0;
	virtual void if08_009C027E() = 0;
	virtual void if09_009C027E() = 0;
	virtual void if10_009C027E() = 0;
	virtual void if11_009C027E() = 0;
	virtual void if12_009C027E() = 0;
	virtual void if13_009C027E() = 0;
	virtual void if14_009C027E() = 0;
	virtual void if15_009C027E() = 0;
	virtual void if16_009C027E() = 0;
	virtual void if17_009C027E() = 0;
	virtual void if18_009C027E() = 0;
	virtual void if19_009C027E() = 0;
	virtual void if20_009C027E() = 0;
	virtual void if21_009C027E() = 0;
	virtual void if22_009C027E() = 0;
	virtual void if23_009C027E() = 0;
	virtual void if24_009C027E() = 0;
	virtual void if25_009C027E() = 0;
	virtual void if26_009C027E() = 0;
	virtual void if27_009C027E() = 0;
	virtual void if28_009C027E() = 0;
	virtual void if29_009C027E() = 0;
	virtual void if30_009C027E() = 0;
	virtual void if31_009C027E() = 0;
	virtual void if32_009C027E() = 0;
	virtual void if33_009C027E() = 0;
	virtual void if34_009C027E() = 0;
	virtual void if35_009C027E() = 0;
	virtual void if36_009C027E() = 0;
	virtual void if37_009C027E() = 0;
	virtual void if38_009C027E() = 0;
	virtual void if39_009C027E() = 0;
	virtual void if40_009C027E() = 0;
	virtual void if41_009C027E() = 0;
	virtual void if42_009C027E() = 0;
	virtual void if43_009C027E() = 0;
	virtual void if44_009C027E() = 0;
	virtual void if45_009C027E() = 0;
	virtual void if46_009C027E() = 0;
	virtual void if47_009C027E() = 0;
	virtual void if48_009C027E() = 0;
	virtual void if49_009C027E() = 0;
	virtual void if50_009C027E() = 0;
	virtual void if51_009C027E() = 0;
	virtual void if52_009C027E() = 0;
	virtual void if53_009C027E() = 0;
	virtual void if54_009C027E() = 0;
	virtual void if55_009C027E() = 0;
	virtual void if56_009C027E() = 0;
	virtual void if57_009C027E() = 0;
	virtual void if58_009C027E() = 0;
	virtual void if59_009C027E() = 0;
	virtual void if60_009C027E() = 0;
	virtual void if61_009C027E() = 0;
	virtual void if62_009C027E() = 0;
	virtual void if63_009C027E() = 0;
	virtual void if64_009C027E() = 0;
	virtual void if65_009C027E() = 0;
	virtual void if66_009C027E() = 0;
	virtual void if67_009C027E() = 0;
	virtual void if68_009C027E() = 0;
	virtual void if69_009C027E() = 0;
	virtual void if70_009C027E() = 0;
	virtual void if71_009C027E() = 0;
	virtual void if72_009C027E() = 0;
	virtual void if73_009C027E() = 0;
	virtual void if74_009C027E() = 0;
	virtual void if75_009C027E() = 0;
	virtual void if76_009C027E() = 0;
	virtual void if77_009C027E() = 0;
	virtual void if78_009C027E() = 0;
	virtual void if79_009C027E() = 0;
	virtual void if80_009C027E() = 0;
	virtual void if81_009C027E() = 0;
	virtual void if82_009C027E() = 0;
	virtual bool Undo() = 0;
	virtual bool Redo() = 0;
	virtual void if85_009C027E() = 0;
	virtual void if86_009C027E() = 0;
	virtual void if87_009C027E() = 0;
	virtual void if88_009C027E() = 0;
	virtual void if89_009C027E() = 0;
};

class cGZWinTextEdit_009C027E : public cGZWin, public cIGZWinTextEditY_009C027E
{
public:
	cGZWinTextEdit_009C027E(uint32_t id);   // 0x009C01AF
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual void ShowWindow();
	virtual cIGZString *GetCaption() const;
	virtual cIGZString &SetCaption(cIGZString const &text);
	virtual bool GZPaint();
	virtual bool SetFillColor(cRZColor color);
	virtual void SetFillColor(uint32_t color);
	virtual bool GZOnCharacter(uint8_t character);
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnSetFocus(cIGZWin *lostFocus);
	virtual bool GZOnKillFocus(cIGZWin *gainedFocus);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseDownR(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseWheel(int32_t x, int32_t z, uint32_t flags, int32_t delta);
	virtual ~cGZWinTextEdit_009C027E();
	virtual void if03_009C027E();
	virtual void if04_009C027E();
	virtual void if05_009C027E();
	virtual void if06_009C027E();
	virtual void if07_009C027E();
	virtual void if08_009C027E();
	virtual void if09_009C027E();
	virtual void if10_009C027E();
	virtual void if11_009C027E();
	virtual void if12_009C027E();
	virtual void if13_009C027E();
	virtual void if14_009C027E();
	virtual void if15_009C027E();
	virtual void if16_009C027E();
	virtual void if17_009C027E();
	virtual void if18_009C027E();
	virtual void if19_009C027E();
	virtual void if20_009C027E();
	virtual void if21_009C027E();
	virtual void if22_009C027E();
	virtual void if23_009C027E();
	virtual void if24_009C027E();
	virtual void if25_009C027E();
	virtual void if26_009C027E();
	virtual void if27_009C027E();
	virtual void if28_009C027E();
	virtual void if29_009C027E();
	virtual void if30_009C027E();
	virtual void if31_009C027E();
	virtual void if32_009C027E();
	virtual void if33_009C027E();
	virtual void if34_009C027E();
	virtual void if35_009C027E();
	virtual void if36_009C027E();
	virtual void if37_009C027E();
	virtual void if38_009C027E();
	virtual void if39_009C027E();
	virtual void if40_009C027E();
	virtual void if41_009C027E();
	virtual void if42_009C027E();
	virtual void if43_009C027E();
	virtual void if44_009C027E();
	virtual void if45_009C027E();
	virtual void if46_009C027E();
	virtual void if47_009C027E();
	virtual void if48_009C027E();
	virtual void if49_009C027E();
	virtual void if50_009C027E();
	virtual void if51_009C027E();
	virtual void if52_009C027E();
	virtual void if53_009C027E();
	virtual void if54_009C027E();
	virtual void if55_009C027E();
	virtual void if56_009C027E();
	virtual void if57_009C027E();
	virtual void if58_009C027E();
	virtual void if59_009C027E();
	virtual void if60_009C027E();
	virtual void if61_009C027E();
	virtual void if62_009C027E();
	virtual void if63_009C027E();
	virtual void if64_009C027E();
	virtual void if65_009C027E();
	virtual void if66_009C027E();
	virtual void if67_009C027E();
	virtual void if68_009C027E();
	virtual void if69_009C027E();
	virtual void if70_009C027E();
	virtual void if71_009C027E();
	virtual void if72_009C027E();
	virtual void if73_009C027E();
	virtual void if74_009C027E();
	virtual void if75_009C027E();
	virtual void if76_009C027E();
	virtual void if77_009C027E();
	virtual void if78_009C027E();
	virtual void if79_009C027E();
	virtual void if80_009C027E();
	virtual void if81_009C027E();
	virtual void if82_009C027E();
	virtual bool Undo();
	virtual bool Redo();
	virtual void if85_009C027E();
	virtual void if86_009C027E();
	virtual void if87_009C027E();
	virtual void if88_009C027E();
	virtual void if89_009C027E();
	bool AddUndoInsertion_009C027E(const cTESel_009C027E *sel, uint32_t pos, uint32_t unused, uint32_t len, const char *text, uint32_t textLen);   // 0x009C068D
	bool AddUndoDeletion_009C027E(const cTESel_009C027E *sel, uint32_t pos, const char *text, uint32_t len);   // 0x009C075F
	bool InsertText_009C027E(const cMsgStr_009C027E *text);   // 0x009C07E1
	void Fn9BF98B_009C027E();   // 0x009BF98B
	void Fn9BE302_009C027E();   // 0x009BE302
	virtual bool InitializeMemberVariables_009C027E(uint32_t id);   // 151
	virtual bool ScrollLeft_009C027E();   // 152
	virtual bool ScrollRight_009C027E();   // 153
	virtual void IncrementInsertionPositionByComposedCharacter_009C027E(int32_t delta);   // 154
	virtual bool KidCheck_009C027E(uint32_t idx);   // 155
protected:
	cMsgStr_009C027E text;                   // +0xDC
	cRZString textB;                // +0xF0
	uint8_t pad104[4];              // +0x104
	std::vector<uint32_t> lines;                // +0x108
	cTESel_009C027E sel;                     // +0x114
	uint32_t editFlags;             // +0x128
	int32_t mode;                   // +0x12C
	cMsgStr_009C027E textC;                  // +0x130
	cRZString textD;                // +0x144
	uint8_t pad158[0x184 - 0x158];
	uint32_t maxUndo;               // +0x184
	cTEVec_009C027E undoList;                // +0x188
	cTEVec_009C027E redoList;                // +0x194
	uint32_t m1a0;                  // +0x1A0
	uint8_t pad1a4[4];
	cTEColor_009C027E colors[9];             // +0x1A8
	uint8_t pad1cc[0x208 - 0x1cc];
	cRZTimer spinTimer;           // +0x208
	uint8_t pad220[0x22c - 0x220];
	cRZCallbackTimer_009C027E timerA;        // +0x22C
	cRZCallbackTimer_009C027E timerB;        // +0x254
};

#pragma code_seg(".text$009C027E")
bool cGZWinTextEdit_009C027E::Undo()
{
	if ((editFlags & 0x100) && !undoList.empty())
	{
		cTEElem_009C027E *last = &undoList.back();
		cTEElem_009C027E inv;
		if (last->hasInsert)
		{
			inv.erasePos = last->insertPos;
			inv.eraseLen = last->insertText.size();
			inv.hasErase = true;
		}
		if (last->hasErase)
		{
			uint32_t pos = last->erasePos;
			const char *p = text.start + pos;
			inv.insertPos = pos;
			const char *q = p + last->eraseLen;
			inv.hasInsert = true;
			inv.insertText.assign(p, q);
		}
		inv.sel = sel;
		redoList.push_back(inv);
		if (last->hasErase)
			text.erase(last->erasePos, last->eraseLen);
		if (last->hasInsert)
			text.insert(last->insertPos, (cTEStr_009C027E *)&last->insertText);
		sel = last->sel;
		undoList.pop_back();
		Fn9BF98B_009C027E();
		Fn9BE302_009C027E();
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C0396")
bool cGZWinTextEdit_009C027E::Redo()
{
	if ((editFlags & 0x100) && !redoList.empty())
	{
		cTEElem_009C027E *last = &redoList.back();
		cTEElem_009C027E inv;
		if (last->hasInsert)
		{
			inv.erasePos = last->insertPos;
			inv.eraseLen = last->insertText.size();
			inv.hasErase = true;
		}
		if (last->hasErase)
		{
			uint32_t pos = last->erasePos;
			const char *p = text.start + pos;
			inv.insertPos = pos;
			const char *q = p + last->eraseLen;
			inv.hasInsert = true;
			inv.insertText.assign(p, q);
		}
		inv.sel = sel;
		undoList.push_back(inv);
		if (last->hasErase)
			text.erase(last->erasePos, last->eraseLen);
		if (last->hasInsert)
			text.insert(last->insertPos, (cTEStr_009C027E *)&last->insertText);
		sel = last->sel;
		redoList.pop_back();
		Fn9BF98B_009C027E();
		Fn9BE302_009C027E();
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}


#pragma code_seg()
// submitted: noratheexplora; model claude
