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

// ---- cGZWinSpinner_009C4ED7 (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

struct cFontColor_009C4ED7
{
	cFontColor_009C4ED7() : value(0xFF000000) {}
	uint32_t value;
};

// (the draw service: slot 5 looks up a font by ID)
class cIGZFontService_009C4ED7 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZFont *GetFont(uint32_t id) = 0;   // slot 5
};

cIGZFontService_009C4ED7 *RZGetFontService_009C4ED7();   // 0x00913C72 (the draw service)

template <class T>
class cRZAutoRefCountA_009C4ED7 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C4ED7 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

class cGZWinSpinner_009C4ED7 : public cGZWin, public cIGZWinSpinner
{
public:
	cGZWinSpinner_009C4ED7();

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
	virtual ~cGZWinSpinner_009C4ED7();
	virtual cIGZWin *AsIGZWin();
	virtual bool SetSpinnerType_009C4ED7(int32_t type);
	virtual bool GetSpinnerType_009C4ED7(int32_t *type);
	virtual bool SetSpinnerFlag_009C4ED7(uint32_t flag, bool enabled);
	virtual bool GetSpinnerFlag_009C4ED7(uint32_t flag);
	virtual int32_t GetValue();
	virtual bool SetValue(int32_t value);
	virtual bool SetMinMax(int32_t min, int32_t max);
	virtual bool GetMinMax(int32_t *min, int32_t *max);
	virtual bool SetStepSize_009C4ED7(int32_t value);
	virtual bool GetStepSize_009C4ED7(int32_t *value);
	virtual bool SetImage_009C4ED7(cIGZBuffer *image, const cRZRect *area);
	virtual bool SetButtonImage_009C4ED7(cIGZBuffer *image);
	virtual bool GetButtonImage_009C4ED7(cIGZBuffer **image);
	virtual bool SetButtonImageArea_009C4ED7(const cRZRect *area);
	virtual bool GetButtonImageArea_009C4ED7(cRZRect *area);
	virtual bool SetFont_009C4ED7(cIGZFont *newFont);
	virtual bool SetFontStyle_009C4ED7(uint32_t style);
	virtual bool GetFontStyle_009C4ED7(uint32_t *style);
	virtual bool SetFontColorRaw_009C4ED7(int32_t index, uint32_t color);
	virtual bool SetFontColorRef_009C4ED7(int32_t index, uint32_t color);
	virtual bool GetFontColorRaw_009C4ED7(int32_t index, uint32_t *color);
	virtual bool GetFontColorRef_009C4ED7(int32_t index, uint32_t *color);
	virtual bool ClearFontColor_009C4ED7(int32_t index);
	virtual bool SetTextAlignment_009C4ED7(int32_t value);
	virtual bool GetTextAlignment_009C4ED7(int32_t *value);
	virtual bool SetGutters_009C4ED7(uint8_t x, uint8_t y);
	virtual bool GetGutters_009C4ED7(uint8_t *x, uint8_t *y);
	virtual bool SetOutlineColors_009C4ED7(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool GetOutlineColors_009C4ED7(uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d);
	virtual bool SetOutlineColor_009C4ED7(int32_t index, const uint32_t *color);
	virtual bool GetOutlineColor_009C4ED7(int32_t index, uint32_t *color);
	bool CalcMousePos_009C4ED7(int32_t *pos, int32_t x, int32_t z);   // 0x009C4840
	void SetCaptionFromValue_009C4ED7();   // 0x009C4B19
	void RequeryArea_009C4ED7();           // 0x009C4BBC
	void CalcImageArea_009C4ED7();         // 0x009C4D02
	void PaintButtonsImage(int32_t x);   // 0x009C4ED7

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
	cRZAutoRefCountA_009C4ED7<cIGZFont> font;   // +0x11C
	uint32_t fontStyle;                       // +0x120
	int16_t lineHeight;                       // +0x124
	uint8_t textAlignment;                    // +0x126
	uint8_t unknown127;
	cFontColor_009C4ED7 fontColors[3];                 // +0x128
	cRZAutoRefCountA_009C4ED7<cIGZBuffer> buttonImage;   // +0x134
	cRZRect buttonImageArea;                  // +0x138
	uint16_t unknown148;
	uint16_t unknown14A;
	int32_t unknown14C;
	int32_t unknown150;
	uint8_t gutterX, gutterY;                 // +0x154
	uint8_t unknown156[2];
	cFontColor_009C4ED7 outlineColors[4];              // +0x158
	uint16_t unknown168;
	uint16_t unknown16A;
};

#pragma code_seg(".text$009C4ED7")
void cGZWinSpinner_009C4ED7::PaintButtonsImage(int32_t x)
{
	int32_t half = GetH() / 2;
	bool enabled = GetFlag(2);
	cRZRect dst;
	cRZRect src;
	dst.left = rect24.left + x;
	dst.top = rect24.top + (half - unknown150) / 2;
	dst.right = dst.left + unknown14C;
	dst.bottom = dst.top + unknown150;
	src.top = unknown14A;
	src.bottom = unknown14A + unknown150;
	if (enabled)
	{
		if (pressedButton == 0)
		{
			if (hoverButton == 1)
				src.left = unknown148 + unknown14C * 3;
			else
				src.left = unknown148 + unknown14C;
		}
		else if (pressedButton == 1)
		{
			if (hoverButton == 1)
				src.left = unknown148 + unknown14C * 2;
			else
				src.left = unknown148 + unknown14C;
		}
		else
			src.left = unknown148 + unknown14C;
		src.right = src.left + unknown14C;
		member6C->Blt(buttonImage, src, dst);
		src.Offset(0, unknown150);
		dst.Offset(0, half);
		if (pressedButton == 0)
		{
			if (hoverButton == 2)
				src.left = unknown148 + unknown14C * 3;
			else
				src.left = unknown148 + unknown14C;
		}
		else if (pressedButton == 2)
		{
			if (hoverButton == 2)
				src.left = unknown148 + unknown14C * 2;
			else
				src.left = unknown148 + unknown14C;
		}
		else
			src.left = unknown148 + unknown14C;
		src.right = src.left + unknown14C;
	}
	else
	{
		src.left = unknown148;
		src.right = unknown148 + unknown14C;
		member6C->Blt(buttonImage, src, dst);
		src.Offset(0, unknown150);
		dst.Offset(0, half);
	}
	member6C->Blt(buttonImage, src, dst);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
