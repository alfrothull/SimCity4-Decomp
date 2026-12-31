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

class cIGZScheduler_009BF3E0;
typedef void (__cdecl *TimerFunc)(void *arg);
class cRZCallbackTimer_009BF3E0
{
public:
	cRZCallbackTimer_009BF3E0();   // 0x00932C23
	virtual ~cRZCallbackTimer_009BF3E0();
	virtual bool SetPeriod_009BF3E0(uint32_t period);
	virtual bool GetPeriod_009BF3E0(uint32_t *out);
	virtual bool SetInterval_009BF3E0(uint32_t interval);
	virtual bool GetInterval_009BF3E0(uint32_t *out);
	virtual bool StartPeriodic(uint32_t interval, cIGZUnknown *userObj);
	virtual bool StartOneShot_009BF3E0(uint32_t delay, cIGZUnknown *userObj);
	virtual bool Stop_009BF3E0();
	virtual bool IsRunning_009BF3E0();
	virtual bool SetCallback_009BF3E0(TimerFunc func, void *arg);
	virtual bool SetCallback2_009BF3E0(TimerFunc func, void *arg);
	virtual bool SetEnabled_009BF3E0(bool enable);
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
	cIGZScheduler_009BF3E0 *scheduler;
	cIGZUnknown *userObj;
};


struct cTEColor_009BF3E0
{
	cTEColor_009BF3E0() : value(0xFF000000) {}   // 0x008FE5AC
	uint32_t value;
};

struct cTEPtrVec_009BF3E0
{
	cTEPtrVec_009BF3E0() : start(0), finish(0), endOfStorage_009BF3E0(0) {}
	uint32_t *start, *finish, *endOfStorage_009BF3E0;
};

// (std::string's layout in this build: three pointers; calls bound by address)
struct cTEStr_009BF3E0
{
	void erase(uint32_t pos, uint32_t n);   // 0x004425C0
	cTEStr_009BF3E0 &insert(uint32_t pos, const cTEStr_009BF3E0 *s);   // 0x0044D330
	cTEStr_009BF3E0 &assign(const char *first, const char *last);   // 0x0044D3A0
	cTEStr_009BF3E0 &append(const char *p, uint32_t n);   // 0x004D8650
	void push_back(char c);   // 0x00417A70
	bool empty() const { return start == finish; }
	uint32_t size() const { return finish - start; }
	char *start, *finish, *endOfStorage_009BF3E0;
};
struct cTEVBase_009BF3E0 { virtual void v0_009BF3E0(); };
void __cdecl RZSTLFree_009BF3E0(void *p);   // 0x0090CF63
// (a temporary string whose destructor is inline and leaves its vptr alone)
struct cTETmpStr_009BF3E0
{
	void *vptr;
	cTETmpStr_009BF3E0(char c, uint32_t count);   // 0x004D7ED0
	~cTETmpStr_009BF3E0() { if (start) RZSTLFree_009BF3E0(start); }
	char *start, *finish, *endOfStorage_009BF3E0;
	uint32_t refCount;
};
class cMsgStr_009BF3E0 : public cTEVBase_009BF3E0, public cTEStr_009BF3E0
{
public:
	cMsgStr_009BF3E0();   // 0x00578390 (a cRZString)
	cMsgStr_009BF3E0(const cMsgStr_009BF3E0 &s, uint32_t pos, uint32_t n);   // 0x00408BE0
	~cMsgStr_009BF3E0();   // 0x00414250
	cMsgStr_009BF3E0 &operator=(const cTETmpStr_009BF3E0 &src);   // 0x00424380
	uint32_t refCount;
};
class cIGZKbdX_009BF3E0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsKeyDown_009BF3E0(uint32_t vk);   // 3
};
bool __cdecl RZIsLeadByte_009BF3E0(uint8_t ch, int32_t mode);   // 0x009108B4
uint32_t __cdecl RZFollowByteCount_009BF3E0(char ch, int32_t mode);   // 0x009108ED
struct cTESel_009BF3E0 { uint32_t v[5]; };

// one undo/redo record (0x3C bytes)
struct cTEElem_009BF3E0
{
	cTEElem_009BF3E0();   // 0x009BE9CE
	cTEElem_009BF3E0(const cTEElem_009BF3E0 &other);   // 0x009BF530
	cTEElem_009BF3E0 &operator=(const cTEElem_009BF3E0 &other);   // 0x009BFF03
	cTEElem_009BF3E0 *CopyCtorCall_009BF3E0(const cTEElem_009BF3E0 &other);   // 0x009BF530 (call alias)
	bool hasErase;       // +0
	int32_t erasePos;    // +4
	int32_t eraseLen;    // +8
	bool hasInsert;      // +0xC
	int32_t insertPos;   // +0x10
	cMsgStr_009BF3E0 insertText;  // +0x14
	cTESel_009BF3E0 sel;          // +0x28
	cTEElem_009BF3E0 *Dtor_009BF3E0(int flags);   // 0x009BE9AF
};

struct cTETag_009BF3E0 {};
cTEElem_009BF3E0 * __cdecl TECopyPtrs_009BF3E0(cTEElem_009BF3E0 *first, cTEElem_009BF3E0 *last, cTEElem_009BF3E0 *result, const cTETag_009BF3E0 &tag, int *dist);   // 0x009C017D
cTEElem_009BF3E0 * __cdecl TECopy_009BF3E0(cTEElem_009BF3E0 *first, cTEElem_009BF3E0 *last, cTEElem_009BF3E0 *result, const cTETag_009BF3E0 &tag);   // 0x009C04AE
cTEElem_009BF3E0 * __cdecl TEUCopy_009BF3E0(cTEElem_009BF3E0 *first, cTEElem_009BF3E0 *last, cTEElem_009BF3E0 *dest, const cTETag_009BF3E0 &tag);   // 0x009BFA92
cTEElem_009BF3E0 * __cdecl TEUFill_009BF3E0(cTEElem_009BF3E0 *dest, uint32_t n, const cTEElem_009BF3E0 &value, const cTETag_009BF3E0 &tag);   // 0x009BFABB
struct cTEAlloc_009BF3E0 { cTEElem_009BF3E0 *allocate(uint32_t n); };   // 0x009BDE3E
uint32_t __cdecl NextCharLenB_009BF3E0(const char *p, uint32_t remaining, int32_t mode);   // 0x009106A9
struct cTEWork_009BF3E0 : cTEVBase_009BF3E0, cTEStr_009BF3E0 { cTEWork_009BF3E0();  ~cTEWork_009BF3E0() { if (start) RZSTLFree_009BF3E0(start); } uint32_t refCount; };   // ctor 0x00578390

struct cTEU32Vec_009BF3E0
{
	void Resize(uint32_t n, const uint32_t &v);   // 0x006BDF10
	void Resize1(uint32_t n);   // 0x00423DB0
	void EraseRange(uint32_t *first, uint32_t *last);   // 0x0040E490
	uint32_t *start, *finish, *eos;
};
template<int N> struct Idx_009BF3E0 {};
template<int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009BF3E0<N>) = 0; };
template<> struct Fill<0> {};
template<int N> struct FillU_009BF3E0 : FillU_009BF3E0<N - 1> { virtual void f(Idx_009BF3E0<N>) = 0; };
template<> struct FillU_009BF3E0<3> : cIGZUnknown {};
struct cTEFontW_009BF3E0 : FillU_009BF3E0<41> { virtual uint32_t WrapLine(const char *p, uint32_t n, uint32_t width, uint32_t a, uint32_t b) = 0; };
void * __cdecl RZSTLAlloc_009BF3E0(uint32_t n);   // 0x0090CF54
void __cdecl TEDestroyRange_009BF3E0(cTEElem_009BF3E0 *first, cTEElem_009BF3E0 *last);   // 0x009BF518
void __cdecl TEDestroy_009BF3E0(cTEElem_009BF3E0 *first, cTEElem_009BF3E0 *last, const cTETag_009BF3E0 &tag);   // 0x009BEA0D

struct cTEVec_009BF3E0
{
	cTEVec_009BF3E0() : start(0), finish(0), endOfStorage_009BF3E0(0) {}
	void push_back(const cTEElem_009BF3E0 &x);   // 0x009C0145
	cTEElem_009BF3E0 *erase(cTEElem_009BF3E0 *first, cTEElem_009BF3E0 *last);   // 0x009C04CB
	void InsertOverflow_009BF3E0(cTEElem_009BF3E0 *pos, const cTEElem_009BF3E0 &x, const cTETag_009BF3E0 &tag, uint32_t n, bool atEnd);   // 0x009BFE4B
	void Free();   // 0x009BFA74
	uint32_t size() const { return finish - start; }
	bool empty() const { return start == finish; }
	cTEElem_009BF3E0 &back() { return *(finish - 1); }
	cTEElem_009BF3E0 *begin() { return start; }
	cTEElem_009BF3E0 *end() { return finish; }
	cTEElem_009BF3E0 *start, *finish, *endOfStorage_009BF3E0;
};

class cIGZWinTextEditY_009BF3E0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void if03_009BF3E0() = 0;
	virtual void if04_009BF3E0() = 0;
	virtual void if05_009BF3E0() = 0;
	virtual void if06_009BF3E0() = 0;
	virtual void if07_009BF3E0() = 0;
	virtual void if08_009BF3E0() = 0;
	virtual void if09_009BF3E0() = 0;
	virtual void if10_009BF3E0() = 0;
	virtual void if11_009BF3E0() = 0;
	virtual void if12_009BF3E0() = 0;
	virtual void if13_009BF3E0() = 0;
	virtual void if14_009BF3E0() = 0;
	virtual void if15_009BF3E0() = 0;
	virtual void if16_009BF3E0() = 0;
	virtual void if17_009BF3E0() = 0;
	virtual void if18_009BF3E0() = 0;
	virtual void if19_009BF3E0() = 0;
	virtual void if20_009BF3E0() = 0;
	virtual void if21_009BF3E0() = 0;
	virtual void if22_009BF3E0() = 0;
	virtual void if23_009BF3E0() = 0;
	virtual void if24_009BF3E0() = 0;
	virtual void if25_009BF3E0() = 0;
	virtual void if26_009BF3E0() = 0;
	virtual void if27_009BF3E0() = 0;
	virtual void if28_009BF3E0() = 0;
	virtual void if29_009BF3E0() = 0;
	virtual void if30_009BF3E0() = 0;
	virtual void if31_009BF3E0() = 0;
	virtual void if32_009BF3E0() = 0;
	virtual void if33_009BF3E0() = 0;
	virtual void if34_009BF3E0() = 0;
	virtual void if35_009BF3E0() = 0;
	virtual void if36_009BF3E0() = 0;
	virtual void if37_009BF3E0() = 0;
	virtual void if38_009BF3E0() = 0;
	virtual void if39_009BF3E0() = 0;
	virtual void if40_009BF3E0() = 0;
	virtual void if41_009BF3E0() = 0;
	virtual void if42_009BF3E0() = 0;
	virtual void if43_009BF3E0() = 0;
	virtual void if44_009BF3E0() = 0;
	virtual void if45_009BF3E0() = 0;
	virtual void if46_009BF3E0() = 0;
	virtual void if47_009BF3E0() = 0;
	virtual void if48_009BF3E0() = 0;
	virtual void if49_009BF3E0() = 0;
	virtual void if50_009BF3E0() = 0;
	virtual void if51_009BF3E0() = 0;
	virtual void if52_009BF3E0() = 0;
	virtual void if53_009BF3E0() = 0;
	virtual void if54_009BF3E0() = 0;
	virtual void if55_009BF3E0() = 0;
	virtual void if56_009BF3E0() = 0;
	virtual void if57_009BF3E0() = 0;
	virtual void if58_009BF3E0() = 0;
	virtual void if59_009BF3E0() = 0;
	virtual void if60_009BF3E0() = 0;
	virtual void if61_009BF3E0() = 0;
	virtual void if62_009BF3E0() = 0;
	virtual void if63_009BF3E0() = 0;
	virtual void if64_009BF3E0() = 0;
	virtual void if65_009BF3E0() = 0;
	virtual void if66_009BF3E0() = 0;
	virtual void if67_009BF3E0() = 0;
	virtual void if68_009BF3E0() = 0;
	virtual void if69_009BF3E0() = 0;
	virtual void if70_009BF3E0() = 0;
	virtual void if71_009BF3E0() = 0;
	virtual void if72_009BF3E0() = 0;
	virtual void if73_009BF3E0() = 0;
	virtual void if74_009BF3E0() = 0;
	virtual void if75_009BF3E0() = 0;
	virtual void if76_009BF3E0() = 0;
	virtual void if77_009BF3E0() = 0;
	virtual void if78_009BF3E0() = 0;
	virtual void if79_009BF3E0() = 0;
	virtual void if80_009BF3E0() = 0;
	virtual void if81_009BF3E0() = 0;
	virtual void if82_009BF3E0() = 0;
	virtual bool Undo_009BF3E0() = 0;
	virtual bool Redo_009BF3E0() = 0;
	virtual void if85_009BF3E0() = 0;
	virtual void if86_009BF3E0() = 0;
	virtual void if87_009BF3E0() = 0;
	virtual void if88_009BF3E0() = 0;
	virtual void if89_009BF3E0() = 0;
};

class cGZWinTextEdit_009BF3E0 : public cGZWin, public cIGZWinTextEditY_009BF3E0
{
public:
	cGZWinTextEdit_009BF3E0(uint32_t id);   // 0x009C01AF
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
	virtual ~cGZWinTextEdit_009BF3E0();
	virtual void if03_009BF3E0();
	virtual void if04_009BF3E0();
	virtual void if05_009BF3E0();
	virtual void if06_009BF3E0();
	virtual void if07_009BF3E0();
	virtual void if08_009BF3E0();
	virtual void if09_009BF3E0();
	virtual void if10_009BF3E0();
	virtual void if11_009BF3E0();
	virtual void if12_009BF3E0();
	virtual void if13_009BF3E0();
	virtual void if14_009BF3E0();
	virtual void if15_009BF3E0();
	virtual void if16_009BF3E0();
	virtual void if17_009BF3E0();
	virtual void if18_009BF3E0();
	virtual void if19_009BF3E0();
	virtual void if20_009BF3E0();
	virtual void if21_009BF3E0();
	virtual void if22_009BF3E0();
	virtual void if23_009BF3E0();
	virtual void if24_009BF3E0();
	virtual void if25_009BF3E0();
	virtual void if26_009BF3E0();
	virtual void if27_009BF3E0();
	virtual void if28_009BF3E0();
	virtual void if29_009BF3E0();
	virtual void if30_009BF3E0();
	virtual void if31_009BF3E0();
	virtual void if32_009BF3E0();
	virtual void if33_009BF3E0();
	virtual void if34_009BF3E0();
	virtual void if35_009BF3E0();
	virtual void if36_009BF3E0();
	virtual void if37_009BF3E0();
	virtual void if38_009BF3E0();
	virtual void if39_009BF3E0();
	virtual void if40_009BF3E0();
	virtual void if41_009BF3E0();
	virtual void if42_009BF3E0();
	virtual void if43_009BF3E0();
	virtual void if44_009BF3E0();
	virtual void if45_009BF3E0();
	virtual void if46_009BF3E0();
	virtual void if47_009BF3E0();
	virtual void if48_009BF3E0();
	virtual void if49_009BF3E0();
	virtual void if50_009BF3E0();
	virtual void if51_009BF3E0();
	virtual void if52_009BF3E0();
	virtual void if53_009BF3E0();
	virtual void if54_009BF3E0();
	virtual void if55_009BF3E0();
	virtual void if56_009BF3E0();
	virtual void if57_009BF3E0();
	virtual void if58_009BF3E0();
	virtual void if59_009BF3E0();
	virtual void if60_009BF3E0();
	virtual void if61_009BF3E0();
	virtual void if62_009BF3E0();
	virtual void if63_009BF3E0();
	virtual void if64_009BF3E0();
	virtual void if65_009BF3E0();
	virtual void if66_009BF3E0();
	virtual void if67_009BF3E0();
	virtual void if68_009BF3E0();
	virtual void if69_009BF3E0();
	virtual void if70_009BF3E0();
	virtual void if71_009BF3E0();
	virtual void if72_009BF3E0();
	virtual void if73_009BF3E0();
	virtual void if74_009BF3E0();
	virtual void if75_009BF3E0();
	virtual void if76_009BF3E0();
	virtual void if77_009BF3E0();
	virtual void if78_009BF3E0();
	virtual void if79_009BF3E0();
	virtual void if80_009BF3E0();
	virtual void if81_009BF3E0();
	virtual void if82_009BF3E0();
	virtual bool Undo_009BF3E0();
	virtual bool Redo_009BF3E0();
	virtual void if85_009BF3E0();
	virtual void if86_009BF3E0();
	virtual void if87_009BF3E0();
	virtual void if88_009BF3E0();
	virtual void if89_009BF3E0();
	bool AddUndoInsertion_009BF3E0(const cTESel_009BF3E0 *sel, uint32_t pos, uint32_t unused, uint32_t len, const char *text, uint32_t textLen);   // 0x009C068D
	bool AddUndoDeletion_009BF3E0(const cTESel_009BF3E0 *sel, uint32_t pos, const char *text, uint32_t len);   // 0x009C075F
	bool InsertText_009BF3E0(const cMsgStr_009BF3E0 *text);   // 0x009C07E1
	void Fn9BF98B_009BF3E0();   // 0x009BF98B
	void Fn9BE302_009BF3E0();   // 0x009BE302
	void RebuildLines(uint32_t startLine);   // 0x009BF3E0
	void Fn9BD003_009BF3E0();   // 0x009BD003
	void EnsureLine0_009BF3E0();   // 0x009BE9ED
	void SetLineStart_009BF3E0(uint32_t off, uint32_t idx);   // 0x009BF2E5
	uint32_t StripNewlines_009BF3E0(char *buf, uint32_t *len);   // 0x009BF335
	virtual bool InitializeMemberVariables_009BF3E0(uint32_t id);   // 151
	virtual bool ScrollLeft_009BF3E0();   // 152
	virtual bool ScrollRight_009BF3E0();   // 153
	virtual void IncrementInsertionPositionByComposedCharacter_009BF3E0(int32_t delta);   // 154
	virtual bool KidCheck_009BF3E0(uint32_t idx);   // 155
protected:
	cMsgStr_009BF3E0 text;                   // +0xDC
	cRZString textB;                // +0xF0
	uint8_t pad104[4];              // +0x104
	std::vector<uint32_t> lines;                // +0x108
	cTESel_009BF3E0 sel;                     // +0x114
	uint32_t editFlags;             // +0x128
	int32_t mode;                   // +0x12C
	cMsgStr_009BF3E0 textC;                  // +0x130
	cRZString textD;                // +0x144
	uint8_t pad158[8];
	int32_t width160;               // +0x160
	uint8_t pad164[0x184 - 0x164];
	uint32_t maxUndo;               // +0x184
	std::vector<cTEElem_009BF3E0> undoList;                // +0x188
	std::vector<cTEElem_009BF3E0> redoList;                // +0x194
	cRZAutoRefCount<cTEFontW_009BF3E0> font;  // +0x1A0
	uint8_t pad1a4[4];
	cTEColor_009BF3E0 colors[9];             // +0x1A8
	uint8_t pad1cc[0x208 - 0x1cc];
	cRZTimer spinTimer;           // +0x208
	uint8_t pad220[0x22c - 0x220];
	cRZCallbackTimer_009BF3E0 timerA;        // +0x22C
	cRZCallbackTimer_009BF3E0 timerB;        // +0x254
};

#pragma code_seg(".text$009BF3E0")
void cGZWinTextEdit_009BF3E0::RebuildLines(uint32_t startLine)
{
	if (font)
	{
		cTEU32Vec_009BF3E0 *vec = (cTEU32Vec_009BF3E0 *)&lines;
		if (startLine > lines.size() + 1)
			startLine = 0;
		if (text.empty())
		{
			vec->EraseRange(vec->start, lines.end());
			sel.v[2] = 0;
			sel.v[1] = 0;
			sel.v[0] = 0;
			return;
		}
		const char *p;
		if (startLine > 0)
			p = text.start + lines[startLine];
		else
		{
			if (lines.empty())
				EnsureLine0_009BF3E0();
			p = text.start;
		}
		const char *end = text.start + text.size();
		uint32_t line = startLine + 1;
		while (p < end)
		{
			uint32_t n;
			if (width160 && !(editFlags & 0x200))
			{
				if (editFlags & 2)
					n = font->WrapLine(p, end - p, width160, 0, 2);
				else
				{
					const char *q = p;
					while (q < end && *q != 0xA)
						q++;
					if (q != end && *q == 0xA)
						q++;
					n = q - p;
				}
			}
			else
				n = end - p;
			p += n;
			if (p >= end && p[-1] != 0xA)
				break;
			line++;
			SetLineStart_009BF3E0(n, line);
		}
		if (line != lines.size())
			vec->Resize1(line);
	}
}

#pragma code_seg()
// submitted: noratheexplora
