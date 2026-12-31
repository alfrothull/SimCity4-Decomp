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

class cIGZScheduler_009C07E1;
typedef void (__cdecl *TimerFunc)(void *arg);
class cRZCallbackTimer_009C07E1
{
public:
	cRZCallbackTimer_009C07E1();   // 0x00932C23
	virtual ~cRZCallbackTimer_009C07E1();
	virtual bool SetPeriod_009C07E1(uint32_t period);
	virtual bool GetPeriod_009C07E1(uint32_t *out);
	virtual bool SetInterval_009C07E1(uint32_t interval);
	virtual bool GetInterval_009C07E1(uint32_t *out);
	virtual bool StartPeriodic(uint32_t interval, cIGZUnknown *userObj);
	virtual bool StartOneShot_009C07E1(uint32_t delay, cIGZUnknown *userObj);
	virtual bool Stop_009C07E1();
	virtual bool IsRunning_009C07E1();
	virtual bool SetCallback_009C07E1(TimerFunc func, void *arg);
	virtual bool SetCallback2_009C07E1(TimerFunc func, void *arg);
	virtual bool SetEnabled_009C07E1(bool enable);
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
	cIGZScheduler_009C07E1 *scheduler;
	cIGZUnknown *userObj;
};


struct cTEColor_009C07E1
{
	cTEColor_009C07E1() : value(0xFF000000) {}   // 0x008FE5AC
	uint32_t value;
};

struct cTEPtrVec_009C07E1
{
	cTEPtrVec_009C07E1() : start(0), finish(0), endOfStorage_009C07E1(0) {}
	uint32_t *start, *finish, *endOfStorage_009C07E1;
};

// (std::string's layout in this build: three pointers; calls bound by address)
struct cTEStr_009C07E1
{
	void erase(uint32_t pos, uint32_t n);   // 0x004425C0
	cTEStr_009C07E1 &insert(uint32_t pos, const cTEStr_009C07E1 *s);   // 0x0044D330
	cTEStr_009C07E1 &assign(const char *first, const char *last);   // 0x0044D3A0
	cTEStr_009C07E1 &append(const char *p, uint32_t n);   // 0x004D8650
	void push_back(char c);   // 0x00417A70
	bool empty() const { return start == finish; }
	uint32_t size() const { return finish - start; }
	char *start, *finish, *endOfStorage_009C07E1;
};
struct cTEVBase_009C07E1 { virtual void v0_009C07E1(); };
void __cdecl RZSTLFree_009C07E1(void *p);   // 0x0090CF63
// (a temporary string whose destructor is inline and leaves its vptr alone)
struct cTETmpStr_009C07E1
{
	void *vptr;
	cTETmpStr_009C07E1(char c, uint32_t count);   // 0x004D7ED0
	~cTETmpStr_009C07E1() { if (start) RZSTLFree_009C07E1(start); }
	char *start, *finish, *endOfStorage_009C07E1;
	uint32_t refCount;
};
class cMsgStr_009C07E1 : public cTEVBase_009C07E1, public cTEStr_009C07E1
{
public:
	cMsgStr_009C07E1();   // 0x00578390 (a cRZString)
	cMsgStr_009C07E1(const cMsgStr_009C07E1 &s, uint32_t pos, uint32_t n);   // 0x00408BE0
	~cMsgStr_009C07E1();   // 0x00414250
	cMsgStr_009C07E1 &operator=(const cTETmpStr_009C07E1 &src);   // 0x00424380
	uint32_t refCount;
};
class cIGZKbdX_009C07E1
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsKeyDown_009C07E1(uint32_t vk);   // 3
};
bool __cdecl RZIsLeadByte_009C07E1(uint8_t ch, int32_t mode);   // 0x009108B4
uint32_t __cdecl RZFollowByteCount_009C07E1(char ch, int32_t mode);   // 0x009108ED
struct cTESel_009C07E1 { uint32_t v[5]; };

// one undo/redo record (0x3C bytes)
struct cTEElem_009C07E1
{
	cTEElem_009C07E1();   // 0x009BE9CE
	cTEElem_009C07E1(const cTEElem_009C07E1 &other);   // 0x009BF530
	cTEElem_009C07E1 &operator=(const cTEElem_009C07E1 &other);   // 0x009BFF03
	cTEElem_009C07E1 *CopyCtorCall_009C07E1(const cTEElem_009C07E1 &other);   // 0x009BF530 (call alias)
	bool hasErase;       // +0
	int32_t erasePos;    // +4
	int32_t eraseLen;    // +8
	bool hasInsert;      // +0xC
	int32_t insertPos;   // +0x10
	cMsgStr_009C07E1 insertText;  // +0x14
	cTESel_009C07E1 sel;          // +0x28
	cTEElem_009C07E1 *Dtor_009C07E1(int flags);   // 0x009BE9AF
};

struct cTETag_009C07E1 {};
cTEElem_009C07E1 * __cdecl TECopyPtrs_009C07E1(cTEElem_009C07E1 *first, cTEElem_009C07E1 *last, cTEElem_009C07E1 *result, const cTETag_009C07E1 &tag, int *dist);   // 0x009C017D
cTEElem_009C07E1 * __cdecl TECopy_009C07E1(cTEElem_009C07E1 *first, cTEElem_009C07E1 *last, cTEElem_009C07E1 *result, const cTETag_009C07E1 &tag);   // 0x009C04AE
cTEElem_009C07E1 * __cdecl TEUCopy_009C07E1(cTEElem_009C07E1 *first, cTEElem_009C07E1 *last, cTEElem_009C07E1 *dest, const cTETag_009C07E1 &tag);   // 0x009BFA92
cTEElem_009C07E1 * __cdecl TEUFill_009C07E1(cTEElem_009C07E1 *dest, uint32_t n, const cTEElem_009C07E1 &value, const cTETag_009C07E1 &tag);   // 0x009BFABB
struct cTEAlloc_009C07E1 { cTEElem_009C07E1 *allocate(uint32_t n); };   // 0x009BDE3E
uint32_t __cdecl NextCharLenB_009C07E1(const char *p, uint32_t remaining, int32_t mode);   // 0x009106A9
struct cTEWork_009C07E1 : cTEVBase_009C07E1, cTEStr_009C07E1 { cTEWork_009C07E1();  ~cTEWork_009C07E1() { if (start) RZSTLFree_009C07E1(start); } uint32_t refCount; };   // ctor 0x00578390

struct cTEU32Vec_009C07E1
{
	void Resize(uint32_t n, const uint32_t &v);   // 0x006BDF10
	void Resize1_009C07E1(uint32_t n);   // 0x00423DB0
	void EraseRange_009C07E1(uint32_t *first, uint32_t *last);   // 0x0040E490
	uint32_t *start, *finish, *eos;
};
template<int N> struct Idx_009C07E1 {};
template<int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009C07E1<N>) = 0; };
template<> struct Fill<0> {};
template<int N> struct FillU_009C07E1 : FillU_009C07E1<N - 1> { virtual void f(Idx_009C07E1<N>) = 0; };
template<> struct FillU_009C07E1<3> : cIGZUnknown {};
struct cTEFontW_009C07E1 : FillU_009C07E1<41> { virtual uint32_t WrapLine_009C07E1(const char *p, uint32_t n, uint32_t width, uint32_t a, uint32_t b) = 0; };
void * __cdecl RZSTLAlloc_009C07E1(uint32_t n);   // 0x0090CF54
void __cdecl TEDestroyRange_009C07E1(cTEElem_009C07E1 *first, cTEElem_009C07E1 *last);   // 0x009BF518
void __cdecl TEDestroy_009C07E1(cTEElem_009C07E1 *first, cTEElem_009C07E1 *last, const cTETag_009C07E1 &tag);   // 0x009BEA0D

struct cTEVec_009C07E1
{
	cTEVec_009C07E1() : start(0), finish(0), endOfStorage_009C07E1(0) {}
	void push_back(const cTEElem_009C07E1 &x);   // 0x009C0145
	cTEElem_009C07E1 *erase(cTEElem_009C07E1 *first, cTEElem_009C07E1 *last);   // 0x009C04CB
	void InsertOverflow_009C07E1(cTEElem_009C07E1 *pos, const cTEElem_009C07E1 &x, const cTETag_009C07E1 &tag, uint32_t n, bool atEnd);   // 0x009BFE4B
	void Free();   // 0x009BFA74
	uint32_t size() const { return finish - start; }
	bool empty() const { return start == finish; }
	cTEElem_009C07E1 &back() { return *(finish - 1); }
	cTEElem_009C07E1 *begin() { return start; }
	cTEElem_009C07E1 *end() { return finish; }
	cTEElem_009C07E1 *start, *finish, *endOfStorage_009C07E1;
};

class cIGZWinTextEditY_009C07E1
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void if03_009C07E1() = 0;
	virtual void if04_009C07E1() = 0;
	virtual void if05_009C07E1() = 0;
	virtual void if06_009C07E1() = 0;
	virtual void if07_009C07E1() = 0;
	virtual void if08_009C07E1() = 0;
	virtual void if09_009C07E1(uint32_t font) = 0;
	virtual void if10_009C07E1() = 0;
	virtual void if11_009C07E1() = 0;
	virtual void if12_009C07E1() = 0;
	virtual void if13_009C07E1() = 0;
	virtual void if14_009C07E1() = 0;
	virtual void if15_009C07E1() = 0;
	virtual void if16_009C07E1() = 0;
	virtual void if17_009C07E1() = 0;
	virtual void if18_009C07E1() = 0;
	virtual void if19_009C07E1() = 0;
	virtual void if20_009C07E1() = 0;
	virtual void if21_009C07E1() = 0;
	virtual void if22_009C07E1() = 0;
	virtual void if23_009C07E1() = 0;
	virtual void if24_009C07E1() = 0;
	virtual void if25_009C07E1() = 0;
	virtual void if26_009C07E1() = 0;
	virtual void if27_009C07E1() = 0;
	virtual void if28_009C07E1() = 0;
	virtual void if29_009C07E1() = 0;
	virtual void if30_009C07E1() = 0;
	virtual void if31_009C07E1() = 0;
	virtual void if32_009C07E1() = 0;
	virtual void if33_009C07E1() = 0;
	virtual void if34_009C07E1() = 0;
	virtual void if35_009C07E1() = 0;
	virtual void if36_009C07E1() = 0;
	virtual void if37_009C07E1() = 0;
	virtual void if38_009C07E1() = 0;
	virtual void if39_009C07E1() = 0;
	virtual void if40_009C07E1(int32_t v) = 0;
	virtual void if41_009C07E1() = 0;
	virtual void if42_009C07E1() = 0;
	virtual void if43_009C07E1() = 0;
	virtual void if44_009C07E1() = 0;
	virtual void if45_009C07E1() = 0;
	virtual void if46_009C07E1() = 0;
	virtual void if47_009C07E1() = 0;
	virtual void if48_009C07E1() = 0;
	virtual void if49_009C07E1() = 0;
	virtual void if50_009C07E1() = 0;
	virtual void if51_009C07E1() = 0;
	virtual void if52_009C07E1() = 0;
	virtual void if53_009C07E1() = 0;
	virtual void if54_009C07E1() = 0;
	virtual void if55_009C07E1() = 0;
	virtual void if56_009C07E1() = 0;
	virtual void if57_009C07E1() = 0;
	virtual void if58_009C07E1() = 0;
	virtual void if59_009C07E1() = 0;
	virtual void if60_009C07E1() = 0;
	virtual void if61_009C07E1() = 0;
	virtual void if62_009C07E1() = 0;
	virtual void if63_009C07E1() = 0;
	virtual void if64_009C07E1() = 0;
	virtual void if65_009C07E1() = 0;
	virtual void if66_009C07E1() = 0;
	virtual void if67_009C07E1() = 0;
	virtual void if68_009C07E1() = 0;
	virtual void if69_009C07E1() = 0;
	virtual void if70_009C07E1() = 0;
	virtual void if71_009C07E1() = 0;
	virtual void if72_009C07E1() = 0;
	virtual void if73_009C07E1() = 0;
	virtual void if74_009C07E1() = 0;
	virtual void if75_009C07E1() = 0;
	virtual void if76_009C07E1() = 0;
	virtual void if77_009C07E1() = 0;
	virtual void if78_009C07E1() = 0;
	virtual void if79_009C07E1() = 0;
	virtual void if80_009C07E1() = 0;
	virtual void if81_009C07E1() = 0;
	virtual void if82_009C07E1() = 0;
	virtual bool Undo_009C07E1() = 0;
	virtual bool Redo_009C07E1() = 0;
	virtual void if85_009C07E1() = 0;
	virtual void if86_009C07E1() = 0;
	virtual void if87_009C07E1() = 0;
	virtual void if88_009C07E1() = 0;
	virtual void if89_009C07E1() = 0;
};

class cGZWinTextEdit_009C07E1 : public cGZWin, public cIGZWinTextEditY_009C07E1
{
public:
	cGZWinTextEdit_009C07E1(uint32_t id);   // 0x009C01AF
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
	virtual ~cGZWinTextEdit_009C07E1();
	virtual void if03_009C07E1();
	virtual void if04_009C07E1();
	virtual void if05_009C07E1();
	virtual void if06_009C07E1();
	virtual void if07_009C07E1();
	virtual void if08_009C07E1();
	virtual void if09_009C07E1(uint32_t font);
	virtual void if10_009C07E1();
	virtual void if11_009C07E1();
	virtual void if12_009C07E1();
	virtual void if13_009C07E1();
	virtual void if14_009C07E1();
	virtual void if15_009C07E1();
	virtual void if16_009C07E1();
	virtual void if17_009C07E1();
	virtual void if18_009C07E1();
	virtual void if19_009C07E1();
	virtual void if20_009C07E1();
	virtual void if21_009C07E1();
	virtual void if22_009C07E1();
	virtual void if23_009C07E1();
	virtual void if24_009C07E1();
	virtual void if25_009C07E1();
	virtual void if26_009C07E1();
	virtual void if27_009C07E1();
	virtual void if28_009C07E1();
	virtual void if29_009C07E1();
	virtual void if30_009C07E1();
	virtual void if31_009C07E1();
	virtual void if32_009C07E1();
	virtual void if33_009C07E1();
	virtual void if34_009C07E1();
	virtual void if35_009C07E1();
	virtual void if36_009C07E1();
	virtual void if37_009C07E1();
	virtual void if38_009C07E1();
	virtual void if39_009C07E1();
	virtual void if40_009C07E1(int32_t v);
	virtual void if41_009C07E1();
	virtual void if42_009C07E1();
	virtual void if43_009C07E1();
	virtual void if44_009C07E1();
	virtual void if45_009C07E1();
	virtual void if46_009C07E1();
	virtual void if47_009C07E1();
	virtual void if48_009C07E1();
	virtual void if49_009C07E1();
	virtual void if50_009C07E1();
	virtual void if51_009C07E1();
	virtual void if52_009C07E1();
	virtual void if53_009C07E1();
	virtual void if54_009C07E1();
	virtual void if55_009C07E1();
	virtual void if56_009C07E1();
	virtual void if57_009C07E1();
	virtual void if58_009C07E1();
	virtual void if59_009C07E1();
	virtual void if60_009C07E1();
	virtual void if61_009C07E1();
	virtual void if62_009C07E1();
	virtual void if63_009C07E1();
	virtual void if64_009C07E1();
	virtual void if65_009C07E1();
	virtual void if66_009C07E1();
	virtual void if67_009C07E1();
	virtual void if68_009C07E1();
	virtual void if69_009C07E1();
	virtual void if70_009C07E1();
	virtual void if71_009C07E1();
	virtual void if72_009C07E1();
	virtual void if73_009C07E1();
	virtual void if74_009C07E1();
	virtual void if75_009C07E1();
	virtual void if76_009C07E1();
	virtual void if77_009C07E1();
	virtual void if78_009C07E1();
	virtual void if79_009C07E1();
	virtual void if80_009C07E1();
	virtual void if81_009C07E1();
	virtual void if82_009C07E1();
	virtual bool Undo_009C07E1();
	virtual bool Redo_009C07E1();
	virtual void if85_009C07E1();
	virtual void if86_009C07E1();
	virtual void if87_009C07E1();
	virtual void if88_009C07E1();
	virtual void if89_009C07E1();
	bool AddUndoInsertion_009C07E1(const cTESel_009C07E1 *sel, uint32_t pos, uint32_t unused, uint32_t len, const char *text, uint32_t textLen);   // 0x009C068D
	bool AddUndoDeletion_009C07E1(const cTESel_009C07E1 *sel, uint32_t pos, const char *text, uint32_t len);   // 0x009C075F
	bool InsertText(const cMsgStr_009C07E1 *text);   // 0x009C07E1
	void Fn9BF98B_009C07E1();   // 0x009BF98B
	void Fn9BE302_009C07E1();   // 0x009BE302
	uint32_t AvailW_009C07E1();   // 0x009BCBC5
	void Fn9BCE3D_009C07E1();   // 0x009BCE3D
	void UpdateScrollbars_009C07E1(bool full);   // 0x009BDCD1
	void RefreshView_009C07E1();   // 0x009BE945
	void Fn9BE7AF_009C07E1();   // 0x009BE7AF
	void RebuildLines_009C07E1(uint32_t startLine);   // 0x009BF3E0
	void Fn9BD003_009C07E1();   // 0x009BD003
	void EnsureLine0_009C07E1();   // 0x009BE9ED
	void SetLineStart_009C07E1(uint32_t off, uint32_t idx);   // 0x009BF2E5
	uint32_t StripNewlines_009C07E1(char *buf, uint32_t *len);   // 0x009BF335
	virtual bool InitializeMemberVariables_009C07E1(uint32_t id);   // 151
	virtual bool ScrollLeft_009C07E1();   // 152
	virtual bool ScrollRight_009C07E1();   // 153
	virtual void IncrementInsertionPositionByComposedCharacter_009C07E1(int32_t delta);   // 154
	virtual bool KidCheck_009C07E1(uint32_t idx);   // 155
protected:
	cMsgStr_009C07E1 text;                   // +0xDC
	cRZString textB;                // +0xF0
	uint8_t pad104[4];              // +0x104
	std::vector<uint32_t> lines;                // +0x108
	cTESel_009C07E1 sel;                     // +0x114
	uint32_t editFlags;             // +0x128
	int32_t mode;                   // +0x12C
	cMsgStr_009C07E1 textC;                  // +0x130
	cRZString textD;                // +0x144
	int32_t gutterX, gutterY;       // +0x158
	int32_t width160;               // +0x160
	uint8_t pad164[0x170 - 0x164]; int32_t pad170; uint8_t pad174[0x184 - 0x174];
	uint32_t maxUndo;               // +0x184
	std::vector<cTEElem_009C07E1> undoList;                // +0x188
	std::vector<cTEElem_009C07E1> redoList;                // +0x194
	cRZAutoRefCount<cTEFontW_009C07E1> font;  // +0x1A0
	uint8_t pad1a4[4];
	cTEColor_009C07E1 colors[9];             // +0x1A8
	uint8_t pad1cc[0x208 - 0x1cc];
	cRZTimer spinTimer;           // +0x208
	uint8_t pad220[0x22c - 0x220];
	cRZCallbackTimer_009C07E1 timerA;        // +0x22C
	cRZCallbackTimer_009C07E1 timerB;        // +0x254
};

class cTEIfCall_009C07E1
{
public:
	virtual void s0_009C07E1();
	virtual void s1();
	virtual void s2();
	virtual void s3_009C07E1();
	virtual void s4_009C07E1();
	virtual void s5_009C07E1();
	virtual void s6_009C07E1();
	virtual void s7_009C07E1();
	virtual void s8_009C07E1();
	virtual void s9_009C07E1();
	virtual void s10_009C07E1();
	virtual void s11_009C07E1();
	virtual void s12_009C07E1();
	virtual void s13_009C07E1();
	virtual void s14_009C07E1();
	virtual void s15_009C07E1();
	virtual void s16_009C07E1();
	virtual void s17_009C07E1();
	virtual void s18_009C07E1();
	virtual void s19_009C07E1();
	virtual void s20_009C07E1();
	virtual void s21_009C07E1();
	virtual void s22_009C07E1();
	virtual void s23_009C07E1();
	virtual void s24_009C07E1();
	virtual void s25_009C07E1();
	virtual void s26_009C07E1();
	virtual void s27_009C07E1();
	virtual void s28_009C07E1();
	virtual void s29_009C07E1();
	virtual void s30_009C07E1();
	virtual void s31_009C07E1();
	virtual void s32_009C07E1();
	virtual void s33_009C07E1();
	virtual void s34_009C07E1();
	virtual void s35_009C07E1();
	virtual void s36_009C07E1();
	virtual void s37_009C07E1();
	virtual void s38_009C07E1();
	virtual void s39_009C07E1();
	virtual void s40_009C07E1();
	virtual void s41_009C07E1();
	virtual void s42_009C07E1();
	virtual void s43_009C07E1();
	virtual void s44_009C07E1();
	virtual void s45_009C07E1();
	virtual void s46_009C07E1();
	virtual void s47_009C07E1();
	virtual void s48_009C07E1();
	virtual void s49_009C07E1();
	virtual void s50_009C07E1();
	virtual char *s51(const char *p, uint32_t len, uint32_t pos);
	virtual void s52(uint32_t pos, uint32_t len, cMsgStr_009C07E1 *out);
	virtual void s53_009C07E1();
	virtual void s54_009C07E1();
	virtual void s55(uint32_t pos, uint32_t len, cMsgStr_009C07E1 *out);
	virtual void s56_009C07E1();
	virtual void s57_009C07E1();
	virtual void s58_009C07E1();
	virtual void s59_009C07E1();
	virtual void s60_009C07E1();
	virtual void s61_009C07E1();
	virtual void s62_009C07E1();
	virtual void s63_009C07E1();
	virtual void s64_009C07E1();
	virtual void s65_009C07E1();
	virtual void s66(uint32_t pos);
};

#pragma code_seg(".text$009C07E1")
bool cGZWinTextEdit_009C07E1::InsertText(const cMsgStr_009C07E1 *t)
{
	if ((editFlags & 0x200) && *t->start == 10)
	{
		sel.v[3] = sel.v[4] = sel.v[2];
		InvalidateSelfAndParents();
	}
	else
	{
		cRZString tmp;
		cTESel_009C07E1 saved = sel;
		uint32_t start = sel.v[2];
		if (sel.v[3] != sel.v[4])
		{
			uint32_t lo = std::min(sel.v[3], sel.v[4]);
			uint32_t len = std::max(sel.v[3], sel.v[4]) - lo;
			cTEIfCall_009C07E1 *ifc = (cTEIfCall_009C07E1 *)(cIGZWinTextEditY_009C07E1 *)this;
			ifc->s55(lo, len, (cMsgStr_009C07E1 *)&tmp);
			ifc->s66(lo);
			start = lo;
			sel.v[3] = sel.v[4] = sel.v[2];
		}
		if ((editFlags & 0x4000) && tmp.empty() && sel.v[2] < text.size())
			((cTEIfCall_009C07E1 *)(cIGZWinTextEditY_009C07E1 *)this)->s52(sel.v[2], 0, (cMsgStr_009C07E1 *)&tmp);
		cTEIfCall_009C07E1 *ifc = (cTEIfCall_009C07E1 *)(cIGZWinTextEditY_009C07E1 *)this;
		const cMsgStr_009C07E1 &str = *t;
		const char *src = str.start;
		char *r = ifc->s51(src, str.size(), sel.v[2]);
		if (r)
			AddUndoInsertion_009C07E1(&saved, start, (uint32_t)(text.start + sel.v[2]), (uint32_t)r, tmp.data(), tmp.size());
		else
			KidCheck_009C07E1(1);
		pad170 = -1;
		sel.v[3] = sel.v[4] = sel.v[2];
		Fn9BE302_009C07E1();
		if (editFlags & 0x800)
			SendMsg(notificationTarget, 0x9b1552d8, (uint32_t)ifc, 0, 0);
	}
	return true;
}

#pragma code_seg()
// submitted: noratheexplora
