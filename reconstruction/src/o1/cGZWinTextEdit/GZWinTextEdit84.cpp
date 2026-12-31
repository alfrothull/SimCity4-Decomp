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

class cIGZScheduler;
typedef void (__cdecl *TimerFunc)(void *arg);
class cRZCallbackTimer
{
public:
	cRZCallbackTimer();   // 0x00932C23
	virtual ~cRZCallbackTimer();
	virtual bool SetPeriod(uint32_t period);
	virtual bool GetPeriod(uint32_t *out);
	virtual bool SetInterval(uint32_t interval);
	virtual bool GetInterval(uint32_t *out);
	virtual bool StartPeriodic(uint32_t interval, cIGZUnknown *userObj);
	virtual bool StartOneShot(uint32_t delay, cIGZUnknown *userObj);
	virtual bool Stop();
	virtual bool IsRunning();
	virtual bool SetCallback(TimerFunc func, void *arg);
	virtual bool SetCallback2(TimerFunc func, void *arg);
	virtual bool SetEnabled(bool enable);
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
	cIGZScheduler *scheduler;
	cIGZUnknown *userObj;
};


struct cTEColor
{
	cTEColor() : value(0xFF000000) {}   // 0x008FE5AC
	uint32_t value;
};

struct cTEPtrVec
{
	cTEPtrVec() : start(0), finish(0), endOfStorage(0) {}
	uint32_t *start, *finish, *endOfStorage;
};

// (std::string's layout in this build: three pointers; calls bound by address)
struct cTEStr
{
	void erase(uint32_t pos, uint32_t n);   // 0x004425C0
	cTEStr &insert(uint32_t pos, const cTEStr *s);   // 0x0044D330
	cTEStr &assign(const char *first, const char *last);   // 0x0044D3A0
	void push_back(char c);   // 0x00417A70
	bool empty() const { return start == finish; }
	uint32_t size() const { return finish - start; }
	char *start, *finish, *endOfStorage;
};
struct cTEVBase { virtual void v0(); };
void __cdecl RZSTLFree(void *p);   // 0x0090CF63
// (a temporary string whose destructor is inline and leaves its vptr alone)
struct cTETmpStr
{
	void *vptr;
	cTETmpStr(char c, uint32_t count);   // 0x004D7ED0
	~cTETmpStr() { if (start) RZSTLFree(start); }
	char *start, *finish, *endOfStorage;
	uint32_t refCount;
};
class cMsgStr : public cTEVBase, public cTEStr
{
public:
	cMsgStr();   // 0x00578390 (a cRZString)
	~cMsgStr();   // 0x00414250
	cMsgStr &operator=(const cTETmpStr &src);   // 0x00424380
	uint32_t refCount;
};
class cIGZKbdX
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsKeyDown(uint32_t vk);   // 3
};
bool __cdecl RZIsLeadByte(uint8_t ch, int32_t mode);   // 0x009108B4
uint32_t __cdecl RZFollowByteCount(char ch, int32_t mode);   // 0x009108ED
struct cTESel { uint32_t v[5]; };

// one undo/redo record (0x3C bytes)
struct cTEElem
{
	cTEElem();   // 0x009BE9CE
	cTEElem(const cTEElem &other);   // 0x009BF530
	cTEElem &operator=(const cTEElem &other);   // 0x009BFF03
	bool hasErase;       // +0
	int32_t erasePos;    // +4
	int32_t eraseLen;    // +8
	bool hasInsert;      // +0xC
	int32_t insertPos;   // +0x10
	cMsgStr insertText;  // +0x14
	cTESel sel;          // +0x28
	cTEElem *Dtor(int flags);   // 0x009BE9AF
};

struct cTETag {};
cTEElem * __cdecl TECopyPtrs(cTEElem *first, cTEElem *last, cTEElem *result, const cTETag &tag, int *dist);   // 0x009C017D
cTEElem * __cdecl TECopy(cTEElem *first, cTEElem *last, cTEElem *result, const cTETag &tag);   // 0x009C04AE
void __cdecl TEDestroyRange(cTEElem *first, cTEElem *last);   // 0x009BF518

struct cTEVec
{
	cTEVec() : start(0), finish(0), endOfStorage(0) {}
	void push_back(const cTEElem &x);   // 0x009C0145
	cTEElem *erase(cTEElem *first, cTEElem *last);   // 0x009C04CB
	void InsertOverflow(cTEElem *pos, const cTEElem &x, const cTETag &tag, uint32_t n, bool atEnd);   // 0x009BFE4B
	uint32_t size() const { return finish - start; }
	uint32_t sizeV() { return *(cTEElem * volatile *)&finish - *(cTEElem * volatile *)&start; }
	cTEElem *beginV() { return *(cTEElem * volatile *)&start; }
	bool empty() const { return start == finish; }
	cTEElem &back() { return *(finish - 1); }
	cTEElem *begin() { return start; }
	cTEElem *end() { return finish; }
	cTEElem *start, *finish, *endOfStorage;
};

class cIGZWinTextEditY
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void if03() = 0;
	virtual void if04() = 0;
	virtual void if05() = 0;
	virtual void if06() = 0;
	virtual void if07() = 0;
	virtual void if08() = 0;
	virtual void if09() = 0;
	virtual void if10() = 0;
	virtual void if11() = 0;
	virtual void if12() = 0;
	virtual void if13() = 0;
	virtual void if14() = 0;
	virtual void if15() = 0;
	virtual void if16() = 0;
	virtual void if17() = 0;
	virtual void if18() = 0;
	virtual void if19() = 0;
	virtual void if20() = 0;
	virtual void if21() = 0;
	virtual void if22() = 0;
	virtual void if23() = 0;
	virtual void if24() = 0;
	virtual void if25() = 0;
	virtual void if26() = 0;
	virtual void if27() = 0;
	virtual void if28() = 0;
	virtual void if29() = 0;
	virtual void if30() = 0;
	virtual void if31() = 0;
	virtual void if32() = 0;
	virtual void if33() = 0;
	virtual void if34() = 0;
	virtual void if35() = 0;
	virtual void if36() = 0;
	virtual void if37() = 0;
	virtual void if38() = 0;
	virtual void if39() = 0;
	virtual void if40() = 0;
	virtual void if41() = 0;
	virtual void if42() = 0;
	virtual void if43() = 0;
	virtual void if44() = 0;
	virtual void if45() = 0;
	virtual void if46() = 0;
	virtual void if47() = 0;
	virtual void if48() = 0;
	virtual void if49() = 0;
	virtual void if50() = 0;
	virtual void if51() = 0;
	virtual void if52() = 0;
	virtual void if53() = 0;
	virtual void if54() = 0;
	virtual void if55() = 0;
	virtual void if56() = 0;
	virtual void if57() = 0;
	virtual void if58() = 0;
	virtual void if59() = 0;
	virtual void if60() = 0;
	virtual void if61() = 0;
	virtual void if62() = 0;
	virtual void if63() = 0;
	virtual void if64() = 0;
	virtual void if65() = 0;
	virtual void if66() = 0;
	virtual void if67() = 0;
	virtual void if68() = 0;
	virtual void if69() = 0;
	virtual void if70() = 0;
	virtual void if71() = 0;
	virtual void if72() = 0;
	virtual void if73() = 0;
	virtual void if74() = 0;
	virtual void if75() = 0;
	virtual void if76() = 0;
	virtual void if77() = 0;
	virtual void if78() = 0;
	virtual void if79() = 0;
	virtual void if80() = 0;
	virtual void if81() = 0;
	virtual void if82() = 0;
	virtual bool Undo() = 0;
	virtual bool Redo() = 0;
	virtual void if85() = 0;
	virtual void if86() = 0;
	virtual void if87() = 0;
	virtual void if88() = 0;
	virtual void if89() = 0;
};

class cGZWinTextEdit : public cGZWin, public cIGZWinTextEditY
{
public:
	cGZWinTextEdit(uint32_t id);   // 0x009C01AF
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
	virtual ~cGZWinTextEdit();
	virtual void if03();
	virtual void if04();
	virtual void if05();
	virtual void if06();
	virtual void if07();
	virtual void if08();
	virtual void if09();
	virtual void if10();
	virtual void if11();
	virtual void if12();
	virtual void if13();
	virtual void if14();
	virtual void if15();
	virtual void if16();
	virtual void if17();
	virtual void if18();
	virtual void if19();
	virtual void if20();
	virtual void if21();
	virtual void if22();
	virtual void if23();
	virtual void if24();
	virtual void if25();
	virtual void if26();
	virtual void if27();
	virtual void if28();
	virtual void if29();
	virtual void if30();
	virtual void if31();
	virtual void if32();
	virtual void if33();
	virtual void if34();
	virtual void if35();
	virtual void if36();
	virtual void if37();
	virtual void if38();
	virtual void if39();
	virtual void if40();
	virtual void if41();
	virtual void if42();
	virtual void if43();
	virtual void if44();
	virtual void if45();
	virtual void if46();
	virtual void if47();
	virtual void if48();
	virtual void if49();
	virtual void if50();
	virtual void if51();
	virtual void if52();
	virtual void if53();
	virtual void if54();
	virtual void if55();
	virtual void if56();
	virtual void if57();
	virtual void if58();
	virtual void if59();
	virtual void if60();
	virtual void if61();
	virtual void if62();
	virtual void if63();
	virtual void if64();
	virtual void if65();
	virtual void if66();
	virtual void if67();
	virtual void if68();
	virtual void if69();
	virtual void if70();
	virtual void if71();
	virtual void if72();
	virtual void if73();
	virtual void if74();
	virtual void if75();
	virtual void if76();
	virtual void if77();
	virtual void if78();
	virtual void if79();
	virtual void if80();
	virtual void if81();
	virtual void if82();
	virtual bool Undo();
	virtual bool Redo();
	virtual void if85();
	virtual void if86();
	virtual void if87();
	virtual void if88();
	virtual void if89();
	bool AddUndoInsertion(const cTESel *sel, uint32_t pos, uint32_t unused, uint32_t len, const char *text, uint32_t textLen);   // 0x009C068D
	bool AddUndoDeletion(const cTESel *sel, uint32_t pos, const char *text, uint32_t len);   // 0x009C075F
	bool InsertText(const cMsgStr *text);   // 0x009C07E1
	void Fn9BF98B();   // 0x009BF98B
	void Fn9BE302();   // 0x009BE302
	virtual bool InitializeMemberVariables(uint32_t id);   // 151
	virtual bool ScrollLeft();   // 152
	virtual bool ScrollRight();   // 153
	virtual void IncrementInsertionPositionByComposedCharacter(int32_t delta);   // 154
	virtual bool KidCheck(uint32_t idx);   // 155
protected:
	cMsgStr text;                   // +0xDC
	cRZString textB;                // +0xF0
	uint8_t pad104[4];              // +0x104
	std::vector<uint32_t> lines;                // +0x108
	cTESel sel;                     // +0x114
	uint32_t editFlags;             // +0x128
	int32_t mode;                   // +0x12C
	cMsgStr textC;                  // +0x130
	cRZString textD;                // +0x144
	uint8_t pad158[0x184 - 0x158];
	uint32_t maxUndo;               // +0x184
	std::vector<cTEElem> undoList;                // +0x188
	std::vector<cTEElem> redoList;                // +0x194
	uint32_t m1a0;                  // +0x1A0
	uint8_t pad1a4[4];
	cTEColor colors[9];             // +0x1A8
	uint8_t pad1cc[0x208 - 0x1cc];
	cRZTimer spinTimer;           // +0x208
	uint8_t pad220[0x22c - 0x220];
	cRZCallbackTimer timerA;        // +0x22C
	cRZCallbackTimer timerB;        // +0x254
};

#pragma code_seg(".text$009C0145")
void cTEVec::push_back(const cTEElem &x)
{
	if (finish != endOfStorage)
	{
		if (finish)
			new (finish) cTEElem(x);
		finish++;
	}
	else
	{
		cTETag tag;
		InsertOverflow(finish, x, tag, 1, true);
	}
}

#pragma code_seg(".text$009C017D")
cTEElem * __cdecl TECopyPtrs(cTEElem *first, cTEElem *last, cTEElem *result, const cTETag &tag, int *dist)
{
	for (int n = last - first; n > 0; n--)
	{
		*result = *first;
		first++;
		result++;
	}
	return result;
}

#pragma code_seg(".text$009C01AF")
cGZWinTextEdit::cGZWinTextEdit(uint32_t id)
	: m1a0(0), spinTimer(4)
{
	editFlags = 0;
	InitializeMemberVariables(id);
}

#pragma code_seg(".text$009C04AE")
cTEElem * __cdecl TECopy(cTEElem *first, cTEElem *last, cTEElem *result, const cTETag &tag)
{
	cTETag t;
	return TECopyPtrs(first, last, result, t, 0);
}

#pragma code_seg(".text$009C04CB")
cTEElem *cTEVec::erase(cTEElem *first, cTEElem *last)
{
	cTETag t;
	cTEElem *newEnd = TECopy(last, finish, first, t);
	TEDestroyRange(newEnd, finish);
	finish = newEnd;
	return first;
}


#pragma code_seg(".text$009C068D")
bool cGZWinTextEdit::AddUndoInsertion(const cTESel *selIn, uint32_t pos, uint32_t unused, uint32_t len, const char *txt, uint32_t txtLen)
{
	if (editFlags & 0x100)
	{
		cTEVec *undo = (cTEVec *)&undoList;
		if (undo->size() >= maxUndo)
		{
			cTEElem *b = undo->beginV();
			undo->erase(b, b + ((uint32_t)(*(cTEElem * volatile *)&undo->finish - b) >> 2));
		}
		cTEElem e;
		e.hasErase = true;
		e.erasePos = pos;
		e.eraseLen = len;
		if (txt && txtLen)
		{
			e.insertPos = pos;
			e.hasInsert = true;
			e.insertText.assign(txt, txt + txtLen);
		}
		else
		{
			e.insertPos = 0;
			e.hasInsert = false;
		}
		e.sel = *selIn;
		undo->push_back(e);
		cTEVec *redo = (cTEVec *)&redoList;
		redo->erase(redo->begin(), redo->end());
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C075F")
bool cGZWinTextEdit::AddUndoDeletion(const cTESel *selIn, uint32_t pos, const char *txt, uint32_t len)
{
	if (editFlags & 0x100)
	{
		cTEElem e;
		e.hasErase = false;
		e.erasePos = 0;
		e.eraseLen = 0;
		e.insertPos = pos;
		e.hasInsert = true;
		e.insertText.assign(txt, txt + len);
		e.sel = *selIn;
		cTEVec *undo = (cTEVec *)&undoList;
		undo->push_back(e);
		cTEVec *redo = (cTEVec *)&redoList;
		redo->erase(redo->begin(), redo->end());
		return true;
	}
	return false;
}


#pragma code_seg(".text$009C0996")
bool cGZWinTextEdit::GZOnCharacter(uint8_t ch)
{
	((cIGZKbdX *)keyboard)->IsKeyDown(0x11);
	((cIGZKbdX *)keyboard)->IsKeyDown(0x12);
	if (editFlags & 1)
	{
		if (ch == 0xD)
			ch = 0xA;
		if (ch < 0x20 && ch != 0xA)
			return true;
		if (mode == 8 || mode >= 100)
		{
			if (textC.empty() && RZIsLeadByte(ch, mode))
			{
				textC.push_back(ch);
				return true;
			}
			textC.push_back(ch);
			uint32_t fb = RZFollowByteCount(*textC.start, mode);
			if (textC.size() < fb + 1)
				return true;
		}
		else
		{
			cTETmpStr tmp(ch, 1);
			textC = tmp;
		}
		if (!IsMouseCaptured())
			InsertText(&textC);
	}
	textC.erase(0, (uint32_t)-1);
	return false;
}


#pragma code_seg()
