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

// ---- f152: window class with a 20-slot interface at +0xD8 (constructor 0x9CD842,
// destructor 0x9CD1B2; class name inferred)
class cIGZWinB152 : public cIGZUnknown
{
public:
// vtable 00AE2300: 20 slots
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
	virtual bool Slot017(const int32_t *a) = 0;
	virtual void Slot018() = 0;  // [18] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot019() = 0;  // [19] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
};

class cWinB152 : public cGZWin, public cIGZWinB152
{
public:
	cWinB152();
// vtable 00AE20A0: 151 slots
	virtual bool QueryInterface(uint32_t iid, void **outPtr);  // [0] 009CD1D2 B9cd1d2::QI
	virtual uint32_t AddRef();  // [1] 008FB729 cGZWinText::AddRef; cGZWinSpinner::AddRef; cGZWinSlider::AddRef
	virtual uint32_t Release();  // [2] 008FB72E cGZWinText::Release; cGZWinSpinner::Release; cGZWinSlider::Release
	virtual bool DoMessage(cGZMessage &msg);  // [3] 009CD718 cGZWinB::DoMessage
	virtual bool GZPaint();  // [88] 009CD1FF
	virtual uint32_t GetFillColor();  // [103] 009CD429
	virtual void GetFillColor(uint8_t &red, uint8_t &green, uint8_t &blue);  // [104] 009CD42E
	virtual void SetFillColor(uint32_t color);  // [106] 009CD41F
	virtual void SetFillColor(uint8_t red, uint8_t green, uint8_t blue);  // [107] 009CD424
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);  // [130] 009CD75C cClass478D1E6F::GZOnKeyDown
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);  // [131] 009CD789 cClass478D1E6F::GZOnKeyUp
	virtual ~cWinB152();  // [148] 009CD6FC
// vtable 00AE2050: 20 slots
	virtual void Slot003();  // [3] 0095BA6F cGZWinText::AsIGZWin; cGZWinSpinner::AsIGZWin; cGZWinSlider::AsIGZWin
	virtual void Slot004();  // [4] 00999FF6
	virtual void Slot005();  // [5] 0099A001
	virtual void Slot006();  // [6] 0099A00C
	virtual void Slot007();  // [7] 0099A017
	virtual void Slot008();  // [8] 009CD433
	virtual void Slot009();  // [9] 009CD46F
	virtual void Slot010();  // [10] 009CD603
	virtual void Slot011();  // [11] 009CD671
	virtual void Slot012();  // [12] 009CD300
	virtual void Slot013();  // [13] 009CD40A
	virtual void Slot014();  // [14] 009CD40F
	virtual void Slot015();  // [15] 009CD492
	virtual void Slot016();  // [16] 009CD563
	virtual bool Slot017(const int32_t *a);
	virtual void Slot018();  // [18] 009CD6E0
	virtual void Slot019();  // [19] 009CD6EC
protected:
	uint8_t b0DC, b0DD;
	uint32_t f0E0, f0E4, f0E8, f0EC;
};

#pragma code_seg(".text$009CD7B6")
bool cWinB152::Slot017(const int32_t *a)
{
	if (b0DC)
	{
		cRZRect r;
		GetArea(r);
		switch (b0DC)
		{
		case 1:
			goto clamp;
		case 2:
			goto clamp;
		case 3:
			r.right = a[2];
			goto clamp;
		case 4:
			r.bottom = a[3];
			goto clamp;
		case 5:
			r.left = a[0];
			r.right = a[2];
			goto clamp;
		case 6:
			goto clamp;
		default:
			return false;
		}
	clamp:
		if (r.bottom < r.top)
			r.bottom = r.top;
		if (r.right < r.left)
			r.right = r.left;
		SetArea(r.left, r.top, r.right, r.bottom);
	}
	return true;
}

#pragma code_seg()
