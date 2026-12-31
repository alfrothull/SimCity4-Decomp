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
class cIGZScheduler_009BCBC5;
class cRZCallbackTimer_009BCBC5
{
public:
	cRZCallbackTimer_009BCBC5();   // 0x00932C23
	virtual ~cRZCallbackTimer_009BCBC5();
	virtual bool SetResolution_009BCBC5(uint32_t period);
	virtual bool GetResolution_009BCBC5(uint32_t *out);
	virtual bool SetPeriod_009BCBC5(uint32_t interval);
	virtual bool GetPeriod_009BCBC5(uint32_t *out);
	virtual bool StartPeriodic_009BCBC5(uint32_t interval, cIGZUnknown *userObj);
	virtual bool StartOneShot_009BCBC5(uint32_t delay, cIGZUnknown *userObj);
	virtual bool Stop_009BCBC5();
	virtual bool IsRunning_009BCBC5();
	virtual bool SetCallback_009BCBC5(TimerFunc func, void *arg);
	virtual bool SetCallback2_009BCBC5(TimerFunc func, void *arg);
	virtual bool SetEnabled_009BCBC5(bool enable);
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
	cIGZScheduler_009BCBC5 *scheduler;
	cIGZUnknown *userObj;
};

class cIGZFont_009BCBC5;
class cIGZBtnService_009BCBC5 : public cIGZUnknown
{
public:
	virtual void Unused03(); virtual void Unused04();
	virtual cIGZFont_009BCBC5 *GetFont(uint32_t id);   // slot 5
};
cIGZBtnService_009BCBC5 *RZGetBtnService_009BCBC5();   // 0x00913C72
class cIGZPieScroll_009BCBC5 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // slot 3
};

// ---- cGZWinTextEdit_009BCBC5 (name from iid 0x231A1C57 = cIGZWinTextEdit): cGZWin first,
// the 90-slot interface at +0xD8. Data is reached by offset (AT32/AT8 from
// `this`: object start in cGZWin overrides, +0xD8 in interface methods).
#define AT32(o) (*(int32_t *)((char *)this + (o)))
#define AT8(o) (*(uint8_t *)((char *)this + (o)))

class cIGZWinTextEditX_009BCBC5 : public cIGZUnknown
{
public:
	virtual void S3() = 0;   // 3
	virtual void S4() = 0;   // 4
	virtual void S5_009BCBC5() = 0;   // 5
	virtual void S6_009BCBC5() = 0;   // 6
	virtual void S7_009BCBC5() = 0;   // 7
	virtual uint32_t Slot8_009BCBC5() = 0;   // 8
	virtual void SetFont_009BCBC5(cIGZFont_009BCBC5 *font) = 0;   // 9
	virtual bool SetFontID_009BCBC5(uint32_t id) = 0;   // 10
	virtual bool GetFontID_009BCBC5(uint32_t *id) = 0;   // 11
	virtual bool SetFontColorIdx_009BCBC5(int32_t idx, uint32_t c) = 0;   // 12
	virtual bool SetFontColorAll_009BCBC5(uint32_t c) = 0;   // 13
	virtual bool GetFontColorIdx_009BCBC5(int32_t idx, uint32_t *out) = 0;   // 14
	virtual bool SetColorX_009BCBC5(int32_t index, uint32_t value) = 0;   // 15
	virtual bool GetColorX_009BCBC5(int32_t index, uint32_t *value) = 0;   // 16
	virtual bool ClearFontColor_009BCBC5(int32_t idx) = 0;   // 17
	virtual void SetCaretColor_009BCBC5(uint32_t c) = 0;   // 18
	virtual void S19() = 0;   // 19
	virtual void S20() = 0;   // 20
	virtual void S21() = 0;   // 21
	virtual void S22() = 0;   // 22
	virtual void SetHighlightColor_009BCBC5(uint32_t c) = 0;   // 23
	virtual void GetOutline_009BCBC5(uint32_t *color, uint8_t *flag) = 0;   // 24
	virtual void SetBackground_009BCBC5(cIGZUnknown *image, uint8_t flag) = 0;   // 25
	virtual void ScrollLineUp_009BCBC5() = 0;   // 26
	virtual void ScrollLineDown_009BCBC5() = 0;   // 27
	virtual void S28() = 0;   // 28
	virtual void S29() = 0;   // 29
	virtual void S30_009BCBC5() = 0;   // 30
	virtual void S31_009BCBC5() = 0;   // 31
	virtual void S32() = 0;   // 32
	virtual void S33() = 0;   // 33
	virtual void S34() = 0;   // 34
	virtual void S35() = 0;   // 35
	virtual void S36() = 0;   // 36
	virtual void SetOutlineUse_009BCBC5(bool on, uint32_t color) = 0;   // 37
	virtual void S38() = 0;   // 38
	virtual void S39_009BCBC5() = 0;   // 39
	virtual void S40() = 0;   // 40
	virtual void S41_009BCBC5() = 0;   // 41
	virtual void SetGutter_009BCBC5(uint32_t value) = 0;   // 42
	virtual void S43_009BCBC5() = 0;   // 43
	virtual void S44_009BCBC5() = 0;   // 44
	virtual void S45_009BCBC5() = 0;   // 45
	virtual void S46_009BCBC5() = 0;   // 46
	virtual void S47() = 0;   // 47
	virtual void S48() = 0;   // 48
	virtual void S49() = 0;   // 49
	virtual void Slot50(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 50
	virtual void Slot51_009BCBC5(uint32_t a, uint32_t b, uint32_t c) = 0;   // 51
	virtual void S52() = 0;   // 52
	virtual void Slot53_009BCBC5(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;   // 53
	virtual void Slot54_009BCBC5(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 54
	virtual void Slot55_009BCBC5(uint32_t a, uint32_t b, uint32_t c) = 0;   // 55
	virtual void S56_009BCBC5() = 0;   // 56
	virtual void S57_009BCBC5() = 0;   // 57
	virtual void S58_009BCBC5() = 0;   // 58
	virtual void Slot59_009BCBC5(int32_t &a, int32_t &b, int32_t x, int32_t z) = 0;   // 59
	virtual void S60_009BCBC5() = 0;   // 60
	virtual void S61_009BCBC5() = 0;   // 61
	virtual void Slot62(uint32_t a, uint32_t b, uint32_t &index) = 0;   // 62
	virtual void S63_009BCBC5() = 0;   // 63
	virtual bool SetFlagX_009BCBC5(bool v) = 0;   // 64
	virtual bool GetFlagX_009BCBC5() = 0;   // 65
	virtual void S66_009BCBC5() = 0;   // 66
	virtual bool GetValA_009BCBC5(uint32_t *out) = 0;   // 67
	virtual void Slot68_009BCBC5(int32_t a, int32_t b) = 0;   // 68
	virtual bool GetValB_009BCBC5(uint32_t *a, uint32_t *b) = 0;   // 69
	virtual void S70_009BCBC5() = 0;   // 70
	virtual void S71_009BCBC5() = 0;   // 71
	virtual bool SetBlinkPeriod_009BCBC5(uint32_t v) = 0;   // 72
	virtual bool GetBlinkPeriod_009BCBC5(uint32_t *out) = 0;   // 73
	virtual bool GetValC_009BCBC5(uint32_t *a, uint32_t *b) = 0;   // 74
	virtual void S75_009BCBC5() = 0;   // 75
	virtual void AddEditFlag_009BCBC5(uint32_t f) = 0;   // 76
	virtual void SetEditFlags_009BCBC5(uint32_t f) = 0;   // 77
	virtual void RemoveEditFlag_009BCBC5(uint32_t f) = 0;   // 78
	virtual bool HasEditFlag_009BCBC5(uint32_t f) = 0;   // 79
	virtual void S80_009BCBC5() = 0;   // 80
	virtual void S81_009BCBC5() = 0;   // 81
	virtual void S82_009BCBC5() = 0;   // 82
	virtual void S83_009BCBC5() = 0;   // 83
	virtual void S84_009BCBC5() = 0;   // 84
	virtual bool GetImageA_009BCBC5(void **image, cRZRect *area) = 0;   // 85
	virtual bool GetImageB_009BCBC5(void **image, cRZRect *area) = 0;   // 86
	virtual void S87_009BCBC5() = 0;   // 87
	virtual void S88_009BCBC5() = 0;   // 88
	virtual bool SetValD_009BCBC5(int32_t idx, uint32_t v) = 0;   // 89
};

class cGZWinTextEdit_009BCBC5 : public cGZWin, public cIGZWinTextEditX_009BCBC5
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
	void BlinkToggle_009BCBC5();   // 0x009BC60E
	void BlinkOn_009BCBC5();   // 0x009BC635
	uint32_t AvailW();   // 0x009BCBC5
	uint32_t AvailH();   // 0x009BCC0E
	void StartScrollTimer_009BCBC5();   // 0x009BCC74
	void StopScrollTimer_009BCBC5();   // 0x009BCC93
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	void TrimTrailingNewline_009BCBC5();   // 0x009BD0AF
	virtual uint32_t Slot8_009BCBC5();   // 8
	virtual void SetFont_009BCBC5(cIGZFont_009BCBC5 *font);   // 9
	virtual bool SetFontID_009BCBC5(uint32_t id);   // 10
	virtual bool GetFontID_009BCBC5(uint32_t *id);   // 11
	virtual bool SetFontColorIdx_009BCBC5(int32_t idx, uint32_t c);   // 12
	virtual bool SetFontColorAll_009BCBC5(uint32_t c);   // 13
	virtual bool GetFontColorIdx_009BCBC5(int32_t idx, uint32_t *out);   // 14
	virtual bool SetColorX_009BCBC5(int32_t index, uint32_t value);   // 15
	virtual bool GetColorX_009BCBC5(int32_t index, uint32_t *value);   // 16
	virtual bool ClearFontColor_009BCBC5(int32_t idx);   // 17
	virtual void SetCaretColor_009BCBC5(uint32_t c);   // 18
	virtual void SetHighlightColor_009BCBC5(uint32_t c);   // 23
	virtual void GetOutline_009BCBC5(uint32_t *color, uint8_t *flag);   // 24
	virtual void SetBackground_009BCBC5(cIGZUnknown *image, uint8_t flag);   // 25
	virtual void ScrollLineUp_009BCBC5();   // 26
	virtual void ScrollLineDown_009BCBC5();   // 27
	virtual void SetOutlineUse_009BCBC5(bool on, uint32_t color);   // 37
	virtual void SetGutter_009BCBC5(uint32_t value);   // 42
	virtual void Slot50(uint32_t a, uint32_t b, uint32_t c, uint32_t d);   // 50
	virtual void Slot51_009BCBC5(uint32_t a, uint32_t b, uint32_t c);   // 51
	virtual void Slot53_009BCBC5(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);   // 53
	virtual void Slot54_009BCBC5(uint32_t a, uint32_t b, uint32_t c, uint32_t d);   // 54
	virtual void Slot55_009BCBC5(uint32_t a, uint32_t b, uint32_t c);   // 55
	virtual void Slot59_009BCBC5(int32_t &a, int32_t &b, int32_t x, int32_t z);   // 59
	virtual void Slot62(uint32_t a, uint32_t b, uint32_t &index);   // 62
	virtual bool SetFlagX_009BCBC5(bool v);   // 64
	virtual bool GetFlagX_009BCBC5();   // 65
	virtual bool GetValA_009BCBC5(uint32_t *out);   // 67
	virtual void Slot68_009BCBC5(int32_t a, int32_t b);   // 68
	virtual bool GetValB_009BCBC5(uint32_t *a, uint32_t *b);   // 69
	virtual bool SetBlinkPeriod_009BCBC5(uint32_t v);   // 72
	virtual bool GetBlinkPeriod_009BCBC5(uint32_t *out);   // 73
	virtual bool GetValC_009BCBC5(uint32_t *a, uint32_t *b);   // 74
	virtual void AddEditFlag_009BCBC5(uint32_t f);   // 76
	virtual void SetEditFlags_009BCBC5(uint32_t f);   // 77
	virtual void RemoveEditFlag_009BCBC5(uint32_t f);   // 78
	virtual bool HasEditFlag_009BCBC5(uint32_t f);   // 79
	virtual bool GetImageA_009BCBC5(void **image, cRZRect *area);   // 85
	virtual bool GetImageB_009BCBC5(void **image, cRZRect *area);   // 86
	virtual bool SetValD_009BCBC5(int32_t idx, uint32_t v);   // 89
	bool SetBlinking_009BCBC5(bool on);   // 0x009BC65C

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
	cIGZUnknown *vScroll;   // +0x1D4 (held as the base interface, as in the integrated cGZWinGrid::GetCellArea)
	cIGZUnknown *hScroll;   // +0x1D8

};

#pragma code_seg(".text$009BCBC5")
uint32_t cGZWinTextEdit_009BCBC5::AvailW()
{
	uint32_t sbw = vScroll ? static_cast<cIGZPieScroll_009BCBC5 *>(vScroll)->AsIGZWin()->GetW() : 0;
	uint32_t margin = textX << 1;
	uint32_t w = GetW();
	if (w >= margin + sbw)
		return w - margin - sbw;
	return 0;
}

#pragma code_seg(".text$009BCC0E")
uint32_t cGZWinTextEdit_009BCBC5::AvailH()
{
	uint32_t sbh = hScroll ? static_cast<cIGZPieScroll_009BCBC5 *>(hScroll)->AsIGZWin()->GetH() : 0;
	uint32_t margin = textY << 1;
	uint32_t h = GetH();
	if (h >= margin + sbh)
		return h - margin - sbh;
	return 0;
}


// (the interface half of the object: methods compiled with this at +0xD8)
struct cTextEditI_009BCBC5
{
	void *vptr;
	uint8_t pad04[0x50 - 4];
	uint32_t editFlags;   // +0x50
	uint8_t pad54[0x80 - 0x54];
	int32_t textX, textY, textW, textH;   // +0x80
	uint8_t pad90[0xe8 - 0x90];
	uint32_t caretColor, highlightColor, outlineColor;   // +0xE8
	cGZWin *outer_009BCBC5() { return (cGZWin *)((char *)this - 0xd8); }
	void GetTextArea_009BCBC5(cRZRect *r);       // 0x009BD19B
	bool GetCaretColor_009BCBC5(uint32_t *out);  // 0x009BD399
	uint32_t GetHighlightColor_009BCBC5();       // 0x009BD47F
	void GetOutlineUse_009BCBC5(uint8_t *on, uint32_t *color);   // 0x009BD4E4
};


#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
