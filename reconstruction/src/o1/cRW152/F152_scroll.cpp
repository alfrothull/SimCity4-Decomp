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

// ---- f152: scrollbar-like window (class ID 0x4B42DA5D; cGZWin at +0, a
// 26-slot interface at +0xD8). Class names are inferred.
template <class T>
struct cRefHand152
{
	cRefHand152() : p(0) {}
	~cRefHand152() { if (p) p->Release(); }
	T *p;
};

struct cSync152
{
	cSync152();    // 0x00932C23
	~cSync152();   // 0x00932AFE
	uint8_t pad[0x28];
};

class cIGZScroll152 : public cIGZUnknown
{
public:
// vtable 00AE4020: 26 slots
	virtual void Slot003() = 0;  // [3] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot004() = 0;  // [4] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot005() = 0;  // [5] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot006() = 0;  // [6] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot007() = 0;  // [7] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual int32_t GetValue() const = 0;  // [8] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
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
	virtual void Slot023() = 0;  // [23] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot024() = 0;  // [24] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot025() = 0;  // [25] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
};

class cRW152 : public cGZWin, public cIGZScroll152
{
public:
	cRW152();
// vtable 00AE40F0: 151 slots
	virtual bool QueryInterface(uint32_t iid, void **outPtr);  // [0] 009D7D6A cRW::QIR
	virtual uint32_t AddRef();  // [1] 008FB729 cGZWinText::AddRef; cGZWinSpinner::AddRef; cGZWinSlider::AddRef
	virtual uint32_t Release();  // [2] 008FB72E cGZWinText::Release; cGZWinSpinner::Release; cGZWinSlider::Release
	virtual bool DoMessage(cGZMessage &msg);  // [3] 009D7F1D cRW::DoMessageR
	virtual bool Init();  // [4] 009D9537 cRW::InitR
	virtual bool Shutdown();  // [5] 009D8062 cRW::ShutdownR
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);  // [55] 009D8423 cRW::SetAreaR
	virtual bool GZPaint();  // [88] 009D86D9
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);  // [134] 009D918A cRW::MouseDownR
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);  // [136] 009D9303 cRW::MouseUpR
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);  // [138] 009D934D
	virtual bool GZOnMouseExit(cIGZWin *next);  // [142] 009D7EF3 cTickerH5::Clear7EF3
	virtual ~cRW152();  // [148] 009D951B cRW::DelDtorR
// vtable 00AE4088: 26 slots
	virtual void Slot003();  // [3] 0095BA6F cGZWinText::AsIGZWin; cGZWinSpinner::AsIGZWin; cGZWinSlider::AsIGZWin
	virtual void Slot004();  // [4] 009D7DB1 cAcc51F31::Set
	virtual void Slot005();  // [5] 009D7DD2 cAcc51F31::Get
	virtual void Slot006();  // [6] 009D7DE1
	virtual void Slot007();  // [7] 009D7E67 cAccF04F31::Get
	virtual int32_t GetValue() const;  // [8] 009D7E63 cRZString::Data; cRZString::ToChar; ?RefCount@cRZRefCount@nSGLGL@@UAEIXZ
	virtual void Slot009();  // [9] 009D7E75 cTickerH5::Set7E75
	virtual void Slot010();  // [10] 009C48C0 cGZWinLineInput::GetCaretPos; cGZWinSpinner::GetSpinnerType
	virtual void Slot011();  // [11] 009D7EA6 cTickerH5::Set7EA6
	virtual void Slot012();  // [12] 009D7ED7 cAccF0CF31::Get
	virtual void Slot013();  // [13] 009D848E cTickerH5::Set848E
	virtual void Slot014();  // [14] 009329A0 cRZCallbackTimer::GetPeriod
	virtual void Slot015();  // [15] 009D84D4 cAcc14F31::SetF14
	virtual void Slot016();  // [16] 00932A04 cRZCallbackTimer::GetInterval
	virtual void Slot017();  // [17] 009D84F3 cAcc14F31::SetF18
	virtual void Slot018();  // [18] 009D7EE5 cAccF18F31::Get
	virtual void Slot019();  // [19] 009D8512 cTickerH5::Set1C
	virtual void Slot020();  // [20] 009D8539 cGZThreadService::Slot13; cRZMessage2Standard::GetData4; cRZMessage2Standard::GetVoid4
	virtual void Slot021();  // [21] 009D853D cTickerH5::Set20
	virtual void Slot022();  // [22] 009D8564 cRZCallbackTimer::Unused12; cGZThreadService::Slot3; cGZWinOptGrp::Slot13
	virtual void Slot023();  // [23] 009D8568 cTickerH5::Set24
	virtual void Slot024();  // [24] 009D858F cGZCOMLibrary::GetHandle; cRZCOMDllDirector::GZCOM; cClass7DD9C9F2::GetValue24
	virtual void Slot025();  // [25] 009D8593 cTickerH5::GetPair3C
protected:
	int32_t pos;                   // +0xDC
	int32_t lo;                    // +0xE0
	int32_t hi;                    // +0xE4
	int32_t a10;                   // +0xE8
	int32_t a14;                   // +0xEC
	int32_t a18;                   // +0xF0
	cRefHand152<cIGZUnknown> hF4;  // +0xF4
	cRefHand152<cIGZUnknown> hF8;  // +0xF8
	cRefHand152<cIGZUnknown> hFC;  // +0xFC
	int32_t border;                // +0x100
	int32_t f104;
	int32_t f108;
	int32_t f10C;
	int32_t f110;
	int32_t f114;
	int32_t f118;
	int32_t thumbPos;              // +0x11C
	int32_t thumbSize;             // +0x120
	int32_t f124;
	uint8_t flags50;               // +0x128
	uint8_t vertical;              // +0x129
	uint8_t dir;                   // +0x12A
	uint8_t kind;                  // +0x12B
	cSync152 sync;                 // +0x12C
};

#pragma code_seg(".text$009D8004")
cRW152::~cRW152()
{
}

#pragma code_seg(".text$009D9445")
cRW152::cRW152()
	: pos(0), lo(0), hi(0x100), a10(0x10), a14(1), a18(1), border(0), f104(0), f108(0),
	  f10C(0), f110(0), thumbPos(0), thumbSize(1), flags50(0), vertical(1),
	  dir(0), kind(0)
{
	f114 = 0;
	f118 = 0;
	flags &= ~0x8000;
	cRW152::SetArea(0, 0, 0x20, 0x60);
}

#pragma code_seg()
