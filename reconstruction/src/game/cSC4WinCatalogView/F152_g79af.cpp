// (game code, /O2) f152: a window class of the game (iface at +0, cGZWin at +4;
// constructors 0x79AFF0 and 0x79B500; name inferred)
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

template <class T>
struct cRefHand152
{
	cRefHand152() : p(0) {}
	~cRefHand152() { if (p) p->Release(); }
	T *p;
};

void RZSTLFree(void *p);   // 0x0090CF63

struct cSync152
{
	cSync152();    // 0x00932C23
	~cSync152();   // 0x00932AFE
	uint8_t pad[0x28];
};

struct cVec152
{
	cVec152() : s(0), f(0), e(0) {}
	~cVec152() { if (s) RZSTLFree(s); }
	void *s, *f, *e;
};

struct sTail79AC00 { void Fn79AC00(); };   // 0x0079AC00 (on the cGZWin part)
struct sTail79A2E0 { void Fn79A2E0(); };   // 0x0079A2E0 (on the cGZWin part)

class cIGZWinH1 : public cIGZUnknown
{
public:
// vtable 00AB6A84: 8 slots
	virtual void Slot003() = 0;  // [3] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot004() = 0;  // [4] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot005() = 0;  // [5] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot006() = 0;  // [6] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot007() = 0;  // [7] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
};

class cWinG79AFF0 : public cIGZWinH1, public cGZWin
{
public:
	cWinG79AFF0();
	virtual ~cWinG79AFF0();
// vtable 00AB6AA8: 151 slots
	virtual bool QueryInterface(uint32_t iid, void **outPtr);  // [0] 0079A110 thunk -4
	virtual uint32_t AddRef();  // [1] 00762470 thunk -4
	virtual uint32_t Release();  // [2] 00762480 thunk -4
	virtual bool Init();  // [4] 0079A140
	virtual bool Shutdown();  // [5] 0079AC00
	virtual bool IsPointInWindowScreenCoordinates(int32_t x, int32_t y);  // [62] 0079A180
	virtual bool GZPaint();  // [88] 0079B0E0
	virtual bool IsPointInWindowWindowCoordinates(int32_t x, int32_t y);  // [121] 0079AE30
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);  // [134] 0079AF40
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);  // [136] 0079A1E0
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);  // [138] 0079AE90
	virtual bool GZOnMouseExit(cIGZWin *next);  // [142] 0079A1B0
// vtable 00AB6D04: 8 slots
	virtual void Slot003();  // [3] 005FD7E0 cSC4CitySituationAdvice::AsAdvice
	virtual void Slot004();  // [4] 0079AC60
	virtual void Slot005();  // [5] 0079AD00
	virtual void Slot006();  // [6] 0079B050
	virtual void Slot007();  // [7] 0079B080
protected:
	cRefHand152<cIGZUnknown> hDC;
	cRefHand152<cIGZUnknown> hE0;
	uint8_t padE4[0x118 - 0xE4];
	uint32_t f118;
	bool b11C, b11D;
	uint32_t f120, f124;
	cSync152 sync;
};

__forceinline cWinG79AFF0::~cWinG79AFF0()
{
	((sTail79AC00 *)(cGZWin *)this)->Fn79AC00();
}

class cIGZWinH2 : public cIGZUnknown
{
public:
// vtable 00AB6A28: 23 slots
	virtual void Slot003() = 0;  // [3] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot004() = 0;  // [4] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot005() = 0;  // [5] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot006() = 0;  // [6] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot007() = 0;  // [7] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot008() = 0;  // [8] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot009() = 0;  // [9] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot010() = 0;  // [10] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot011() = 0;  // [11] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot012() = 0;  // [12] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot013() = 0;  // [13] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot014() = 0;  // [14] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot015() = 0;  // [15] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot016() = 0;  // [16] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot017() = 0;  // [17] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot018() = 0;  // [18] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot019() = 0;  // [19] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot020() = 0;  // [20] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot021() = 0;  // [21] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot022() = 0;  // [22] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
};

class cWinG79B500 : public cIGZWinH2, public cGZWin
{
public:
	cWinG79B500();
	virtual ~cWinG79B500();
// vtable 00AB6D88: 151 slots
	virtual bool QueryInterface(uint32_t iid, void **outPtr);  // [0] 0079A080 thunk -4
	virtual uint32_t AddRef();  // [1] 00762470 thunk -4
	virtual uint32_t Release();  // [2] 00762480 thunk -4
	virtual bool DoMessage(cGZMessage &msg);  // [3] 0079A760
	virtual bool Init();  // [4] 0079A280
	virtual bool Shutdown();  // [5] 0079A2E0
	virtual bool GZPaint();  // [88] 0079AA70
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);  // [136] 0079A940
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);  // [138] 0079BA40
	virtual bool GZOnMouseWheel(int32_t x, int32_t z, uint32_t flags, int32_t delta);  // [139] 0079A9F0
	virtual bool GZOnMouseExit(cIGZWin *next);  // [142] 0079BAA0
// vtable 00AB6D28: 23 slots
	virtual void Slot003();  // [3] 005FD7E0 cSC4CitySituationAdvice::AsAdvice
	virtual void Slot004();  // [4] 0079B7B0
	virtual void Slot005();  // [5] 00505AA0 ?BeginScene@cNullDevice7@nSGLDX7@@UAGJXZ; ?EndScene@cNullDevice7@nSGLDX7@@UAGJXZ; ?BeginStateBlock@cNullDevice7@nSGLDX7@@UAGJXZ
	virtual void Slot006();  // [6] 0079A3F0
	virtual void Slot007();  // [7] 0079A5E0
	virtual void Slot008();  // [8] 0079A600
	virtual void Slot009();  // [9] 0079A820
	virtual void Slot010();  // [10] 0079A850
	virtual void Slot011();  // [11] 0079B640
	virtual void Slot012();  // [12] 0079A0E0
	virtual void Slot013();  // [13] 0079A620
	virtual void Slot014();  // [14] 0079B580
	virtual void Slot015();  // [15] 0079A7D0
	virtual void Slot016();  // [16] 0079A660
	virtual void Slot017();  // [17] 007624D0 cGfxDriverBase::a14
	virtual void Slot018();  // [18] 0079A430
	virtual void Slot019();  // [19] 0079A480
	virtual void Slot020();  // [20] 0079A8A0
	virtual void Slot021();  // [21] 0079A510
	virtual void Slot022();  // [22] 0079A380
protected:
	cVec152 vec;                  // +0xDC
	uint32_t fE8, fEC;
	int32_t fF0, fF4;
	uint8_t padF8[0x104 - 0xF8];
	cRefHand152<cIGZUnknown> h104;
	cRefHand152<cIGZUnknown> h108;
	cRefHand152<cIGZUnknown> h10C;
	cSync152 sync;                // +0x110
	uint32_t f138, f13C;
};

#pragma code_seg(".text$0079AFF0")
cWinG79AFF0::cWinG79AFF0()
	: f118(0), b11C(false), b11D(false), f120(0), f124(0)
{
}

#pragma code_seg(".text$0079B500")
cWinG79B500::cWinG79B500()
	: fE8(0), fEC(0), fF0(-1), fF4(-1), f138(0), f13C(0)
{
}

#pragma code_seg(".text$0079B5B0")
cWinG79B500::~cWinG79B500()
{
	((sTail79A2E0 *)(cGZWin *)this)->Fn79A2E0();
}

#pragma code_seg()
