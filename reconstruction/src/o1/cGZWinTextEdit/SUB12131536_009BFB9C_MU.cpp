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

class cIGZScheduler_009BFB9C;
typedef void (__cdecl *TimerFunc)(void *arg);
class cRZCallbackTimer_009BFB9C
{
public:
	cRZCallbackTimer_009BFB9C();   // 0x00932C23
	virtual ~cRZCallbackTimer_009BFB9C();
	virtual bool SetPeriod_009BFB9C(uint32_t period);
	virtual bool GetPeriod_009BFB9C(uint32_t *out);
	virtual bool SetInterval_009BFB9C(uint32_t interval);
	virtual bool GetInterval_009BFB9C(uint32_t *out);
	virtual bool StartPeriodic(uint32_t interval, cIGZUnknown *userObj);
	virtual bool StartOneShot_009BFB9C(uint32_t delay, cIGZUnknown *userObj);
	virtual bool Stop_009BFB9C();
	virtual bool IsRunning_009BFB9C();
	virtual bool SetCallback_009BFB9C(TimerFunc func, void *arg);
	virtual bool SetCallback2_009BFB9C(TimerFunc func, void *arg);
	virtual bool SetEnabled_009BFB9C(bool enable);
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
	cIGZScheduler_009BFB9C *scheduler;
	cIGZUnknown *userObj;
};


struct cTEColor_009BFB9C
{
	cTEColor_009BFB9C() : value(0xFF000000) {}   // 0x008FE5AC
	uint32_t value;
};

struct cTEPtrVec_009BFB9C
{
	cTEPtrVec_009BFB9C() : start(0), finish(0), endOfStorage_009BFB9C(0) {}
	uint32_t *start, *finish, *endOfStorage_009BFB9C;
};

// (std::string's layout in this build: three pointers; calls bound by address)
struct cTEStr_009BFB9C
{
	void erase(uint32_t pos, uint32_t n);   // 0x004425C0
	cTEStr_009BFB9C &insert(uint32_t pos, const cTEStr_009BFB9C *s);   // 0x0044D330
	cTEStr_009BFB9C &assign(const char *first, const char *last);   // 0x0044D3A0
	cTEStr_009BFB9C &append(const char *p, uint32_t n);   // 0x004D8650
	void push_back(char c);   // 0x00417A70
	bool empty() const { return start == finish; }
	uint32_t size() const { return finish - start; }
	char *start, *finish, *endOfStorage_009BFB9C;
};
struct cTEVBase_009BFB9C { virtual void v0_009BFB9C(); };
void __cdecl RZSTLFree_009BFB9C(void *p);   // 0x0090CF63
// (a temporary string whose destructor is inline and leaves its vptr alone)
struct cTETmpStr_009BFB9C
{
	void *vptr;
	cTETmpStr_009BFB9C(char c, uint32_t count);   // 0x004D7ED0
	~cTETmpStr_009BFB9C() { if (start) RZSTLFree_009BFB9C(start); }
	char *start, *finish, *endOfStorage_009BFB9C;
	uint32_t refCount;
};
class cMsgStr_009BFB9C : public cTEVBase_009BFB9C, public cTEStr_009BFB9C
{
public:
	cMsgStr_009BFB9C();   // 0x00578390 (a cRZString)
	cMsgStr_009BFB9C(const cMsgStr_009BFB9C &s, uint32_t pos, uint32_t n);   // 0x00408BE0
	~cMsgStr_009BFB9C();   // 0x00414250
	cMsgStr_009BFB9C &operator=(const cTETmpStr_009BFB9C &src);   // 0x00424380
	uint32_t refCount;
};
class cIGZKbdX_009BFB9C
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsKeyDown_009BFB9C(uint32_t vk);   // 3
};
bool __cdecl RZIsLeadByte_009BFB9C(uint8_t ch, int32_t mode);   // 0x009108B4
uint32_t __cdecl RZFollowByteCount_009BFB9C(char ch, int32_t mode);   // 0x009108ED
struct cTESel_009BFB9C { uint32_t v[5]; };

// one undo/redo record (0x3C bytes)
struct cTEElem_009BFB9C
{
	cTEElem_009BFB9C();   // 0x009BE9CE
	cTEElem_009BFB9C(const cTEElem_009BFB9C &other);   // 0x009BF530
	cTEElem_009BFB9C &operator=(const cTEElem_009BFB9C &other);   // 0x009BFF03
	cTEElem_009BFB9C *CopyCtorCall_009BFB9C(const cTEElem_009BFB9C &other);   // 0x009BF530 (call alias)
	bool hasErase;       // +0
	int32_t erasePos;    // +4
	int32_t eraseLen;    // +8
	bool hasInsert;      // +0xC
	int32_t insertPos;   // +0x10
	cMsgStr_009BFB9C insertText;  // +0x14
	cTESel_009BFB9C sel;          // +0x28
	cTEElem_009BFB9C *Dtor_009BFB9C(int flags);   // 0x009BE9AF
};

struct cTETag_009BFB9C {};
cTEElem_009BFB9C * __cdecl TECopyPtrs_009BFB9C(cTEElem_009BFB9C *first, cTEElem_009BFB9C *last, cTEElem_009BFB9C *result, const cTETag_009BFB9C &tag, int *dist);   // 0x009C017D
cTEElem_009BFB9C * __cdecl TECopy_009BFB9C(cTEElem_009BFB9C *first, cTEElem_009BFB9C *last, cTEElem_009BFB9C *result, const cTETag_009BFB9C &tag);   // 0x009C04AE
cTEElem_009BFB9C * __cdecl TEUCopy_009BFB9C(cTEElem_009BFB9C *first, cTEElem_009BFB9C *last, cTEElem_009BFB9C *dest, const cTETag_009BFB9C &tag);   // 0x009BFA92
cTEElem_009BFB9C * __cdecl TEUFill_009BFB9C(cTEElem_009BFB9C *dest, uint32_t n, const cTEElem_009BFB9C &value, const cTETag_009BFB9C &tag);   // 0x009BFABB
struct cTEAlloc_009BFB9C { cTEElem_009BFB9C *allocate(uint32_t n); };   // 0x009BDE3E
uint32_t __cdecl NextCharLenB_009BFB9C(const char *p, uint32_t remaining, int32_t mode);   // 0x009106A9
struct cTEWork_009BFB9C : cTEVBase_009BFB9C, cTEStr_009BFB9C { cTEWork_009BFB9C();  ~cTEWork_009BFB9C() { if (start) RZSTLFree_009BFB9C(start); } uint32_t refCount; };   // ctor 0x00578390

struct cTEU32Vec_009BFB9C
{
	void Resize(uint32_t n, const uint32_t &v);   // 0x006BDF10
	void Resize1_009BFB9C(uint32_t n);   // 0x00423DB0
	void EraseRange_009BFB9C(uint32_t *first, uint32_t *last);   // 0x0040E490
	uint32_t *start, *finish, *eos;
};
template<int N> struct Idx_009BFB9C {};
template<int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009BFB9C<N>) = 0; };
template<> struct Fill<0> {};
template<int N> struct FillU_009BFB9C : FillU_009BFB9C<N - 1> { virtual void f(Idx_009BFB9C<N>) = 0; };
template<> struct FillU_009BFB9C<3> : cIGZUnknown {};
struct cTEFontW_009BFB9C : FillU_009BFB9C<41> { virtual uint32_t WrapLine_009BFB9C(const char *p, uint32_t n, uint32_t width, uint32_t a, uint32_t b) = 0; };
void * __cdecl RZSTLAlloc_009BFB9C(uint32_t n);   // 0x0090CF54
void __cdecl TEDestroyRange_009BFB9C(cTEElem_009BFB9C *first, cTEElem_009BFB9C *last);   // 0x009BF518
void __cdecl TEDestroy_009BFB9C(cTEElem_009BFB9C *first, cTEElem_009BFB9C *last, const cTETag_009BFB9C &tag);   // 0x009BEA0D

struct cTEVec_009BFB9C
{
	cTEVec_009BFB9C() : start(0), finish(0), endOfStorage_009BFB9C(0) {}
	void push_back(const cTEElem_009BFB9C &x);   // 0x009C0145
	cTEElem_009BFB9C *erase(cTEElem_009BFB9C *first, cTEElem_009BFB9C *last);   // 0x009C04CB
	void InsertOverflow_009BFB9C(cTEElem_009BFB9C *pos, const cTEElem_009BFB9C &x, const cTETag_009BFB9C &tag, uint32_t n, bool atEnd);   // 0x009BFE4B
	void Free();   // 0x009BFA74
	uint32_t size() const { return finish - start; }
	uint32_t sizeV_009BFB9C() { return *(cTEElem_009BFB9C **)&finish - *(cTEElem_009BFB9C **)&start; }
	cTEElem_009BFB9C *beginV_009BFB9C() { return *(cTEElem_009BFB9C **)&start; }
	bool empty() const { return start == finish; }
	cTEElem_009BFB9C &back() { return *(finish - 1); }
	cTEElem_009BFB9C *begin() { return start; }
	cTEElem_009BFB9C *end() { return finish; }
	cTEElem_009BFB9C *start, *finish, *endOfStorage_009BFB9C;
};

class cIGZWinTextEditY_009BFB9C
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void if03_009BFB9C() = 0;
	virtual void if04_009BFB9C() = 0;
	virtual void if05_009BFB9C() = 0;
	virtual void if06_009BFB9C() = 0;
	virtual void if07_009BFB9C() = 0;
	virtual void if08_009BFB9C() = 0;
	virtual void if09(uint32_t font) = 0;
	virtual void if10_009BFB9C() = 0;
	virtual void if11_009BFB9C() = 0;
	virtual void if12_009BFB9C() = 0;
	virtual void if13_009BFB9C() = 0;
	virtual void if14_009BFB9C() = 0;
	virtual void if15_009BFB9C() = 0;
	virtual void if16_009BFB9C() = 0;
	virtual void if17_009BFB9C() = 0;
	virtual void if18_009BFB9C() = 0;
	virtual void if19_009BFB9C() = 0;
	virtual void if20_009BFB9C() = 0;
	virtual void if21_009BFB9C() = 0;
	virtual void if22_009BFB9C() = 0;
	virtual void if23_009BFB9C() = 0;
	virtual void if24_009BFB9C() = 0;
	virtual void if25_009BFB9C() = 0;
	virtual void if26_009BFB9C() = 0;
	virtual void if27_009BFB9C() = 0;
	virtual bool if28_009BFB9C() = 0;
	virtual void if29_009BFB9C() = 0;
	virtual void if30_009BFB9C() = 0;
	virtual void if31_009BFB9C() = 0;
	virtual void if32_009BFB9C() = 0;
	virtual void if33_009BFB9C() = 0;
	virtual void if34_009BFB9C() = 0;
	virtual void if35_009BFB9C() = 0;
	virtual void if36_009BFB9C() = 0;
	virtual void if37_009BFB9C() = 0;
	virtual void if38_009BFB9C() = 0;
	virtual void if39_009BFB9C() = 0;
	virtual void if40_009BFB9C(int32_t v) = 0;
	virtual void if41_009BFB9C() = 0;
	virtual void if42_009BFB9C() = 0;
	virtual void if43_009BFB9C() = 0;
	virtual void if44_009BFB9C() = 0;
	virtual void if45_009BFB9C() = 0;
	virtual void if46_009BFB9C() = 0;
	virtual void if47_009BFB9C() = 0;
	virtual void if48_009BFB9C() = 0;
	virtual void if49_009BFB9C() = 0;
	virtual void if50_009BFB9C() = 0;
	virtual void if51_009BFB9C() = 0;
	virtual void if52_009BFB9C() = 0;
	virtual void if53_009BFB9C() = 0;
	virtual void if54_009BFB9C() = 0;
	virtual void if55_009BFB9C() = 0;
	virtual void if56_009BFB9C() = 0;
	virtual void if57_009BFB9C() = 0;
	virtual void if58_009BFB9C() = 0;
	virtual void if59_009BFB9C() = 0;
	virtual void if60_009BFB9C() = 0;
	virtual void if61_009BFB9C() = 0;
	virtual bool if62_009BFB9C(uint32_t line, uint32_t col, uint32_t &out) = 0;
	virtual void if63_009BFB9C() = 0;
	virtual void if64_009BFB9C() = 0;
	virtual void if65_009BFB9C() = 0;
	virtual void if66_009BFB9C() = 0;
	virtual void if67_009BFB9C() = 0;
	virtual void if68_009BFB9C() = 0;
	virtual void if69_009BFB9C() = 0;
	virtual void if70_009BFB9C() = 0;
	virtual void if71_009BFB9C() = 0;
	virtual void if72_009BFB9C() = 0;
	virtual void if73_009BFB9C() = 0;
	virtual void if74_009BFB9C() = 0;
	virtual void if75_009BFB9C() = 0;
	virtual void if76_009BFB9C() = 0;
	virtual void if77_009BFB9C(uint32_t flags) = 0;
	virtual void if78_009BFB9C() = 0;
	virtual void if79_009BFB9C() = 0;
	virtual void if80_009BFB9C() = 0;
	virtual void if81_009BFB9C() = 0;
	virtual void if82_009BFB9C() = 0;
	virtual bool Undo_009BFB9C() = 0;
	virtual bool Redo_009BFB9C() = 0;
	virtual void if85_009BFB9C() = 0;
	virtual void if86_009BFB9C() = 0;
	virtual void if87_009BFB9C() = 0;
	virtual void if88_009BFB9C() = 0;
	virtual void if89_009BFB9C() = 0;
};

class cGZWinTextEdit_009BFB9C : public cGZWin, public cIGZWinTextEditY_009BFB9C
{
public:
	cGZWinTextEdit_009BFB9C(uint32_t id);   // 0x009C01AF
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
	virtual ~cGZWinTextEdit_009BFB9C();
	virtual void if03_009BFB9C();
	virtual void if04_009BFB9C();
	virtual void if05_009BFB9C();
	virtual void if06_009BFB9C();
	virtual void if07_009BFB9C();
	virtual void if08_009BFB9C();
	virtual void if09(uint32_t font);
	virtual void if10_009BFB9C();
	virtual void if11_009BFB9C();
	virtual void if12_009BFB9C();
	virtual void if13_009BFB9C();
	virtual void if14_009BFB9C();
	virtual void if15_009BFB9C();
	virtual void if16_009BFB9C();
	virtual void if17_009BFB9C();
	virtual void if18_009BFB9C();
	virtual void if19_009BFB9C();
	virtual void if20_009BFB9C();
	virtual void if21_009BFB9C();
	virtual void if22_009BFB9C();
	virtual void if23_009BFB9C();
	virtual void if24_009BFB9C();
	virtual void if25_009BFB9C();
	virtual void if26_009BFB9C();
	virtual void if27_009BFB9C();
	virtual bool if28_009BFB9C();
	virtual void if29_009BFB9C();
	virtual void if30_009BFB9C();
	virtual void if31_009BFB9C();
	virtual void if32_009BFB9C();
	virtual void if33_009BFB9C();
	virtual void if34_009BFB9C();
	virtual void if35_009BFB9C();
	virtual void if36_009BFB9C();
	virtual void if37_009BFB9C();
	virtual void if38_009BFB9C();
	virtual void if39_009BFB9C();
	virtual void if40_009BFB9C(int32_t v);
	virtual void if41_009BFB9C();
	virtual void if42_009BFB9C();
	virtual void if43_009BFB9C();
	virtual void if44_009BFB9C();
	virtual void if45_009BFB9C();
	virtual void if46_009BFB9C();
	virtual void if47_009BFB9C();
	virtual void if48_009BFB9C();
	virtual void if49_009BFB9C();
	virtual void if50_009BFB9C();
	virtual void if51_009BFB9C();
	virtual void if52_009BFB9C();
	virtual void if53_009BFB9C();
	virtual void if54_009BFB9C();
	virtual void if55_009BFB9C();
	virtual void if56_009BFB9C();
	virtual void if57_009BFB9C();
	virtual void if58_009BFB9C();
	virtual void if59_009BFB9C();
	virtual void if60_009BFB9C();
	virtual void if61_009BFB9C();
	virtual bool if62_009BFB9C(uint32_t line, uint32_t col, uint32_t &out);
	virtual void if63_009BFB9C();
	virtual void if64_009BFB9C();
	virtual void if65_009BFB9C();
	virtual void if66_009BFB9C();
	virtual void if67_009BFB9C();
	virtual void if68_009BFB9C();
	virtual void if69_009BFB9C();
	virtual void if70_009BFB9C();
	virtual void if71_009BFB9C();
	virtual void if72_009BFB9C();
	virtual void if73_009BFB9C();
	virtual void if74_009BFB9C();
	virtual void if75_009BFB9C();
	virtual void if76_009BFB9C();
	virtual void if77_009BFB9C(uint32_t flags);
	virtual void if78_009BFB9C();
	virtual void if79_009BFB9C();
	virtual void if80_009BFB9C();
	virtual void if81_009BFB9C();
	virtual void if82_009BFB9C();
	virtual bool Undo_009BFB9C();
	virtual bool Redo_009BFB9C();
	virtual void if85_009BFB9C();
	virtual void if86_009BFB9C();
	virtual void if87_009BFB9C();
	virtual void if88_009BFB9C();
	virtual void if89_009BFB9C();
	bool AddUndoInsertion_009BFB9C(const cTESel_009BFB9C *sel, uint32_t pos, uint32_t unused, uint32_t len, const char *text, uint32_t textLen);   // 0x009C068D
	bool AddUndoDeletion_009BFB9C(const cTESel_009BFB9C *sel, uint32_t pos, const char *text, uint32_t len);   // 0x009C075F
	bool InsertText_009BFB9C(const cMsgStr_009BFB9C *text);   // 0x009C07E1
	void Fn9BF98B_009BFB9C();   // 0x009BF98B
	bool SetBlinking_009BFB9C(bool on);   // 0x009BC65C
	void Fn9BE302_009BFB9C();   // 0x009BE302
	uint32_t AvailW_009BFB9C();   // 0x009BCBC5
	void Fn9BCE3D_009BFB9C();   // 0x009BCE3D
	void UpdateScrollbars_009BFB9C(bool full);   // 0x009BDCD1
	void RefreshView_009BFB9C();   // 0x009BE945
	void Fn9BE7AF_009BFB9C();   // 0x009BE7AF
	void RebuildLines_009BFB9C(uint32_t startLine);   // 0x009BF3E0
	void Fn9BD003_009BFB9C();   // 0x009BD003
	void EnsureLine0_009BFB9C();   // 0x009BE9ED
	void SetLineStart_009BFB9C(uint32_t off, uint32_t idx);   // 0x009BF2E5
	uint32_t StripNewlines_009BFB9C(char *buf, uint32_t *len);   // 0x009BF335
	virtual bool InitializeMemberVariables_009BFB9C(uint32_t id);   // 151
	virtual bool ScrollLeft_009BFB9C();   // 152
	virtual bool ScrollRight_009BFB9C();   // 153
	virtual void IncrementInsertionPositionByComposedCharacter_009BFB9C(int32_t delta);   // 154
	virtual bool KidCheck_009BFB9C(uint32_t idx);   // 155
protected:
	cMsgStr_009BFB9C text;                   // +0xDC
	cRZString textB;                // +0xF0
	uint8_t pad104[4];              // +0x104
	std::vector<uint32_t> lines;                // +0x108
	cTESel_009BFB9C sel;                     // +0x114
	uint32_t editFlags;             // +0x128
	int32_t mode;                   // +0x12C
	cMsgStr_009BFB9C textC;                  // +0x130
	cRZString textD;                // +0x144
	int32_t gutterX, gutterY;       // +0x158
	int32_t width160;               // +0x160
	uint8_t pad164[0x184 - 0x164];
	uint32_t maxUndo;               // +0x184
	std::vector<cTEElem_009BFB9C> undoList;                // +0x188
	std::vector<cTEElem_009BFB9C> redoList;                // +0x194
	cRZAutoRefCount<cTEFontW_009BFB9C> font;  // +0x1A0
	uint8_t pad1a4[4];
	cTEColor_009BFB9C colors[9];             // +0x1A8
	uint8_t pad1cc[0x208 - 0x1cc];
	cRZTimer spinTimer;           // +0x208
	uint8_t pad220[0x22c - 0x220];
	cRZCallbackTimer_009BFB9C timerA;        // +0x22C
	cRZCallbackTimer_009BFB9C timerB;        // +0x254
	uint8_t pad27c[0x28c - 0x27c];
	cIGZUnknown *ref28c;          // +0x28C
};

class cIGZPieScroll_009BFB9C : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // slot 3
};
struct cTEScrollRef_009BFB9C
{
	cIGZPieScroll_009BFB9C * p;
	operator bool() const { return p != 0; }
	cIGZPieScroll_009BFB9C *operator->() const { return p; }
	bool Has_009BFB9C() const { return p != 0; }
	cIGZWin *Win() const { return p->AsIGZWin(); }
};

class cTEIFont_009BFB9C : public cIGZUnknown
{
public:
	virtual void Unused03(); virtual void Unused04();
};
class cTEBtnSvc_009BFB9C : public cIGZUnknown
{
public:
	virtual void Unused03(); virtual void Unused04();
	virtual cTEIFont_009BFB9C *GetFont(uint32_t id);   // slot 5
};
cTEBtnSvc_009BFB9C *RZGetTEBtnService_009BFB9C();   // 0x00913C72
int __cdecl RZGetCodePage_009BFB9C();   // 0x00940DA8
struct cTEU32Res_009BFB9C { void reserve(uint32_t n); };   // 0x0050C4C0
struct cTEPRef_009BFB9C
{
	cIGZUnknown *p;
	bool operator!() const { return p == 0; }
	cTEPRef_009BFB9C &operator=(cIGZUnknown *q) { p = q; if (p) p->AddRef(); return *this; }
};
struct cTESvcRef_009BFB9C
{
	cIGZUnknown *p;
	cTESvcRef_009BFB9C();    // 0x004D7B30
	~cTESvcRef_009BFB9C();   // 0x004D7B60
};

#pragma code_seg(".text$009BFB9C")
bool cGZWinTextEdit_009BFB9C::Init()
{
	if (!IsInitialized())
	{
		cGZWin::Init();
		if (!font.p)
		{
			cTEBtnSvc_009BFB9C *svc = RZGetTEBtnService_009BFB9C();
			if (svc)
			{
				uint32_t id = *(uint32_t *)((char *)this + 0x1a4);
				if (!id)
					id = 0x68963c4c;
				cTEIFont_009BFB9C *f = svc->GetFont(id);
				if (!f)
					f = svc->GetFont(0x68963c4c);
				((cIGZWinTextEditY_009BFB9C *)this)->if09((uint32_t)f);
			}
		}
		((cTEU32Res_009BFB9C *)&lines)->reserve(16);
		width160 = AvailW_009BFB9C();
		if (editFlags & 1)
			SetCursor(GetCursorManager()->GetCursor(3), false);
		if (IsVisible() && (editFlags & 0x40) && (editFlags & 1))
			SetBlinking_009BFB9C(true);
		mode = RZGetCodePage_009BFB9C();
		if (!ref28c)
		{
			cTESvcRef_009BFB9C svc;
			ref28c = svc.p;
			if (ref28c)
				ref28c->AddRef();
		}
		Fn9BF98B_009BFB9C();
	}
	return true;
}


#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
// improves: 009BFB9C
// cleaner: volatile and generator scaffolding replaced by plain C++ with real types
// submitted: ploppable-llama; model claude-opus-5-5
