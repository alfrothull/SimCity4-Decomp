// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include <float.h>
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

#pragma warning(disable: 4716)
typedef void (__cdecl *TimerFunc)(void *arg);
class cIGZScheduler_009BCE3D;
class cRZCallbackTimer_009BCE3D
{
public:
	cRZCallbackTimer_009BCE3D();   // 0x00932C23
	virtual ~cRZCallbackTimer_009BCE3D();
	virtual bool SetResolution_009BCE3D(uint32_t period);
	virtual bool GetResolution_009BCE3D(uint32_t *out);
	virtual bool SetPeriod_009BCE3D(uint32_t interval);
	virtual bool GetPeriod_009BCE3D(uint32_t *out);
	virtual bool StartPeriodic_009BCE3D(uint32_t interval, cIGZUnknown *userObj);
	virtual bool StartOneShot_009BCE3D(uint32_t delay, cIGZUnknown *userObj);
	virtual bool Stop_009BCE3D();
	virtual bool IsRunning_009BCE3D();
	virtual bool SetCallback_009BCE3D(TimerFunc func, void *arg);
	virtual bool SetCallback2_009BCE3D(TimerFunc func, void *arg);
	virtual bool SetEnabled_009BCE3D(bool enable);
	virtual bool Unused12();
private:
	bool enabled;
	TimerFunc func;
	void *arg;
	uint32_t period;
	uint32_t interval;
	bool running;
	bool oneShot;
	uint32_t handle;
	cIGZScheduler_009BCE3D *scheduler;
	cIGZUnknown *userObj;
};

class cIGZFont_009BCE3D;
class cIGZBtnService_009BCE3D : public cIGZUnknown
{
public:
	virtual void Unused03(); virtual void Unused04();
	virtual cIGZFont_009BCE3D *GetFont(uint32_t id);   // slot 5
};
cIGZBtnService_009BCE3D *RZGetBtnService_009BCE3D();   // 0x00913C72
class cIGZPieScroll_009BCE3D : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // slot 3
};

// ---- cGZWinTextEdit_009BCE3D (name from iid 0x231A1C57 = cIGZWinTextEdit): cGZWin first,
// the 90-slot interface at +0xD8.

class cIGZWinTextEditX_009BCE3D : public cIGZUnknown
{
public:
	virtual void S3() = 0;   // 3
	virtual void S4() = 0;   // 4
	virtual void S5_009BCE3D() = 0;   // 5
	virtual void S6_009BCE3D() = 0;   // 6
	virtual void S7_009BCE3D() = 0;   // 7
	virtual uint32_t Slot8_009BCE3D() = 0;   // 8
	virtual void SetFont_009BCE3D(cIGZFont_009BCE3D *font) = 0;   // 9
	virtual bool SetFontID_009BCE3D(uint32_t id) = 0;   // 10
	virtual bool GetFontID_009BCE3D(uint32_t *id) = 0;   // 11
	virtual bool SetFontColorIdx_009BCE3D(int32_t idx, uint32_t c) = 0;   // 12
	virtual bool SetFontColorAll_009BCE3D(uint32_t c) = 0;   // 13
	virtual bool GetFontColorIdx_009BCE3D(int32_t idx, uint32_t *out) = 0;   // 14
	virtual bool SetColorX_009BCE3D(int32_t index, uint32_t value) = 0;   // 15
	virtual bool GetColorX_009BCE3D(int32_t index, uint32_t *value) = 0;   // 16
	virtual bool ClearFontColor_009BCE3D(int32_t idx) = 0;   // 17
	virtual void SetCaretColor_009BCE3D(uint32_t c) = 0;   // 18
	virtual void S19() = 0;   // 19
	virtual void S20() = 0;   // 20
	virtual void S21() = 0;   // 21
	virtual void S22() = 0;   // 22
	virtual void SetHighlightColor_009BCE3D(uint32_t c) = 0;   // 23
	virtual void GetOutline_009BCE3D(uint32_t *color, uint8_t *flag) = 0;   // 24
	virtual void SetBackground_009BCE3D(cIGZUnknown *image, uint8_t flag) = 0;   // 25
	virtual void ScrollLineUp_009BCE3D() = 0;   // 26
	virtual void ScrollLineDown_009BCE3D() = 0;   // 27
	virtual void S28() = 0;   // 28
	virtual void S29() = 0;   // 29
	virtual void S30_009BCE3D() = 0;   // 30
	virtual void S31_009BCE3D() = 0;   // 31
	virtual void S32() = 0;   // 32
	virtual void S33() = 0;   // 33
	virtual void S34() = 0;   // 34
	virtual void S35() = 0;   // 35
	virtual void S36() = 0;   // 36
	virtual void SetOutlineUse_009BCE3D(bool on, uint32_t color) = 0;   // 37
	virtual void S38() = 0;   // 38
	virtual void S39_009BCE3D() = 0;   // 39
	virtual void S40() = 0;   // 40
	virtual void S41_009BCE3D() = 0;   // 41
	virtual void SetGutter_009BCE3D(uint32_t value) = 0;   // 42
	virtual void S43_009BCE3D() = 0;   // 43
	virtual void S44_009BCE3D() = 0;   // 44
	virtual void S45_009BCE3D() = 0;   // 45
	virtual void S46_009BCE3D() = 0;   // 46
	virtual void S47() = 0;   // 47
	virtual void S48() = 0;   // 48
	virtual void S49() = 0;   // 49
	virtual void Slot50(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 50
	virtual void Slot51_009BCE3D(uint32_t a, uint32_t b, uint32_t c) = 0;   // 51
	virtual void S52() = 0;   // 52
	virtual void Slot53_009BCE3D(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;   // 53
	virtual void Slot54_009BCE3D(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 54
	virtual void Slot55_009BCE3D(uint32_t a, uint32_t b, uint32_t c) = 0;   // 55
	virtual void S56_009BCE3D() = 0;   // 56
	virtual void S57_009BCE3D() = 0;   // 57
	virtual void S58_009BCE3D() = 0;   // 58
	virtual void Slot59_009BCE3D(int32_t &a, int32_t &b, int32_t x, int32_t z) = 0;   // 59
	virtual void S60_009BCE3D() = 0;   // 60
	virtual void S61_009BCE3D() = 0;   // 61
	virtual void Slot62(uint32_t a, uint32_t b, uint32_t &index) = 0;   // 62
	virtual void S63_009BCE3D() = 0;   // 63
	virtual bool SetFlagX_009BCE3D(bool v) = 0;   // 64
	virtual bool GetFlagX_009BCE3D() = 0;   // 65
	virtual void S66_009BCE3D() = 0;   // 66
	virtual bool GetValA_009BCE3D(uint32_t *out) = 0;   // 67
	virtual void Slot68_009BCE3D(int32_t a, int32_t b) = 0;   // 68
	virtual bool GetValB_009BCE3D(uint32_t *a, uint32_t *b) = 0;   // 69
	virtual void S70_009BCE3D() = 0;   // 70
	virtual void S71_009BCE3D() = 0;   // 71
	virtual bool SetBlinkPeriod_009BCE3D(uint32_t v) = 0;   // 72
	virtual bool GetBlinkPeriod_009BCE3D(uint32_t *out) = 0;   // 73
	virtual bool GetValC_009BCE3D(uint32_t *a, uint32_t *b) = 0;   // 74
	virtual void S75_009BCE3D() = 0;   // 75
	virtual void AddEditFlag_009BCE3D(uint32_t f) = 0;   // 76
	virtual void SetEditFlags_009BCE3D(uint32_t f) = 0;   // 77
	virtual void RemoveEditFlag_009BCE3D(uint32_t f) = 0;   // 78
	virtual bool HasEditFlag_009BCE3D(uint32_t f) = 0;   // 79
	virtual void S80_009BCE3D() = 0;   // 80
	virtual void S81_009BCE3D() = 0;   // 81
	virtual void S82_009BCE3D() = 0;   // 82
	virtual void S83_009BCE3D() = 0;   // 83
	virtual void S84_009BCE3D() = 0;   // 84
	virtual bool GetImageA_009BCE3D(void **image, cRZRect *area) = 0;   // 85
	virtual bool GetImageB_009BCE3D(void **image, cRZRect *area) = 0;   // 86
	virtual void S87_009BCE3D() = 0;   // 87
	virtual void S88_009BCE3D() = 0;   // 88
	virtual bool SetValD_009BCE3D(int32_t idx, uint32_t v) = 0;   // 89
};

class cGZWinTextEdit_009BCE3D : public cGZWin, public cIGZWinTextEditX_009BCE3D
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnSetFocus(cIGZWin *lostFocus);
	virtual bool GZOnKillFocus(cIGZWin *gainedFocus);
	virtual bool GZOnMouseDownR(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseWheel(int32_t x, int32_t z, uint32_t flags, int32_t delta);
	virtual void SetFillColor(uint32_t color);
	virtual bool SetFillColor(cRZColor color);
	void ToggleCaretVisibility_009BCE3D();   // 0x009BC60E
	void MakeCaretVisible_009BCE3D();   // 0x009BC635
	uint32_t CalculateVisibleWidth_009BCE3D();   // 0x009BCBC5
	uint32_t CalculateVisibleHeight_009BCE3D();   // 0x009BCC0E
	void SetScrollBarSizes();   // 0x009BCE3D
	void StartScrollTimer_009BCE3D();   // 0x009BCC74
	void StopScrollTimer_009BCE3D();   // 0x009BCC93
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	void TrimTrailingNewline_009BCE3D();   // 0x009BD0AF
	virtual uint32_t Slot8_009BCE3D();   // 8
	virtual void SetFont_009BCE3D(cIGZFont_009BCE3D *font);   // 9
	virtual bool SetFontID_009BCE3D(uint32_t id);   // 10
	virtual bool GetFontID_009BCE3D(uint32_t *id);   // 11
	virtual bool SetFontColorIdx_009BCE3D(int32_t idx, uint32_t c);   // 12
	virtual bool SetFontColorAll_009BCE3D(uint32_t c);   // 13
	virtual bool GetFontColorIdx_009BCE3D(int32_t idx, uint32_t *out);   // 14
	virtual bool SetColorX_009BCE3D(int32_t index, uint32_t value);   // 15
	virtual bool GetColorX_009BCE3D(int32_t index, uint32_t *value);   // 16
	virtual bool ClearFontColor_009BCE3D(int32_t idx);   // 17
	virtual void SetCaretColor_009BCE3D(uint32_t c);   // 18
	virtual void SetHighlightColor_009BCE3D(uint32_t c);   // 23
	virtual void GetOutline_009BCE3D(uint32_t *color, uint8_t *flag);   // 24
	virtual void SetBackground_009BCE3D(cIGZUnknown *image, uint8_t flag);   // 25
	virtual void ScrollLineUp_009BCE3D();   // 26
	virtual void ScrollLineDown_009BCE3D();   // 27
	virtual void SetOutlineUse_009BCE3D(bool on, uint32_t color);   // 37
	virtual void SetGutter_009BCE3D(uint32_t value);   // 42
	virtual void Slot50(uint32_t a, uint32_t b, uint32_t c, uint32_t d);   // 50
	virtual void Slot51_009BCE3D(uint32_t a, uint32_t b, uint32_t c);   // 51
	virtual void Slot53_009BCE3D(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);   // 53
	virtual void Slot54_009BCE3D(uint32_t a, uint32_t b, uint32_t c, uint32_t d);   // 54
	virtual void Slot55_009BCE3D(uint32_t a, uint32_t b, uint32_t c);   // 55
	virtual void Slot59_009BCE3D(int32_t &a, int32_t &b, int32_t x, int32_t z);   // 59
	virtual void Slot62(uint32_t a, uint32_t b, uint32_t &index);   // 62
	virtual bool SetFlagX_009BCE3D(bool v);   // 64
	virtual bool GetFlagX_009BCE3D();   // 65
	virtual bool GetValA_009BCE3D(uint32_t *out);   // 67
	virtual void Slot68_009BCE3D(int32_t a, int32_t b);   // 68
	virtual bool GetValB_009BCE3D(uint32_t *a, uint32_t *b);   // 69
	virtual bool SetBlinkPeriod_009BCE3D(uint32_t v);   // 72
	virtual bool GetBlinkPeriod_009BCE3D(uint32_t *out);   // 73
	virtual bool GetValC_009BCE3D(uint32_t *a, uint32_t *b);   // 74
	virtual void AddEditFlag_009BCE3D(uint32_t f);   // 76
	virtual void SetEditFlags_009BCE3D(uint32_t f);   // 77
	virtual void RemoveEditFlag_009BCE3D(uint32_t f);   // 78
	virtual bool HasEditFlag_009BCE3D(uint32_t f);   // 79
	virtual bool GetImageA_009BCE3D(void **image, cRZRect *area);   // 85
	virtual bool GetImageB_009BCE3D(void **image, cRZRect *area);   // 86
	virtual bool SetValD_009BCE3D(int32_t idx, uint32_t v);   // 89
	bool StartCaretTimer_009BCE3D(bool on);   // 0x009BC65C

protected:
	uint8_t padDC[0xe0 - 0xdc];
	char *text;                  // +0xE0
	uint8_t padE4[0x118 - 0xe4];
	uint32_t lineCount;          // +0x118
	uint32_t textLen;            // +0x11C
	uint8_t pad120[4];
	uint32_t m124;               // +0x124
	uint32_t editFlags;          // +0x128
	uint8_t pad12C[0x158 - 0x12c];
	int32_t textX, textY, textW, textH;   // +0x158
	uint8_t pad168[0x1c0 - 0x168];
	uint32_t caretColor, highlightColor, outlineColor;   // +0x1C0
	uint8_t pad1CC[0x1d4 - 0x1cc];
	cIGZPieScroll_009BCE3D *vScroll;   // +0x1D4
	cIGZPieScroll_009BCE3D *hScroll;   // +0x1D8

};

// 0x009BCE3D: puts the horizontal scroll bar along the bottom edge and the vertical one along the right edge;
// when both are there, each leaves the corner free for the other.
#pragma code_seg(".text$009BCE3D")
void cGZWinTextEdit_009BCE3D::SetScrollBarSizes()
{
	if (vScroll && hScroll)
	{
		hScroll->AsIGZWin()->SetArea(0, GetH() - hScroll->AsIGZWin()->GetH(), GetW() - vScroll->AsIGZWin()->GetW(), GetH());
		vScroll->AsIGZWin()->SetArea(GetW() - vScroll->AsIGZWin()->GetW() + 1, 0, GetW(), GetH() - hScroll->AsIGZWin()->GetH());
	}
	else if (vScroll)
		vScroll->AsIGZWin()->SetArea(GetW() - vScroll->AsIGZWin()->GetW() + 1, 0, GetW(), GetH());
	else if (hScroll)
		hScroll->AsIGZWin()->SetArea(0, GetH() - hScroll->AsIGZWin()->GetH(), GetW(), GetH());
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
