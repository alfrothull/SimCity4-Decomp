// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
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
#include "cRZTimer.h"
#include "models/RZSysServPtr.h"
#include "cIGZFont.h"
#include "cIGZWinSpinner.h"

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

#pragma warning(disable: 4716)

// ---- cGZWinSpinner (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

struct cFontColor
{
	cFontColor() : value(0xFF000000) {}
	uint32_t value;
};

// (the draw service: slot 5 looks up a font by ID)
class cIGZFontService : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZFont *GetFont(uint32_t id) = 0;   // slot 5
	virtual void Unused06() = 0;
	virtual cIGZBuffer *GetImage(uint32_t id, int32_t flag) = 0;   // slot 7
};

cIGZFontService *RZGetFontService();   // 0x00913C72 (the draw service)

template <class T>
class cRZAutoRefCountA : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

class cGZWinSpinner : public cGZWin, public cIGZWinSpinner
{
public:
	cGZWinSpinner();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual bool GZPaint();
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnCaptureChanged(cIGZWin *oldCapture, cIGZWin *newCapture);
	virtual ~cGZWinSpinner();
	virtual cIGZWin *AsIGZWin();
	virtual bool SetSpinnerType(int32_t type);
	virtual bool GetSpinnerType(int32_t *type);
	virtual bool SetSpinnerFlag(int32_t flag, bool enabled);
	virtual bool GetSpinnerFlag(uint32_t flag);
	virtual int32_t GetValue();
	virtual bool SetValue(int32_t value);
	virtual bool SetMinMax(int32_t min, int32_t max);
	virtual bool GetMinMax(int32_t *min, int32_t *max);
	virtual bool SetStepSize(int32_t value);
	virtual bool GetStepSize(int32_t *value);
	virtual bool SetImage(cIGZBuffer *image, const cRZRect *area);
	virtual bool SetButtonImage(cIGZBuffer *image);
	virtual bool GetButtonImage(cIGZBuffer **image);
	virtual bool SetButtonImageArea(const cRZRect *area);
	virtual bool GetButtonImageArea(cRZRect *area);
	virtual bool SetFont(cIGZFont *newFont);
	virtual bool SetFontStyle(uint32_t style);
	virtual bool GetFontStyle(uint32_t *style);
	virtual bool SetFontColorRaw(int32_t index, uint32_t color);
	virtual bool SetFontColorRef(int32_t index, uint32_t color);
	virtual bool GetFontColorRaw(int32_t index, uint32_t *color);
	virtual bool GetFontColorRef(int32_t index, uint32_t *color);
	virtual bool ClearFontColor(int32_t index);
	virtual bool SetTextAlignment(int32_t value);
	virtual bool GetTextAlignment(int32_t *value);
	virtual bool SetGutters(uint8_t x, uint8_t y);
	virtual bool GetGutters(uint8_t *x, uint8_t *y);
	virtual bool SetOutlineColors(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool GetOutlineColors(uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d);
	virtual bool SetOutlineColor(int32_t index, const uint32_t *color);
	virtual bool GetOutlineColor(int32_t index, uint32_t *color);
	bool CalcMousePos(int32_t *pos, int32_t x, int32_t z);   // 0x009C4840
	bool SetCaptionFromValue();   // 0x009C4B19
	void RequeryArea();           // 0x009C4BBC
	void CalcImageArea();         // 0x009C4D02
	void PaintButtons(int32_t x); // 0x009C4E36

protected:
	uint32_t spinnerFlags;                    // +0xDC
	int32_t spinnerType;                      // +0xE0
	uint32_t unknownE4;
	cRZTimer timer;                         // +0xE8
	int32_t repeatDelay;                      // +0x100
	int32_t pressedButton;                    // +0x104
	int32_t hoverButton;                      // +0x108
	int32_t minValue;                         // +0x10C
	int32_t maxValue;                         // +0x110
	int32_t value;                            // +0x114
	int32_t stepSize;                         // +0x118
	cRZAutoRefCountA<cIGZFont> font;   // +0x11C
	uint32_t fontStyle;                       // +0x120
	int16_t lineHeight;                       // +0x124
	uint8_t textAlignment;                    // +0x126
	uint8_t unknown127;
	cFontColor fontColors[3];                 // +0x128
	cRZAutoRefCountA<cIGZBuffer> buttonImage;   // +0x134
	cRZRect buttonImageArea;                  // +0x138
	int16_t unknown148;
	int16_t unknown14A;
	int32_t unknown14C;
	int32_t unknown150;
	uint8_t gutterX, gutterY;                 // +0x154
	uint8_t unknown156[2];
	cFontColor outlineColors[4];              // +0x158
	uint16_t unknown168;
	uint16_t unknown16A;
	uint32_t bevelColor;   // +0x16C
};

class cIObjB
{
public:
	virtual void U0() = 0;
	virtual void U1() = 0;
	virtual void U2() = 0;
	virtual void U3() = 0;
	virtual void U4() = 0;
	virtual void U5() = 0;
	virtual void U6() = 0;
	virtual void U7() = 0;
	virtual void U8() = 0;
	virtual void U9() = 0;
	virtual void U10() = 0;
	virtual void U11() = 0;
	virtual void U12() = 0;
	virtual void U13() = 0;
	virtual void U14() = 0;
	virtual void U15() = 0;
	virtual void FormatB(int64_t v, cIGZString *out, int32_t z) = 0;   // slot 16
	virtual void U17() = 0;
	virtual void FormatA(int64_t v, cIGZString *out) = 0;   // slot 18
};

class cIService913D7A
{
public:
	virtual void S0() = 0;
	virtual void S1() = 0;
	virtual void S2() = 0;
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5() = 0;
	virtual void S6() = 0;
	virtual void S7() = 0;
	virtual void S8() = 0;
	virtual void S9() = 0;
	virtual void S10() = 0;
	virtual void S11() = 0;
	virtual void S12() = 0;
	virtual void S13() = 0;
	virtual void S14() = 0;
	virtual void S15() = 0;
	virtual void S16() = 0;
	virtual void S17() = 0;
	virtual void S18() = 0;
	virtual void S19() = 0;
	virtual void S20() = 0;
	virtual void S21() = 0;
	virtual void S22() = 0;
	virtual void S23() = 0;
	virtual void S24() = 0;
	virtual void S25() = 0;
	virtual void S26() = 0;
	virtual void S27() = 0;
	virtual void S28() = 0;
	virtual void S29() = 0;
	virtual void S30() = 0;
	virtual void S31() = 0;
	virtual void S32() = 0;
	virtual void S33() = 0;
	virtual void S34() = 0;
	virtual void S35() = 0;
	virtual void S36() = 0;
	virtual void S37() = 0;
	virtual cIObjB *GetObj(int32_t n) = 0;   // slot 38
};

cIService913D7A *RZGetService913D7A();   // 0x00913D7A
void RZDrawBevelRect(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, bool raised, int32_t width);   // 0x008D9900

#pragma code_seg(".text$009C4B19")
bool cGZWinSpinner::SetCaptionFromValue()
{
	if (spinnerFlags & 0x1000)
	{
		if (spinnerFlags & 0x2000)
		{
			cIService913D7A *svc = RZGetService913D7A();
			if (svc)
			{
				cIObjB *obj = svc->GetObj(0);
				if (obj)
				{
					obj->FormatA(value, &caption);
					goto done;
				}
			}
		}
		else if (spinnerFlags & 0x4000)
		{
			cIService913D7A *svc = RZGetService913D7A();
			if (svc)
			{
				cIObjB *obj = svc->GetObj(0);
				if (obj)
				{
					obj->FormatB(value, &caption, 0);
					goto done;
				}
			}
		}
		caption.Sprintf("%d", value);
	}
done:
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C4E36")
void cGZWinSpinner::PaintButtons(int32_t x)
{
	cRZRect r;
	r.left = rect24.left + x;
	r.top = rect24.top;
	r.right = unknown14C + r.left;
	r.bottom = unknown150 + r.top;
	if (pressedButton == 1 && hoverButton == 1)
		RZDrawBevelRect(member6C, &r, bevelColor, false, 1);
	else
		RZDrawBevelRect(member6C, &r, bevelColor, true, 1);
	r.top += unknown150;
	r.bottom = rect24.bottom;
	if (pressedButton == 2 && hoverButton == 2)
		RZDrawBevelRect(member6C, &r, bevelColor, false, 1);
	else
		RZDrawBevelRect(member6C, &r, bevelColor, true, 1);
}


#pragma code_seg()
