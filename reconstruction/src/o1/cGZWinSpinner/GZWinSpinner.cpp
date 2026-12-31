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

class cIGZSpinnerImage : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual int32_t GetWidth() = 0;    // slot 9
	virtual int32_t GetHeight() = 0;   // slot 10
	virtual void GetRect(cRZRect *rect) = 0;   // slot 11
};

class cIGZSpinnerFont : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0; virtual void Unused17() = 0;
	virtual void Unused18() = 0; virtual void Unused19() = 0; virtual void Unused20() = 0;
	virtual void Unused21() = 0; virtual void Unused22() = 0; virtual void Unused23() = 0;
	virtual void Unused24() = 0; virtual void Unused25() = 0; virtual void Unused26() = 0;
	virtual void Unused27() = 0; virtual void Unused28() = 0; virtual void Unused29() = 0;
	virtual void Unused30() = 0; virtual void Unused31() = 0; virtual void Unused32() = 0;
	virtual void Unused33() = 0; virtual void Unused34() = 0; virtual void Unused35() = 0;
	virtual void Unused36() = 0;
	virtual int32_t CharHeight(void *buffer, uint32_t length) = 0;   // slot 37
};

// (the draw service: slot 5 looks up a font by ID)
class cIGZFontService : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZSpinnerFont *GetFont(uint32_t id) = 0;   // slot 5
};

cIGZFontService *RZGetFontService();   // 0x00913C72 (the draw service)

template <class T>
class cRZAutoRefCountA : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};


class cIGZWinSpinner : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual bool SetSpinnerType(int32_t type) = 0;               // 4
	virtual bool GetSpinnerType(int32_t *type) = 0;
	virtual bool SetSpinnerFlag(uint32_t flag, bool enabled) = 0;
	virtual bool GetSpinnerFlag(uint32_t flag) = 0;
	virtual int32_t GetValue() = 0;                              // 8
	virtual bool SetValue(int32_t value) = 0;
	virtual bool SetMinMax(int32_t min, int32_t max) = 0;
	virtual bool GetMinMax(int32_t *min, int32_t *max) = 0;
	virtual bool SetStepSize(int32_t value) = 0;
	virtual bool GetStepSize(int32_t *value) = 0;
	virtual bool SetImage(cIGZSpinnerImage *image, const cRZRect *area) = 0;   // 14
	virtual bool SetButtonImage(cIGZSpinnerImage *image) = 0;
	virtual bool GetButtonImage(cIGZSpinnerImage **image) = 0;
	virtual bool SetButtonImageArea(const cRZRect *area) = 0;
	virtual bool GetButtonImageArea(cRZRect *area) = 0;
	virtual bool SetFont(cIGZSpinnerFont *font) = 0;             // 19
	virtual bool SetFontStyle(uint32_t style) = 0;
	virtual bool GetFontStyle(uint32_t *style) = 0;
	virtual bool SetFontColorRaw(int32_t index, uint32_t color) = 0;    // 22
	virtual bool SetFontColorRef(int32_t index, uint32_t color) = 0;
	virtual bool GetFontColorRaw(int32_t index, uint32_t *color) = 0;
	virtual bool GetFontColorRef(int32_t index, uint32_t *color) = 0;
	virtual bool ClearFontColor(int32_t index) = 0;
	virtual bool SetTextAlignment(int32_t value) = 0;            // 27
	virtual bool GetTextAlignment(int32_t *value) = 0;
	virtual bool SetGutters(uint8_t x, uint8_t y) = 0;
	virtual bool GetGutters(uint8_t *x, uint8_t *y) = 0;
	virtual bool SetOutlineColors(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 31
	virtual bool GetOutlineColors(uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d) = 0;
	virtual bool SetOutlineColor(int32_t index, const uint32_t *color) = 0;
	virtual bool GetOutlineColor(int32_t index, uint32_t *color) = 0;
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
	virtual bool SetSpinnerFlag(uint32_t flag, bool enabled);
	virtual bool GetSpinnerFlag(uint32_t flag);
	virtual int32_t GetValue();
	virtual bool SetValue(int32_t value);
	virtual bool SetMinMax(int32_t min, int32_t max);
	virtual bool GetMinMax(int32_t *min, int32_t *max);
	virtual bool SetStepSize(int32_t value);
	virtual bool GetStepSize(int32_t *value);
	virtual bool SetImage(cIGZSpinnerImage *image, const cRZRect *area);
	virtual bool SetButtonImage(cIGZSpinnerImage *image);
	virtual bool GetButtonImage(cIGZSpinnerImage **image);
	virtual bool SetButtonImageArea(const cRZRect *area);
	virtual bool GetButtonImageArea(cRZRect *area);
	virtual bool SetFont(cIGZSpinnerFont *newFont);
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
	void SetCaptionFromValue();   // 0x009C4B19
	void RequeryArea();           // 0x009C4BBC
	void CalcImageArea();         // 0x009C4D02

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
	cRZAutoRefCountA<cIGZSpinnerFont> font;   // +0x11C
	uint32_t fontStyle;                       // +0x120
	int16_t lineHeight;                       // +0x124
	uint8_t textAlignment;                    // +0x126
	uint8_t unknown127;
	cFontColor fontColors[3];                 // +0x128
	cRZAutoRefCountA<cIGZSpinnerImage> buttonImage;   // +0x134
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
};

#pragma code_seg(".text$009C4745")
bool cGZWinSpinner::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0x612CE0C3)
	{
		*outPtr = static_cast<cIGZWinSpinner *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009C4772")
bool cGZWinSpinner::GetButtonImageArea(cRZRect *area)
{
	*area = buttonImageArea;
	return true;
}

#pragma code_seg(".text$009C47B8")
bool cGZWinSpinner::GZOnCaptureChanged(cIGZWin *oldCapture, cIGZWin *newCapture)
{
	if (newCapture != this)
	{
		pressedButton = 0;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C48C0")
bool cGZWinSpinner::GetSpinnerType(int32_t *type)
{
	*type = spinnerType;
	return true;
}

#pragma code_seg(".text$009C48CE")
int32_t cGZWinSpinner::GetValue()
{
	return value;
}

#pragma code_seg(".text$009C48D2")
bool cGZWinSpinner::SetMinMax(int32_t min, int32_t max)
{
	minValue = min;
	maxValue = max;
	return true;
}

#pragma code_seg(".text$009C48E5")
bool cGZWinSpinner::GetMinMax(int32_t *min, int32_t *max)
{
	*min = minValue;
	*max = maxValue;
	return true;
}

#pragma code_seg(".text$009C48FC")
bool cGZWinSpinner::SetStepSize(int32_t newStep)
{
	stepSize = newStep;
	return true;
}

#pragma code_seg(".text$009C4908")
bool cGZWinSpinner::GetStepSize(int32_t *outStep)
{
	*outStep = stepSize;
	return true;
}

#pragma code_seg(".text$009C4950")
bool cGZWinSpinner::GetFontStyle(uint32_t *style)
{
	*style = fontStyle;
	return true;
}

#pragma code_seg(".text$009C49C2")
bool cGZWinSpinner::GetFontColorRaw(int32_t index, uint32_t *color)
{
	uint32_t packed = fontColors[index].value;
	if (packed != 0xDEADBEEF)
	{
		*color = packed;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C4995")
bool cGZWinSpinner::GetFontColorRef(int32_t index, uint32_t *color)
{
	uint32_t packed = fontColors[index].value;
	if (packed != 0xDEADBEEF)
	{
		*color = ConvertPackedRGBToNative(packed);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C49E0")
bool cGZWinSpinner::ClearFontColor(int32_t index)
{
	SetFontColorRef(index, 0xDEADBEEF);
	return true;
}

#pragma code_seg(".text$009C4A5F")
bool cGZWinSpinner::GetGutters(uint8_t *x, uint8_t *y)
{
	*x = gutterX;
	*y = gutterY;
	return true;
}

#pragma code_seg(".text$009C4B03")
bool cGZWinSpinner::GetOutlineColor(int32_t index, uint32_t *color)
{
	*color = outlineColors[index].value;
	return true;
}

#pragma code_seg(".text$009C4E28")
bool cGZWinSpinner::GetButtonImage(cIGZSpinnerImage **image)
{
	*image = buttonImage;
	return true;
}

#pragma code_seg(".text$009C521A")
bool cGZWinSpinner::SetGutters(uint8_t x, uint8_t y)
{
	gutterX = x;
	gutterY = y;
	RequeryArea();
	return true;
}

#pragma code_seg(".text$009C594E")
bool cGZWinSpinner::SetFontColorRaw(int32_t index, uint32_t color)
{
	if (fontColors[index].value != color)
	{
		fontColors[index].value = color;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C495E")
bool cGZWinSpinner::SetFontColorRef(int32_t index, uint32_t color)
{
	uint32_t packed = ConvertNativeToPackedRGB(color);
	if (fontColors[index].value != packed)
	{
		fontColors[index].value = packed;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C4ADF")
bool cGZWinSpinner::SetOutlineColor(int32_t index, const uint32_t *color)
{
	outlineColors[index].value = *color;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C4BBC")
void cGZWinSpinner::RequeryArea()
{
	cRZRect area = *GetArea();
	SetArea(area.left, area.top, area.right, area.bottom);
}

#pragma code_seg(".text$009C4CD5")
bool cGZWinSpinner::Shutdown()
{
	HideWindow();
	buttonImage.Assign(NULL);
	font.Assign(NULL);
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009C4786")
bool cGZWinSpinner::GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags)
{
	repeatDelay = 0x190;
	if (hoverButton == 0)
		ReleaseMouse();
	pressedButton = 0;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C47D2")
bool cGZWinSpinner::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	switch (key)
	{
	case 0x23:
		SetValue(maxValue);
		break;
	case 0x24:
		SetValue(minValue);
		break;
	case 0x26:
		SetValue(stepSize + value);
		break;
	case 0x28:
		SetValue(value - stepSize);
		break;
	default:
		return SendMsg(notificationTarget, 5, key, modifiers, 0);
	}
	return true;
}

#pragma code_seg(".text$009C5141")
bool cGZWinSpinner::SetSpinnerType(int32_t type)
{
	if (type != 0)
	{
		if (type <= 0 || type > 2)
			return false;
		if (!font)
			SetFontStyle(fontStyle);
	}
	spinnerType = type;
	RequeryArea();
	return true;
}

#pragma code_seg(".text$009C517B")
bool cGZWinSpinner::SetValue(int32_t newValue)
{
	if (newValue < minValue)
		newValue = minValue;
	if (newValue > maxValue)
		newValue = maxValue;
	bool changed = value != newValue;
	value = newValue;
	if (changed)
	{
		SetCaptionFromValue();
		SendMsg(notificationTarget, 0x682876C9, GetID(), value, 0);
	}
	return true;
}

#pragma code_seg(".text$009C51DB")
bool cGZWinSpinner::SetFont(cIGZSpinnerFont *newFont)
{
	if (newFont != font)
	{
		font.Assign(newFont);
		if (font)
			lineHeight = (int16_t)font->CharHeight(0, 0);
		RequeryArea();
	}
	return true;
}

#pragma code_seg(".text$009C4916")
bool cGZWinSpinner::SetFontStyle(uint32_t style)
{
	fontStyle = style;
	if (IsInitialized())
	{
		cIGZSpinnerFont *newFont = RZGetFontService()->GetFont(fontStyle);
		if (newFont)
			SetFont(newFont);
	}
	return true;
}

#pragma code_seg(".text$009C49F3")
bool cGZWinSpinner::SetTextAlignment(int32_t newValue)
{
	switch (newValue)
	{
	case 2:
		textAlignment = 2;
		break;
	case 1:
		textAlignment = 1;
		break;
	case 0:
		textAlignment = 0;
		break;
	default:
		return false;
	}
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C4A76")
bool cGZWinSpinner::GetOutlineColors(uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d)
{
	*a = ConvertPackedRGBToNative(outlineColors[0].value);
	*b = ConvertPackedRGBToNative(outlineColors[1].value);
	*c = ConvertPackedRGBToNative(outlineColors[2].value);
	*d = ConvertPackedRGBToNative(outlineColors[3].value);
	return true;
}

#pragma code_seg(".text$009C5238")
bool cGZWinSpinner::SetOutlineColors(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
	outlineColors[0].value = ConvertNativeToPackedRGB(a);
	outlineColors[1].value = ConvertNativeToPackedRGB(b);
	outlineColors[2].value = ConvertNativeToPackedRGB(c);
	outlineColors[3].value = ConvertNativeToPackedRGB(d);
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C4DD7")
bool cGZWinSpinner::SetButtonImage(cIGZSpinnerImage *image)
{
	buttonImage.Assign(image);
	CalcImageArea();
	RequeryArea();
	return true;
}

#pragma code_seg(".text$009C4E00")
bool cGZWinSpinner::SetButtonImageArea(const cRZRect *area)
{
	buttonImageArea = *area;
	CalcImageArea();
	RequeryArea();
	return true;
}

#pragma code_seg(".text$009C4D72")
bool cGZWinSpinner::SetImage(cIGZSpinnerImage *image, const cRZRect *area)
{
	buttonImage.Assign(image);
	if (area)
	{
		spinnerFlags |= 0x8000;
		cRZRect copy(area->left, area->top, area->right, area->bottom);
		buttonImageArea = copy;
	}
	else
		spinnerFlags &= ~0x8000;
	CalcImageArea();
	RequeryArea();
	return true;
}

#pragma code_seg(".text$009C5073")
bool cGZWinSpinner::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
	CalcMousePos(&pressedButton, x, z);
	repeatDelay = 0x190;
	timer.Restart();
	int32_t button = pressedButton;
	if (button == 1)
		SetValue(stepSize + value);
	else if (button == 2)
		SetValue(value - stepSize);
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C50E3")
bool cGZWinSpinner::GZOnMouseMove(int32_t x, int32_t z, uint32_t flags)
{
	int32_t old = hoverButton;
	CalcMousePos(&hoverButton, x, z);
	if (pressedButton)
	{
		if (old != hoverButton)
		{
			repeatDelay = 0x190;
			InvalidateSelfAndParents();
		}
	}
	else if (old != hoverButton)
	{
		if (hoverButton == 0)
			ReleaseMouse();
		else
			CaptureMouse();
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C5459")
cGZWinSpinner::~cGZWinSpinner()
{
	cGZWinSpinner::Shutdown();
}

#pragma code_seg(".text$009C5327")
cGZWinSpinner::cGZWinSpinner()
	: spinnerType(0), timer(4), repeatDelay(0x190), pressedButton(0), hoverButton(0), minValue(0),
	  maxValue(0), value(0), stepSize(1), fontStyle(0x68963C4C), lineHeight(0), textAlignment(2),
	  buttonImageArea(0, 0, 0, 0), unknown148(0), unknown14A(0), unknown14C(0), unknown150(0),
	  gutterX(4), gutterY(1)
{
	outlineColors[0].value = 0;
	outlineColors[1].value = 0;
	outlineColors[2].value = 0;
	outlineColors[3].value = 0;
	unknown168 = 0x10;
	unknown16A = 8;
	spinnerFlags = 0x1000;
	for (int i = 0; i < 3; i++)
		fontColors[i].value = 0xDEADBEEF;
}

#pragma code_seg()
