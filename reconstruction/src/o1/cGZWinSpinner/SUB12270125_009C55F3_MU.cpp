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

// ---- cGZWinSpinner_009C55F3 (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

struct cFontColor_009C55F3
{
	cFontColor_009C55F3() : value(0xFF000000) {}
	uint32_t value;
};

// (the draw service: slot 5 looks up a font by ID)
class cIGZFontService_009C55F3 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZFont *GetFont(uint32_t id) = 0;   // slot 5
	virtual void Unused06() = 0;
	virtual cIGZBuffer *GetImage_009C55F3(uint32_t id, int32_t flag) = 0;   // slot 7
};

cIGZFontService_009C55F3 *RZGetFontService_009C55F3();   // 0x00913C72 (the draw service)

template <class T>
class cRZAutoRefCountA_009C55F3 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C55F3 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

class cGZWinSpinner_009C55F3 : public cGZWin, public cIGZWinSpinner
{
public:
	cGZWinSpinner_009C55F3();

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
	virtual ~cGZWinSpinner_009C55F3();
	virtual cIGZWin *AsIGZWin();
	virtual bool SetSpinnerType_009C55F3(int32_t type);
	virtual bool GetSpinnerType_009C55F3(int32_t *type);
	virtual bool SetSpinnerFlag_009C55F3(int32_t flag, bool enabled);
	virtual bool GetSpinnerFlag_009C55F3(uint32_t flag);
	virtual int32_t GetValue();
	virtual bool SetValue(int32_t value);
	virtual bool SetMinMax(int32_t min, int32_t max);
	virtual bool GetMinMax(int32_t *min, int32_t *max);
	virtual bool SetStepSize_009C55F3(int32_t value);
	virtual bool GetStepSize_009C55F3(int32_t *value);
	virtual bool SetImage_009C55F3(cIGZBuffer *image, const cRZRect *area);
	virtual bool SetButtonImage_009C55F3(cIGZBuffer *image);
	virtual bool GetButtonImage_009C55F3(cIGZBuffer **image);
	virtual bool SetButtonImageArea_009C55F3(const cRZRect *area);
	virtual bool GetButtonImageArea_009C55F3(cRZRect *area);
	virtual bool SetFont_009C55F3(cIGZFont *newFont);
	virtual bool SetFontStyle_009C55F3(uint32_t style);
	virtual bool GetFontStyle_009C55F3(uint32_t *style);
	virtual bool SetFontColorRaw_009C55F3(int32_t index, uint32_t color);
	virtual bool SetFontColorRef_009C55F3(int32_t index, uint32_t color);
	virtual bool GetFontColorRaw_009C55F3(int32_t index, uint32_t *color);
	virtual bool GetFontColorRef_009C55F3(int32_t index, uint32_t *color);
	virtual bool ClearFontColor_009C55F3(int32_t index);
	virtual bool SetTextAlignment_009C55F3(int32_t value);
	virtual bool GetTextAlignment_009C55F3(int32_t *value);
	virtual bool SetGutters_009C55F3(uint8_t x, uint8_t y);
	virtual bool GetGutters_009C55F3(uint8_t *x, uint8_t *y);
	virtual bool SetOutlineColors_009C55F3(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool GetOutlineColors_009C55F3(uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d);
	virtual bool SetOutlineColor_009C55F3(int32_t index, const uint32_t *color);
	virtual bool GetOutlineColor_009C55F3(int32_t index, uint32_t *color);
	bool CalcMousePos_009C55F3(int32_t *pos, int32_t x, int32_t z);   // 0x009C4840
	bool SetCaptionFromValue_009C55F3();   // 0x009C4B19
	void RequeryArea_009C55F3();           // 0x009C4BBC
	void CalcImageArea_009C55F3();         // 0x009C4D02
	void PaintButtons_009C55F3(int32_t x); // 0x009C4E36
	void PaintButtonsImage_009C55F3(int32_t x); // 0x009C4ED7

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
	cRZAutoRefCountA_009C55F3<cIGZFont> font;   // +0x11C
	uint32_t fontStyle;                       // +0x120
	int16_t lineHeight;                       // +0x124
	uint8_t textAlignment;                    // +0x126
	uint8_t unknown127;
	cFontColor_009C55F3 fontColors[3];                 // +0x128
	cRZAutoRefCountA_009C55F3<cIGZBuffer> buttonImage;   // +0x134
	cRZRect buttonImageArea;                  // +0x138
	int16_t unknown148;
	int16_t unknown14A;
	int32_t unknown14C;
	int32_t unknown150;
	uint8_t gutterX, gutterY;                 // +0x154
	uint8_t unknown156[2];
	cFontColor_009C55F3 outlineColors[4];              // +0x158
	uint16_t unknown168;
	uint16_t unknown16A;
	uint32_t bevelColor;   // +0x16C
};

class cIObjB_009C55F3
{
public:
	virtual void U0_009C55F3() = 0;
	virtual void U1_009C55F3() = 0;
	virtual void U2_009C55F3() = 0;
	virtual void U3_009C55F3() = 0;
	virtual void U4_009C55F3() = 0;
	virtual void U5_009C55F3() = 0;
	virtual void U6_009C55F3() = 0;
	virtual void U7_009C55F3() = 0;
	virtual void U8_009C55F3() = 0;
	virtual void U9_009C55F3() = 0;
	virtual void U10() = 0;
	virtual void U11() = 0;
	virtual void U12() = 0;
	virtual void U13() = 0;
	virtual void U14() = 0;
	virtual void U15() = 0;
	virtual void FormatB_009C55F3(int64_t v, cIGZString *out, int32_t z) = 0;   // slot 16
	virtual void U17() = 0;
	virtual void FormatA_009C55F3(int64_t v, cIGZString *out) = 0;   // slot 18
};

class cIService913D7A_009C55F3
{
public:
	virtual void S0_009C55F3() = 0;
	virtual void S1_009C55F3() = 0;
	virtual void S2_009C55F3() = 0;
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5_009C55F3() = 0;
	virtual void S6_009C55F3() = 0;
	virtual void S7_009C55F3() = 0;
	virtual void S8() = 0;
	virtual void S9_009C55F3() = 0;
	virtual void S10_009C55F3() = 0;
	virtual void S11_009C55F3() = 0;
	virtual void S12() = 0;
	virtual void S13_009C55F3() = 0;
	virtual void S14_009C55F3() = 0;
	virtual void S15_009C55F3() = 0;
	virtual void S16() = 0;
	virtual void S17_009C55F3() = 0;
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
	virtual void S30_009C55F3() = 0;
	virtual void S31_009C55F3() = 0;
	virtual void S32() = 0;
	virtual void S33() = 0;
	virtual void S34() = 0;
	virtual void S35() = 0;
	virtual void S36() = 0;
	virtual void S37_009C55F3() = 0;
	virtual cIObjB_009C55F3 *GetObj(int32_t n) = 0;   // slot 38
};

cIService913D7A_009C55F3 *RZGetService913D7A_009C55F3();   // 0x00913D7A
void RZDrawBevelRect(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, bool raised, int32_t width);   // 0x008D9900

#pragma code_seg(".text$009C55F3")
bool cGZWinSpinner_009C55F3::GZPaint()
{
	cRZRect text;
	cRZRect frame;
	int32_t buttonsX;
	bool drawText;
	bool drawFill;
	bool drawFrame;

	if (spinnerType == 1)
	{
		buttonsX = GetW() - unknown14C;
		frame.left = rect24.left;
		frame.top = rect24.top;
		frame.right = rect24.left - gutterX + buttonsX;
		frame.bottom = rect24.bottom;
		text.left = rect24.left + gutterX;
		text.top = (GetH() - lineHeight) / 2 + rect24.top;
		text.right = frame.right - gutterX;
		text.bottom = text.top + lineHeight;
		drawText = font != 0;
		drawFrame = (spinnerFlags & 1) != 0;
		drawFill = (spinnerFlags & 2) != 0;
	}
	else
	{
		buttonsX = 0;
		if (spinnerType == 2)
		{
			frame.left = unknown14C + rect24.left + gutterX;
			frame.top = rect24.top;
			frame.right = rect24.right;
			frame.bottom = rect24.bottom;
			text.left = frame.left + gutterX;
			text.top = (GetH() - lineHeight) / 2 + rect24.top;
			text.right = rect24.right - gutterX;
			text.bottom = text.top + lineHeight;
			drawText = font != 0;
			drawFrame = (spinnerFlags & 1) != 0;
			drawFill = (spinnerFlags & 2) != 0;
		}
		else
		{
			drawText = false;
			drawFrame = false;
			drawFill = false;
		}
	}

	if (drawFrame)
	{
		cRZRect line(frame.left, frame.top, frame.right - 1, frame.bottom - 1);
		member6C->SetColor(outlineColors[0].value);
		member6C->Line(line.left, line.top, line.left, line.bottom);
		member6C->SetColor(outlineColors[1].value);
		member6C->Line(line.left, line.top, line.right, line.top);
		member6C->SetColor(outlineColors[2].value);
		member6C->Line(line.right, line.top, line.right, line.bottom);
		member6C->SetColor(outlineColors[3].value);
		member6C->Line(line.left, line.bottom, line.right, line.bottom);
		frame.Inset(1, 1);
	}
	if (drawFill)
	{
		member6C->SetColor(GetFillColorRGB());
		member6C->Fill(frame);
	}
	if (buttonImage == 0)
		PaintButtons_009C55F3(buttonsX);
	else
		PaintButtonsImage_009C55F3(buttonsX);

	if (drawText)
	{
		uint32_t color;
		if (GetFlag(2))
		{
			if (hoverButton == 0)
				color = fontColors[0].value;
			else
				color = fontColors[1].value;
		}
		else
			color = fontColors[2].value;
		if (color == 0xDEADBEEF)
		{
			if (font)
				font->DrawTextParagraph(member68, text, const_cast<char *>(caption.c_str()), caption.size(), textAlignment, 0x8000000, 0x8000000, 0, 0);
		}
		else
		{
			if (font)
				font->DrawTextParagraph(member68, text, const_cast<char *>(caption.c_str()), caption.size(), textAlignment, ConvertPackedRGBToNative(color), 0x8000000, 0, 0);
		}
	}

	int32_t dir;
	if (pressedButton == 2 && hoverButton == 2)
		dir = -1;
	else if (pressedButton == 1 && hoverButton == 1)
		dir = 1;
	else
		return true;
	if (timer.GetElapsedTime() > (uint32_t)repeatDelay && dir != 0)
	{
		if (dir > 0)
			static_cast<cIGZWinSpinner *>(this)->SetValue(value + stepSize);
		else
			static_cast<cIGZWinSpinner *>(this)->SetValue(value - stepSize);
		if ((uint32_t)repeatDelay > 50)
			repeatDelay -= 50;
		timer.Restart();
	}
	InvalidateSelfAndParents();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
