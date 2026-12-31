// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <list>
#include <vector>
#include <string>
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
class cIGZScheduler_009BDFC7;
class cRZCallbackTimer_009BDFC7
{
public:
	cRZCallbackTimer_009BDFC7();   // 0x00932C23
	virtual ~cRZCallbackTimer_009BDFC7();
	virtual bool SetPeriod_009BDFC7(uint32_t period);
	virtual bool GetPeriod_009BDFC7(uint32_t *out);
	virtual bool SetPeriod_2_009BDFC7(uint32_t interval);
	virtual bool GetPeriod_2_009BDFC7(uint32_t *out);
	virtual bool StartPeriodic_009BDFC7(uint32_t interval, cIGZUnknown *userObj);
	virtual bool StartOneShot_009BDFC7(uint32_t delay, cIGZUnknown *userObj);
	virtual bool Stop_009BDFC7();
	virtual bool IsRunning_009BDFC7();
	virtual bool SetCallback_009BDFC7(TimerFunc func, void *arg);
	virtual bool SetCallback2_009BDFC7(TimerFunc func, void *arg);
	virtual bool SetEnabled_009BDFC7(bool enable);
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
	cIGZScheduler_009BDFC7 *scheduler;
	cIGZUnknown *userObj;
};

class cIGZFont_009BDFC7;
class cIGZBtnService_009BDFC7 : public cIGZUnknown
{
public:
	virtual void Unused03(); virtual void Unused04();
	virtual cIGZFont_009BDFC7 *GetFont(uint32_t id);   // slot 5
};
cIGZBtnService_009BDFC7 *RZGetBtnService_009BDFC7();   // 0x00913C72
class cIGZPieScroll_009BDFC7 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // slot 3
};
class cIGZBtnWinMgr_009BDFC7 : public cIGZUnknown
{
public:
	virtual void Unused03(); virtual void Unused04(); virtual void Unused05();
	virtual void Unused06(); virtual void Unused07(); virtual void Unused08();
	virtual void Unused09(); virtual void Unused10(); virtual void Unused11();
	virtual void Unused12(); virtual void Unused13();
	virtual bool PostMsgData(cIGZWin *win, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3);   // slot 14
};
cIGZBtnWinMgr_009BDFC7 *RZGetBtnWinMgr_009BDFC7();   // 0x00913C46

// ---- cGZWinTextEdit_009BDFC7 (name from iid 0x231A1C57 = cIGZWinTextEdit): cGZWin first,
// the 90-slot interface at +0xD8. Data is reached by offset (AT32/AT8 from
// `this`: object start in cGZWin overrides, +0xD8 in interface methods).
#define AT32(o) (*(int32_t *)((char *)this + (o)))
#define AT8(o) (*(uint8_t *)((char *)this + (o)))

class cIGZWinTextEditX_009BDFC7 : public cIGZUnknown
{
public:
	virtual void S3() = 0;   // 3
	virtual void S4() = 0;   // 4
	virtual void S5_009BDFC7() = 0;   // 5
	virtual void S6_009BDFC7() = 0;   // 6
	virtual void S7_009BDFC7() = 0;   // 7
	virtual uint32_t Slot8_009BDFC7() = 0;   // 8
	virtual void SetFont_009BDFC7(cIGZFont_009BDFC7 *font) = 0;   // 9
	virtual bool SetFontID_009BDFC7(uint32_t id) = 0;   // 10
	virtual bool GetFontID_009BDFC7(uint32_t *id) = 0;   // 11
	virtual bool SetFontColorIdx_009BDFC7(int32_t idx, uint32_t c) = 0;   // 12
	virtual bool SetFontColorAll_009BDFC7(uint32_t c) = 0;   // 13
	virtual bool GetFontColorIdx_009BDFC7(int32_t idx, uint32_t *out) = 0;   // 14
	virtual bool SetColorX_009BDFC7(int32_t index, uint32_t value) = 0;   // 15
	virtual bool GetColorX_009BDFC7(int32_t index, uint32_t *value) = 0;   // 16
	virtual bool ClearFontColor_009BDFC7(int32_t idx) = 0;   // 17
	virtual void SetCaretColor_009BDFC7(uint32_t c) = 0;   // 18
	virtual void S19() = 0;   // 19
	virtual void S20() = 0;   // 20
	virtual void S21() = 0;   // 21
	virtual void S22() = 0;   // 22
	virtual void SetHighlightColor_009BDFC7(uint32_t c) = 0;   // 23
	virtual void GetOutline_009BDFC7(uint32_t *color, uint8_t *flag) = 0;   // 24
	virtual void SetBackground_009BDFC7(cIGZUnknown *image, uint8_t flag) = 0;   // 25
	virtual void ScrollLineUp_009BDFC7() = 0;   // 26
	virtual void ScrollLineDown_009BDFC7() = 0;   // 27
	virtual bool ScrollToStart() = 0;   // 28
	virtual void S29() = 0;   // 29
	virtual void S30_009BDFC7() = 0;   // 30
	virtual void S31_009BDFC7() = 0;   // 31
	virtual void S32() = 0;   // 32
	virtual void S33() = 0;   // 33
	virtual void S34() = 0;   // 34
	virtual void S35() = 0;   // 35
	virtual void S36() = 0;   // 36
	virtual void SetOutlineUse_009BDFC7(bool on, uint32_t color) = 0;   // 37
	virtual void S38() = 0;   // 38
	virtual void S39_009BDFC7() = 0;   // 39
	virtual void S40() = 0;   // 40
	virtual void S41_009BDFC7() = 0;   // 41
	virtual void SetGutter_009BDFC7(uint32_t value) = 0;   // 42
	virtual void S43_009BDFC7() = 0;   // 43
	virtual void S44_009BDFC7() = 0;   // 44
	virtual void S45_009BDFC7() = 0;   // 45
	virtual void S46_009BDFC7() = 0;   // 46
	virtual void S47() = 0;   // 47
	virtual void S48() = 0;   // 48
	virtual void S49() = 0;   // 49
	virtual void Slot50(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 50
	virtual void Slot51_009BDFC7(uint32_t a, uint32_t b, uint32_t c) = 0;   // 51
	virtual void S52() = 0;   // 52
	virtual void Slot53_009BDFC7(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;   // 53
	virtual void Slot54_009BDFC7(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 54
	virtual void Slot55_009BDFC7(uint32_t a, uint32_t b, uint32_t c) = 0;   // 55
	virtual void S56_009BDFC7() = 0;   // 56
	virtual void S57_009BDFC7() = 0;   // 57
	virtual void S58_009BDFC7() = 0;   // 58
	virtual void Slot59_009BDFC7(int32_t &a, int32_t &b, int32_t x, int32_t z) = 0;   // 59
	virtual void S60_009BDFC7() = 0;   // 60
	virtual void S61_009BDFC7() = 0;   // 61
	virtual void Slot62(uint32_t a, uint32_t b, uint32_t &index) = 0;   // 62
	virtual void S63_009BDFC7() = 0;   // 63
	virtual bool SetFlagX_009BDFC7(bool v) = 0;   // 64
	virtual bool GetFlagX_009BDFC7() = 0;   // 65
	virtual void S66_009BDFC7() = 0;   // 66
	virtual bool GetValA_009BDFC7(uint32_t *out) = 0;   // 67
	virtual void Slot68_009BDFC7(int32_t a, int32_t b) = 0;   // 68
	virtual bool GetValB_009BDFC7(uint32_t *a, uint32_t *b) = 0;   // 69
	virtual void S70_009BDFC7() = 0;   // 70
	virtual void S71_009BDFC7() = 0;   // 71
	virtual bool SetBlinkPeriod_009BDFC7(uint32_t v) = 0;   // 72
	virtual bool GetBlinkPeriod_009BDFC7(uint32_t *out) = 0;   // 73
	virtual bool GetValC_009BDFC7(uint32_t *a, uint32_t *b) = 0;   // 74
	virtual void S75_009BDFC7() = 0;   // 75
	virtual void AddEditFlag_009BDFC7(uint32_t f) = 0;   // 76
	virtual void SetEditFlags_009BDFC7(uint32_t f) = 0;   // 77
	virtual void RemoveEditFlag_009BDFC7(uint32_t f) = 0;   // 78
	virtual bool HasEditFlag_009BDFC7(uint32_t f) = 0;   // 79
	virtual void S80_009BDFC7() = 0;   // 80
	virtual void S81_009BDFC7() = 0;   // 81
	virtual void S82_009BDFC7() = 0;   // 82
	virtual void S83_009BDFC7() = 0;   // 83
	virtual void S84_009BDFC7() = 0;   // 84
	virtual bool GetImageA_009BDFC7(void **image, cRZRect *area) = 0;   // 85
	virtual bool GetImageB_009BDFC7(void **image, cRZRect *area) = 0;   // 86
	virtual void S87_009BDFC7() = 0;   // 87
	virtual void S88_009BDFC7() = 0;   // 88
	virtual bool SetValD_009BDFC7(int32_t idx, uint32_t v) = 0;   // 89
};

class cGZWinTextEdit_009BDFC7 : public cGZWin, public cIGZWinTextEditX_009BDFC7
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
	void BlinkToggle_009BDFC7();   // 0x009BC60E
	void BlinkOn_009BDFC7();   // 0x009BC635
	void StartScrollTimer_009BDFC7();   // 0x009BCC74
	void StopScrollTimer_009BDFC7();   // 0x009BCC93
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	void TrimTrailingNewline_009BDFC7();   // 0x009BD0AF
	virtual uint32_t Slot8_009BDFC7();   // 8
	virtual void SetFont_009BDFC7(cIGZFont_009BDFC7 *font);   // 9
	virtual bool SetFontID_009BDFC7(uint32_t id);   // 10
	virtual bool GetFontID_009BDFC7(uint32_t *id);   // 11
	virtual bool SetFontColorIdx_009BDFC7(int32_t idx, uint32_t c);   // 12
	virtual bool SetFontColorAll_009BDFC7(uint32_t c);   // 13
	virtual bool GetFontColorIdx_009BDFC7(int32_t idx, uint32_t *out);   // 14
	virtual bool SetColorX_009BDFC7(int32_t index, uint32_t value);   // 15
	virtual bool GetColorX_009BDFC7(int32_t index, uint32_t *value);   // 16
	virtual bool ClearFontColor_009BDFC7(int32_t idx);   // 17
	virtual void SetCaretColor_009BDFC7(uint32_t c);   // 18
	virtual void SetHighlightColor_009BDFC7(uint32_t c);   // 23
	virtual void GetOutline_009BDFC7(uint32_t *color, uint8_t *flag);   // 24
	virtual void SetBackground_009BDFC7(cIGZUnknown *image, uint8_t flag);   // 25
	virtual void ScrollLineUp_009BDFC7();   // 26
	virtual void ScrollLineDown_009BDFC7();   // 27
	virtual bool ScrollToStart();   // 28
	virtual void SetOutlineUse_009BDFC7(bool on, uint32_t color);   // 37
	virtual void SetGutter_009BDFC7(uint32_t value);   // 42
	virtual void Slot50(uint32_t a, uint32_t b, uint32_t c, uint32_t d);   // 50
	virtual void Slot51_009BDFC7(uint32_t a, uint32_t b, uint32_t c);   // 51
	virtual void Slot53_009BDFC7(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);   // 53
	virtual void Slot54_009BDFC7(uint32_t a, uint32_t b, uint32_t c, uint32_t d);   // 54
	virtual void Slot55_009BDFC7(uint32_t a, uint32_t b, uint32_t c);   // 55
	virtual void Slot59_009BDFC7(int32_t &a, int32_t &b, int32_t x, int32_t z);   // 59
	virtual void Slot62(uint32_t a, uint32_t b, uint32_t &index);   // 62
	virtual bool SetFlagX_009BDFC7(bool v);   // 64
	virtual bool GetFlagX_009BDFC7();   // 65
	virtual bool GetValA_009BDFC7(uint32_t *out);   // 67
	virtual void Slot68_009BDFC7(int32_t a, int32_t b);   // 68
	virtual bool GetValB_009BDFC7(uint32_t *a, uint32_t *b);   // 69
	virtual bool SetBlinkPeriod_009BDFC7(uint32_t v);   // 72
	virtual bool GetBlinkPeriod_009BDFC7(uint32_t *out);   // 73
	virtual bool GetValC_009BDFC7(uint32_t *a, uint32_t *b);   // 74
	virtual void AddEditFlag_009BDFC7(uint32_t f);   // 76
	virtual void SetEditFlags_009BDFC7(uint32_t f);   // 77
	virtual void RemoveEditFlag_009BDFC7(uint32_t f);   // 78
	virtual bool HasEditFlag_009BDFC7(uint32_t f);   // 79
	virtual bool GetImageA_009BDFC7(void **image, cRZRect *area);   // 85
	virtual bool GetImageB_009BDFC7(void **image, cRZRect *area);   // 86
	virtual bool SetValD_009BDFC7(int32_t idx, uint32_t v);   // 89
	bool SetBlinking_009BDFC7(bool on);   // 0x009BC65C

	virtual bool Shutdown();
	virtual bool DoMessage(cGZMessage &msg);
	bool Fn99BE0A_009BDFC7();   // 0x0099BE0A
	void AutoScroll_009BDFC7();   // 0x009BCCCE
	bool ReleaseScrollbars_009BDFC7(bool a, bool b);   // 0x009BCDBA
	static void PostBlinkMsg_009BDFC7(cIGZWin *win);   // 0x009BD16C
	void Fn9BF98B_009BDFC7();   // 0x009BF98B
	void UpdateScrollbars_009BDFC7(bool full);   // 0x009BDCD1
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
	uint8_t pad168[0x16c - 0x168];
	int32_t firstVisibleLine;    // +0x16C
	uint8_t pad170[4];
	int32_t colPos;              // +0x174
	int32_t scrollX;             // +0x178
	uint8_t pad17C[0x1c0 - 0x17c];
	uint32_t caretColor, highlightColor, outlineColor;   // +0x1C0

};

#pragma code_seg(".text$009BDFC7")
bool cGZWinTextEdit_009BDFC7::ScrollToStart()
{
	if (firstVisibleLine == 0 && colPos == 0)
		return false;
	firstVisibleLine = 0; colPos = 0; scrollX = 0;
	UpdateScrollbars_009BDFC7(false);
	InvalidateSelfAndParents();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
