// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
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

#include <vector>

// ---- a colour-outlined window (name inferred), laid out as cIGZWinB (+0), cGZWin (+4)
// vtables 0xAE1A28 (interface base), 0xAE1A78 (interface), 0xAE1AC8 (window)
class cIGZFontService : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual void S5() = 0; virtual void S6() = 0; virtual void S7() = 0; virtual void S8() = 0;
	virtual void S9() = 0; virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0;
	virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0;
	virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0; virtual void S20() = 0;
	virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0; virtual void S24() = 0;
	virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0; virtual void S28() = 0;
	virtual void S29() = 0; virtual void S30() = 0;
	virtual void DefaultColor4(int32_t id, int32_t &red, int32_t &green, int32_t &blue) = 0;   // slot 31
	virtual uint32_t DefaultColor1(int32_t id) = 0;   // slot 32
};
cIGZFontService *RZGetFontService();   // 0x00913C72

struct cPoint2 { cPoint2(); int32_t x, y; };   // ctor 0x00441A50

// (a 4-byte element with out-of-line copy, assignment and destructor)
typedef std::list<int> cItem;

class cIGZWinB : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void SetStyle(uint32_t style) = 0;   // slot 3
	virtual uint32_t GetStyle() = 0;
	virtual void SetColor(int32_t index, uint8_t red, uint8_t green, uint8_t blue) = 0;
	virtual void GetColor(int32_t index, uint8_t &red, uint8_t &green, uint8_t &blue) = 0;
	virtual uint32_t GetColor0Native() = 0;
	virtual void SetFillColor(uint32_t color) = 0;
	virtual void SetColor1Native(uint32_t color) = 0;
	virtual uint32_t GetColor1Native() = 0;
	virtual uint32_t GetColor2Native() = 0;
	virtual void SetColor2Native(uint32_t color) = 0;
	virtual void Slot13() = 0;
	virtual void AutoSize(bool grow) = 0;
	virtual void GetRect(cRZRect *out) = 0;
	virtual int32_t GetPointCount() = 0;
	virtual bool GetPoints(cPoint2 *out) = 0;
	virtual cIGZWin *AsIGZWin() = 0;
};

class cGZWinB : public cIGZWinB, public cGZWin
{
public:
	cGZWinB();
	virtual bool DoMessage(cGZMessage &msg);   // 0x009CD718 (override; not matched yet)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual void SetFillColor(uint32_t color);
	virtual bool GZPaint();
	virtual ~cGZWinB();
	virtual void SetStyle(uint32_t newStyle);
	virtual uint32_t GetStyle();
	virtual void SetColor(int32_t index, uint8_t red, uint8_t green, uint8_t blue);
	virtual void GetColor(int32_t index, uint8_t &red, uint8_t &green, uint8_t &blue);
	virtual uint32_t GetColor0Native();
	virtual void SetColor1Native(uint32_t color);
	virtual uint32_t GetColor1Native();
	virtual uint32_t GetColor2Native();
	virtual void SetColor2Native(uint32_t color);
	virtual void Slot13();
	virtual void AutoSize(bool grow);
	virtual void GetRect(cRZRect *out);
	virtual int32_t GetPointCount();
	virtual bool GetPoints(cPoint2 *out);
	virtual cIGZWin *AsIGZWin();
	void ResetItems();   // 0x009CBE10
	void BuildItems();   // 0x009CBEEE
	bool SetPointsImpl(int32_t n, const cPoint2 *pts, bool autosize, bool shrink);   // 0x009CC050 (slot 13)

protected:
	uint32_t style;        // +0xDC
	uint32_t color1;       // +0xE0 (0xFFrrggbb)
	uint32_t color2;       // +0xE4
	int32_t pointCount;    // +0xE8
	cPoint2 *points;       // +0xEC
	bool built;            // +0xF0
	cRZRect rect;          // +0xF4
	std::vector<cItem> items;   // +0x104
};

template class std::vector<cItem>;
template void std::fill(cItem *, cItem *, const cItem &);
// @place 009CB959 ??4?$list@HV?$allocator@H@_STL@@@_STL@@QAEAAV01@ABV01@@Z
// @place 009CB9C1 ??$fill@PAV?$list@HV?$allocator@H@_STL@@@_STL@@V12@@_STL@@YAXPAV?$list@HV?$allocator@H@_STL@@@0@0ABV10@@Z
// @place 009CBA0D ??$__uninitialized_fill_n@PAV?$list@HV?$allocator@H@_STL@@@_STL@@IV12@@_STL@@YAPAV?$list@HV?$allocator@H@_STL@@@0@PAV10@IABV10@ABU__false_type@0@@Z
// @place 009CBA35 ??$__copy_backward@PAV?$list@HV?$allocator@H@_STL@@@_STL@@PAV12@H@_STL@@YAPAV?$list@HV?$allocator@H@_STL@@@0@PAV10@00ABUrandom_access_iterator_tag@0@PAH@Z
// @place 009CBAAA ??$__copy_ptrs@PAV?$list@HV?$allocator@H@_STL@@@_STL@@PAV12@@_STL@@YAPAV?$list@HV?$allocator@H@_STL@@@0@PAV10@00ABU__false_type@0@@Z
// @place 009CBA81 ??$__uninitialized_copy@PAV?$list@HV?$allocator@H@_STL@@@_STL@@PAV12@@_STL@@YAPAV?$list@HV?$allocator@H@_STL@@@0@PAV10@00ABU__false_type@0@@Z
// @place 009CBAAA ??$__copy_backward_ptrs@PAV?$list@HV?$allocator@H@_STL@@@_STL@@PAV12@@_STL@@YAPAV?$list@HV?$allocator@H@_STL@@@0@PAV10@00ABU__false_type@0@@Z
// @place 009CBAC7 ??$uninitialized_fill_n@PAV?$list@HV?$allocator@H@_STL@@@_STL@@IV12@@_STL@@YAPAV?$list@HV?$allocator@H@_STL@@@0@PAV10@IABV10@@Z
// @place 009CBD26 ?_M_fill_insert@?$vector@V?$list@HV?$allocator@H@_STL@@@_STL@@V?$allocator@V?$list@HV?$allocator@H@_STL@@@_STL@@@2@@_STL@@QAEXPAV?$list@HV?$allocator@H@_STL@@@2@IABV32@@Z
