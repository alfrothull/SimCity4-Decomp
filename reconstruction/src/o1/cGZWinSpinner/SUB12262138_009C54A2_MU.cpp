// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over a
// cIGZWin interface of 151 slots. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does; the rest are numbered.
// Overloaded interface methods get distinct names here (MSVC would group
// overloads, which the numbered layout must not do).
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cRZVariant.h"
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

// ---- cGZWinSpinner_009C54A2 (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

struct cFontColor_009C54A2
{
	cFontColor_009C54A2() : value(0xFF000000) {}
	uint32_t value;
};

// (the draw service: slot 5 looks up a font by ID)
class cIGZFontService_009C54A2 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZFont *GetFont(uint32_t id) = 0;   // slot 5
	virtual void Unused06() = 0;
	virtual cIGZBuffer *GetImage_009C54A2(uint32_t id, int32_t flag) = 0;   // slot 7
};

cIGZFontService_009C54A2 *RZGetFontService_009C54A2();   // 0x00913C72 (the draw service)

template <class T>
class cRZAutoRefCountA_009C54A2 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C54A2 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

class cGZWinSpinner_009C54A2 : public cGZWin, public cIGZWinSpinner
{
public:
	cGZWinSpinner_009C54A2();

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
	virtual ~cGZWinSpinner_009C54A2();
	virtual cIGZWin *AsIGZWin();
	virtual bool SetSpinnerType_009C54A2(int32_t type);
	virtual bool GetSpinnerType_009C54A2(int32_t *type);
	virtual bool SetSpinnerFlag_009C54A2(int32_t flag, bool enabled);
	virtual bool GetSpinnerFlag_009C54A2(uint32_t flag);
	virtual int32_t GetValue();
	virtual bool SetValue(int32_t value);
	virtual bool SetMinMax(int32_t min, int32_t max);
	virtual bool GetMinMax(int32_t *min, int32_t *max);
	virtual bool SetStepSize_009C54A2(int32_t value);
	virtual bool GetStepSize_009C54A2(int32_t *value);
	virtual bool SetImage_009C54A2(cIGZBuffer *image, const cRZRect *area);
	virtual bool SetButtonImage_009C54A2(cIGZBuffer *image);
	virtual bool GetButtonImage_009C54A2(cIGZBuffer **image);
	virtual bool SetButtonImageArea_009C54A2(const cRZRect *area);
	virtual bool GetButtonImageArea_009C54A2(cRZRect *area);
	virtual bool SetFont_009C54A2(cIGZFont *newFont);
	virtual bool SetFontStyle_009C54A2(uint32_t style);
	virtual bool GetFontStyle_009C54A2(uint32_t *style);
	virtual bool SetFontColorRaw_009C54A2(int32_t index, uint32_t color);
	virtual bool SetFontColorRef_009C54A2(int32_t index, uint32_t color);
	virtual bool GetFontColorRaw_009C54A2(int32_t index, uint32_t *color);
	virtual bool GetFontColorRef_009C54A2(int32_t index, uint32_t *color);
	virtual bool ClearFontColor_009C54A2(int32_t index);
	virtual bool SetTextAlignment_009C54A2(int32_t value);
	virtual bool GetTextAlignment_009C54A2(int32_t *value);
	virtual bool SetGutters_009C54A2(uint8_t x, uint8_t y);
	virtual bool GetGutters_009C54A2(uint8_t *x, uint8_t *y);
	virtual bool SetOutlineColors_009C54A2(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool GetOutlineColors_009C54A2(uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d);
	virtual bool SetOutlineColor_009C54A2(int32_t index, const uint32_t *color);
	virtual bool GetOutlineColor_009C54A2(int32_t index, uint32_t *color);
	bool CalcMousePos_009C54A2(int32_t *pos, int32_t x, int32_t z);   // 0x009C4840
	bool SetCaptionFromValue_009C54A2();   // 0x009C4B19
	void RequeryArea_009C54A2();           // 0x009C4BBC
	void CalcImageArea_009C54A2();         // 0x009C4D02
	void PaintButtons_009C54A2(int32_t x); // 0x009C4E36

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
	cRZAutoRefCountA_009C54A2<cIGZFont> font;   // +0x11C
	uint32_t fontStyle;                       // +0x120
	int16_t lineHeight;                       // +0x124
	uint8_t textAlignment;                    // +0x126
	uint8_t unknown127;
	cFontColor_009C54A2 fontColors[3];                 // +0x128
	cRZAutoRefCountA_009C54A2<cIGZBuffer> buttonImage;   // +0x134
	cRZRect buttonImageArea;                  // +0x138
	int16_t unknown148;
	int16_t unknown14A;
	int32_t unknown14C;
	int32_t unknown150;
	uint8_t gutterX, gutterY;                 // +0x154
	uint8_t unknown156[2];
	cFontColor_009C54A2 outlineColors[4];              // +0x158
	uint16_t unknown168;
	uint16_t unknown16A;
	uint32_t bevelColor;   // +0x16C
};

class cIObjB_009C54A2
{
public:
	virtual void U0_009C54A2() = 0;
	virtual void U1_009C54A2() = 0;
	virtual void U2_009C54A2() = 0;
	virtual void U3_009C54A2() = 0;
	virtual void U4_009C54A2() = 0;
	virtual void U5_009C54A2() = 0;
	virtual void U6_009C54A2() = 0;
	virtual void U7_009C54A2() = 0;
	virtual void U8_009C54A2() = 0;
	virtual void U9_009C54A2() = 0;
	virtual void U10() = 0;
	virtual void U11() = 0;
	virtual void U12() = 0;
	virtual void U13() = 0;
	virtual void U14() = 0;
	virtual void U15() = 0;
	virtual void FormatB_009C54A2(int64_t v, cIGZString *out, int32_t z) = 0;   // slot 16
	virtual void U17() = 0;
	virtual void FormatA_009C54A2(int64_t v, cIGZString *out) = 0;   // slot 18
};

class cIService913D7A_009C54A2
{
public:
	virtual void S0_009C54A2() = 0;
	virtual void S1_009C54A2() = 0;
	virtual void S2_009C54A2() = 0;
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5_009C54A2() = 0;
	virtual void S6_009C54A2() = 0;
	virtual void S7_009C54A2() = 0;
	virtual void S8() = 0;
	virtual void S9_009C54A2() = 0;
	virtual void S10_009C54A2() = 0;
	virtual void S11_009C54A2() = 0;
	virtual void S12() = 0;
	virtual void S13_009C54A2() = 0;
	virtual void S14_009C54A2() = 0;
	virtual void S15_009C54A2() = 0;
	virtual void S16() = 0;
	virtual void S17_009C54A2() = 0;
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
	virtual void S30_009C54A2() = 0;
	virtual void S31_009C54A2() = 0;
	virtual void S32() = 0;
	virtual void S33() = 0;
	virtual void S34() = 0;
	virtual void S35() = 0;
	virtual void S36() = 0;
	virtual void S37_009C54A2() = 0;
	virtual cIObjB_009C54A2 *GetObj(int32_t n) = 0;   // slot 38
};

cIService913D7A_009C54A2 *RZGetService913D7A_009C54A2();   // 0x00913D7A
void RZDrawBevelRect(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, bool raised, int32_t width);   // 0x008D9900

#pragma code_seg(".text$009C54A2")
void cGZWinSpinner_009C54A2::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	int32_t width = right - left;
	int32_t height = bottom - top;
	if (buttonImage)
	{
		int32_t minWidth, minHeight;
		if (spinnerType == 0)
		{
			minHeight = unknown150 * 2;
			minWidth = unknown14C;
		}
		else
		{
			minWidth = unknown14C + gutterX * 2;
			minHeight = lineHeight + gutterY * 2;
			if (unknown150 * 2 > minHeight)
				minHeight = unknown150 * 2;
		}
		if (width < minWidth)
			width = minWidth;
		if (height < minHeight)
			height = minHeight;
	}
	else if (spinnerType == 0)
	{
		int32_t minSize = unknown16A;
		if (width < minSize)
			width = minSize;
		if (height < minSize)
			height = minSize;
		unknown150 = height / 2;
		unknown14C = width;
	}
	else
	{
		int32_t minHeight = lineHeight + gutterY * 2;
		int32_t minWidth = unknown16A + gutterX * 2;
		if (height < minHeight)
			height = minHeight;
		if (width < minWidth)
			width = minWidth;
		unknown14C = unknown150 = height / 2;
		if (unknown14C < unknown16A)
			unknown14C = unknown16A;
		else if (unknown14C > unknown168)
			unknown14C = unknown168;
	}
	cRZRect area(left, top, left + width, top + height);
	const cRZRect *current = GetArea();   // (the call comes before the push of the comparison's argument)
	if (!(*current == area))
	{
		cGZWin::SetArea(left, top, area.right, area.bottom);
		InvalidateSelfAndParents();
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
