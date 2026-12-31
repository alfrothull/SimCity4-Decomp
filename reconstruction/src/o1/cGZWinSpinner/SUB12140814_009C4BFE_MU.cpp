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

// ---- cGZWinSpinner_009C4BFE (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner_009C4BFE): a number field with up/down buttons. Second
// base cIGZWinSpinner_009C4BFE at +0xD8. Interface methods are numbered by vtable slot.

struct cFontColor_009C4BFE
{
	cFontColor_009C4BFE() : value(0xFF000000) {}
	uint32_t value;
};

class cIGZSpinnerImage_009C4BFE : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual int32_t GetWidth() = 0;    // slot 9
	virtual int32_t GetHeight() = 0;   // slot 10
	virtual void GetRect_009C4BFE(cRZRect *rect) = 0;   // slot 11
};

class cIGZSpinnerFont_009C4BFE : public cIGZUnknown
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
class cIGZFontService_009C4BFE : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZSpinnerFont_009C4BFE *GetFont(uint32_t id) = 0;   // slot 5
	virtual void Unused06() = 0;
	virtual cIGZSpinnerImage_009C4BFE *GetImage(uint32_t id) = 0;   // slot 7
};

cIGZFontService_009C4BFE *RZGetFontService_009C4BFE();   // 0x00913C72 (the draw service)

template <class T>
class cRZAutoRefCountA_009C4BFE : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C4BFE &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};


class cIGZWinSpinner_009C4BFE : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual bool SetSpinnerType_009C4BFE(int32_t type) = 0;               // 4
	virtual bool GetSpinnerType_009C4BFE(int32_t *type) = 0;
	virtual bool SetSpinnerFlag_009C4BFE(int32_t flag, bool enabled) = 0;
	virtual bool GetSpinnerFlag_009C4BFE(uint32_t flag) = 0;
	virtual int32_t GetValue() = 0;                              // 8
	virtual bool SetValue(int32_t value) = 0;
	virtual bool SetMinMax(int32_t min, int32_t max) = 0;
	virtual bool GetMinMax(int32_t *min, int32_t *max) = 0;
	virtual bool SetStepSize_009C4BFE(int32_t value) = 0;
	virtual bool GetStepSize_009C4BFE(int32_t *value) = 0;
	virtual bool SetImage(cIGZSpinnerImage_009C4BFE *image, const cRZRect *area) = 0;   // 14
	virtual bool SetButtonImage_009C4BFE(cIGZSpinnerImage_009C4BFE *image) = 0;
	virtual bool GetButtonImage_009C4BFE(cIGZSpinnerImage_009C4BFE **image) = 0;
	virtual bool SetButtonImageArea_009C4BFE(const cRZRect *area) = 0;
	virtual bool GetButtonImageArea_009C4BFE(cRZRect *area) = 0;
	virtual bool SetFont_009C4BFE(cIGZSpinnerFont_009C4BFE *font) = 0;             // 19
	virtual bool SetFontStyle_009C4BFE(uint32_t style) = 0;
	virtual bool GetFontStyle_009C4BFE(uint32_t *style) = 0;
	virtual bool SetFontColorRaw_009C4BFE(int32_t index, uint32_t color) = 0;    // 22
	virtual bool SetFontColorRef_009C4BFE(int32_t index, uint32_t color) = 0;
	virtual bool GetFontColorRaw_009C4BFE(int32_t index, uint32_t *color) = 0;
	virtual bool GetFontColorRef_009C4BFE(int32_t index, uint32_t *color) = 0;
	virtual bool ClearFontColor_009C4BFE(int32_t index) = 0;
	virtual bool SetTextAlignment_009C4BFE(int32_t value) = 0;            // 27
	virtual bool GetTextAlignment_009C4BFE(int32_t *value) = 0;
	virtual bool SetGutters_009C4BFE(uint8_t x, uint8_t y) = 0;
	virtual bool GetGutters_009C4BFE(uint8_t *x, uint8_t *y) = 0;
	virtual bool SetOutlineColors_009C4BFE(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 31
	virtual bool GetOutlineColors_009C4BFE(uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d) = 0;
	virtual bool SetOutlineColor_009C4BFE(int32_t index, const uint32_t *color) = 0;
	virtual bool GetOutlineColor_009C4BFE(int32_t index, uint32_t *color) = 0;
};

class cGZWinSpinner_009C4BFE : public cGZWin, public cIGZWinSpinner_009C4BFE
{
public:
	cGZWinSpinner_009C4BFE();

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
	virtual ~cGZWinSpinner_009C4BFE();
	virtual cIGZWin *AsIGZWin();
	virtual bool SetSpinnerType_009C4BFE(int32_t type);
	virtual bool GetSpinnerType_009C4BFE(int32_t *type);
	virtual bool SetSpinnerFlag_009C4BFE(int32_t flag, bool enabled);
	virtual bool GetSpinnerFlag_009C4BFE(uint32_t flag);
	virtual int32_t GetValue();
	virtual bool SetValue(int32_t value);
	virtual bool SetMinMax(int32_t min, int32_t max);
	virtual bool GetMinMax(int32_t *min, int32_t *max);
	virtual bool SetStepSize_009C4BFE(int32_t value);
	virtual bool GetStepSize_009C4BFE(int32_t *value);
	virtual bool SetImage(cIGZSpinnerImage_009C4BFE *image, const cRZRect *area);
	virtual bool SetButtonImage_009C4BFE(cIGZSpinnerImage_009C4BFE *image);
	virtual bool GetButtonImage_009C4BFE(cIGZSpinnerImage_009C4BFE **image);
	virtual bool SetButtonImageArea_009C4BFE(const cRZRect *area);
	virtual bool GetButtonImageArea_009C4BFE(cRZRect *area);
	virtual bool SetFont_009C4BFE(cIGZSpinnerFont_009C4BFE *newFont);
	virtual bool SetFontStyle_009C4BFE(uint32_t style);
	virtual bool GetFontStyle_009C4BFE(uint32_t *style);
	virtual bool SetFontColorRaw_009C4BFE(int32_t index, uint32_t color);
	virtual bool SetFontColorRef_009C4BFE(int32_t index, uint32_t color);
	virtual bool GetFontColorRaw_009C4BFE(int32_t index, uint32_t *color);
	virtual bool GetFontColorRef_009C4BFE(int32_t index, uint32_t *color);
	virtual bool ClearFontColor_009C4BFE(int32_t index);
	virtual bool SetTextAlignment_009C4BFE(int32_t value);
	virtual bool GetTextAlignment_009C4BFE(int32_t *value);
	virtual bool SetGutters_009C4BFE(uint8_t x, uint8_t y);
	virtual bool GetGutters_009C4BFE(uint8_t *x, uint8_t *y);
	virtual bool SetOutlineColors_009C4BFE(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool GetOutlineColors_009C4BFE(uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d);
	virtual bool SetOutlineColor_009C4BFE(int32_t index, const uint32_t *color);
	virtual bool GetOutlineColor_009C4BFE(int32_t index, uint32_t *color);
	bool CalcMousePos_009C4BFE(int32_t *pos, int32_t x, int32_t z);   // 0x009C4840
	bool SetCaptionFromValue_009C4BFE();   // 0x009C4B19
	void RequeryArea_009C4BFE();           // 0x009C4BBC
	void CalcImageArea_009C4BFE();         // 0x009C4D02
	void PaintButtons_009C4BFE(int32_t x); // 0x009C4E36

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
	cRZAutoRefCountA_009C4BFE<cIGZSpinnerFont_009C4BFE> font;   // +0x11C
	uint32_t fontStyle;                       // +0x120
	int16_t lineHeight;                       // +0x124
	uint8_t textAlignment;                    // +0x126
	uint8_t unknown127;
	cFontColor_009C4BFE fontColors[3];                 // +0x128
	cRZAutoRefCountA_009C4BFE<cIGZSpinnerImage_009C4BFE> buttonImage;   // +0x134
	cRZRect buttonImageArea;                  // +0x138
	int16_t unknown148;
	int16_t unknown14A;
	int32_t unknown14C;
	int32_t unknown150;
	uint8_t gutterX, gutterY;                 // +0x154
	uint8_t unknown156[2];
	cFontColor_009C4BFE outlineColors[4];              // +0x158
	uint16_t unknown168;
	uint16_t unknown16A;
	uint32_t bevelColor;   // +0x16C
};

class cIObjB_009C4BFE
{
public:
	virtual void U0_009C4BFE() = 0;
	virtual void U1_009C4BFE() = 0;
	virtual void U2_009C4BFE() = 0;
	virtual void U3_009C4BFE() = 0;
	virtual void U4_009C4BFE() = 0;
	virtual void U5_009C4BFE() = 0;
	virtual void U6_009C4BFE() = 0;
	virtual void U7_009C4BFE() = 0;
	virtual void U8_009C4BFE() = 0;
	virtual void U9_009C4BFE() = 0;
	virtual void U10() = 0;
	virtual void U11() = 0;
	virtual void U12() = 0;
	virtual void U13() = 0;
	virtual void U14() = 0;
	virtual void U15() = 0;
	virtual void FormatB_009C4BFE(int64_t v, cIGZString *out, int32_t z) = 0;   // slot 16
	virtual void U17() = 0;
	virtual void FormatA_009C4BFE(int64_t v, cIGZString *out) = 0;   // slot 18
};

class cIService913D7A_009C4BFE
{
public:
	virtual void S0_009C4BFE() = 0;
	virtual void S1_009C4BFE() = 0;
	virtual void S2_009C4BFE() = 0;
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5_009C4BFE() = 0;
	virtual void S6_009C4BFE() = 0;
	virtual void S7_009C4BFE() = 0;
	virtual void S8() = 0;
	virtual void S9_009C4BFE() = 0;
	virtual void S10_009C4BFE() = 0;
	virtual void S11_009C4BFE() = 0;
	virtual void S12() = 0;
	virtual void S13_009C4BFE() = 0;
	virtual void S14_009C4BFE() = 0;
	virtual void S15_009C4BFE() = 0;
	virtual void S16() = 0;
	virtual void S17_009C4BFE() = 0;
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
	virtual void S30_009C4BFE() = 0;
	virtual void S31_009C4BFE() = 0;
	virtual void S32() = 0;
	virtual void S33() = 0;
	virtual void S34() = 0;
	virtual void S35() = 0;
	virtual void S36() = 0;
	virtual void S37_009C4BFE() = 0;
	virtual cIObjB_009C4BFE *GetObj(int32_t n) = 0;   // slot 38
};

cIService913D7A_009C4BFE *RZGetService913D7A_009C4BFE();   // 0x00913D7A
void RZDrawBevelRect(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, bool raised, int32_t width);   // 0x008D9900

#pragma code_seg(".text$009C4BFE")
bool cGZWinSpinner_009C4BFE::Init()
{
    if (spinnerType < 0 || spinnerType > 2)
    {
        return false;
    }
    cIGZFontService_009C4BFE *svc = RZGetFontService_009C4BFE();
    if (!buttonImage)
    {
        if (svc)
        {
            static_cast<cIGZWinSpinner_009C4BFE *>(this)->SetImage(svc->GetImage(0x68963ED6), NULL);
        }
    }
    if (svc && !font && spinnerType != 0)
    {
        cIGZSpinnerFont_009C4BFE *f = svc->GetFont(fontStyle);
        if (!f)
        {
            f = svc->GetFont(0x68963C4C);
        }
        SetFont_009C4BFE(f);
    }
    if (GetW() < 1)
    {
        SetW(1);
    }
    if (GetH() < 1)
    {
        SetH(1);
    }
    SetCaptionFromValue_009C4BFE();
    return cGZWin::Init();
}
#pragma code_seg()
// submitted: noratheexplora
