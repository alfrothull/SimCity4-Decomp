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

// ---- f152: the two tab-strip window classes (iface at +0, cGZWin at +4).
// Class names are inferred. Out-of-line members of std::list<entry> are
// bound by address.
struct sAlloc152 { sAlloc152() {} };
struct cTabEntry152 { cRZString text; int32_t a14, a18, a1C, a20, id; };
struct cTabList152
{
	cTabList152(const sAlloc152 & = sAlloc152());   // 0x009D72C2
	~cTabList152();                                  // 0x009D7712
	void *node;
};

// iface of the first class (vtable 0xAE3A84, 13 slots)
class cIGZTabsA152 : public cIGZUnknown
{
public:
	virtual void T3() = 0; virtual void T4() = 0; virtual void T5() = 0;
	virtual void T6() = 0; virtual void T7() = 0; virtual void T8() = 0;
	virtual void T9() = 0; virtual void T10() = 0; virtual void T11() = 0;
	virtual void T12() = 0;
};

class cTabStrip152 : public cIGZTabsA152, public cGZWin
{
public:
	cTabStrip152();
	virtual void T3(); virtual void T4(); virtual void T5();
	virtual void T6(); virtual void T7(); virtual void T8();
	virtual void T9(); virtual void T10(); virtual void T11();
	virtual void T12();
// vtable 00AE3B28: 151 slots
	virtual bool QueryInterface(uint32_t iid, void **outPtr);  // [0] 009D6BDF thunk -4 cTabsP::QIP
	virtual uint32_t AddRef();  // [1] 009D6090 thunk -4 cGZWinBtn::AddRef; cGZTicker::AddRef; cGZWinB::AddRef
	virtual uint32_t Release();  // [2] 009D6098 thunk -4 cGZWinBtn::Release; cGZTicker::Release; cGZWinB::Release
	virtual bool Init();  // [4] 009D6E93 cTabsW::InitP
	virtual bool Shutdown();  // [5] 009D6C01 cTabsC::Shutdown
	virtual bool GZPaint();  // [88] 009D72DD cTabsW::PlotP
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);  // [134] 009D6F24 cTabsW::MouseDownP
	virtual ~cTabStrip152();  // [148] 009D7B87 thunk -4 cTabsP::DelDtorP

protected:
	cIGZUnknown *objImg;     // +0xDC
	uint32_t halfW;          // +0xE0
	uint32_t height;         // +0xE4
	cTabList152 entries;     // +0xE8
	int32_t gap;             // +0xEC
	void *objSel;            // +0xF0
	int32_t selIndex;        // +0xF4
	int32_t tabCount;        // +0xF8
};

inline cTabStrip152::~cTabStrip152() {}

#pragma code_seg(".text$009D774A")
cTabStrip152::cTabStrip152()
	: objImg(0), halfW(0), height(0), gap(5), objSel(0), selIndex(-1), tabCount(0)
{
}


// ---- second class: lists at +0xDC (entries) and +0xE0 (pointers)
struct cPtrList152
{
	cPtrList152(const sAlloc152 & = sAlloc152());   // 0x0093F7EB
	~cPtrList152();                                  // 0x0096EDBC
	void *node;
};

class cIGZTabsB152 : public cIGZUnknown
{
public:
	virtual void T3() = 0; virtual void T4() = 0; virtual void T5() = 0;
	virtual void T6() = 0; virtual void T7() = 0; virtual void T8() = 0;
	virtual void T9() = 0; virtual void T10() = 0; virtual void T11() = 0;
	virtual void T12() = 0; virtual void T13() = 0; virtual void T14() = 0;
};

class cTabWin2_152 : public cIGZTabsB152, public cGZWin
{
public:
	cTabWin2_152();
	virtual void T3(); virtual void T4(); virtual void T5();
	virtual void T6(); virtual void T7(); virtual void T8();
	virtual void T9(); virtual void T10(); virtual void T11();
	virtual void T12(); virtual void T13(); virtual void T14();
// vtable 00AE3D88: 151 slots
	virtual bool QueryInterface(uint32_t iid, void **outPtr);  // [0] 009D6CD4 thunk -4 cGZWinI::QueryInterface
	virtual uint32_t AddRef();  // [1] 009D6090 thunk -4 cGZWinBtn::AddRef; cGZTicker::AddRef; cGZWinB::AddRef
	virtual uint32_t Release();  // [2] 009D6098 thunk -4 cGZWinBtn::Release; cGZTicker::Release; cGZWinB::Release
	virtual bool Init();  // [4] 009D6CF6 cQW::InitQ
	virtual bool Shutdown();  // [5] 009D6D9C cGZWinI::Shutdown
	virtual bool GZPaint();  // [88] 009D7459
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);  // [134] 009D74F5
protected:
	cTabList152 texts;       // +0xDC
	cPtrList152 objs;        // +0xE0
	void *objE4;             // +0xE4
	void *objE8;             // +0xE8
	uint32_t uEC;            // +0xEC
	uint32_t uF0;            // +0xF0
	bool dirty;              // +0xF4
	uint32_t uF8;            // +0xF8
};

#pragma code_seg(".text$009D77CA")
cTabWin2_152::cTabWin2_152()
	: objE4(0), objE8(0), uEC(0), uF0(0), dirty(true), uF8(0)
{
	cGZWin::SetArea(0x10, 0x10, 0x20, 0x20);
}

#pragma code_seg()
