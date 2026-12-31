// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <list>
#include <vector>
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
class cIGZScheduler;
class cRZCallbackTimer
{
public:
	cRZCallbackTimer();   // 0x00932C23
	virtual ~cRZCallbackTimer();
	virtual bool SetResolution(uint32_t period);
	virtual bool GetResolution(uint32_t *out);
	virtual bool SetPeriod(uint32_t interval);
	virtual bool GetPeriod(uint32_t *out);
	virtual bool StartPeriodic(uint32_t interval, cIGZUnknown *userObj);
	virtual bool StartOneShot(uint32_t delay, cIGZUnknown *userObj);
	virtual bool Stop();
	virtual bool IsRunning();
	virtual bool SetCallback(TimerFunc func, void *arg);
	virtual bool SetCallback2(TimerFunc func, void *arg);
	virtual bool SetEnabled(bool enable);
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
	cIGZScheduler *scheduler;
	cIGZUnknown *userObj;
};

class cIGZFont;
class cIGZBtnService : public cIGZUnknown
{
public:
	virtual void Unused03(); virtual void Unused04();
	virtual cIGZFont *GetFont(uint32_t id);   // slot 5
};
cIGZBtnService *RZGetBtnService();   // 0x00913C72
class cIGZPieScroll : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // slot 3
};

// ---- cGZWinTextEdit (name from iid 0x231A1C57 = cIGZWinTextEdit): cGZWin first,
// the 90-slot interface at +0xD8. Data is reached by offset (AT32/AT8 from
// `this`: object start in cGZWin overrides, +0xD8 in interface methods).
#define AT32(o) (*(int32_t *)((char *)this + (o)))
#define AT8(o) (*(uint8_t *)((char *)this + (o)))

class cIGZWinTextEditX : public cIGZUnknown
{
public:
	virtual void S3() = 0;   // 3
	virtual void S4() = 0;   // 4
	virtual void S5() = 0;   // 5
	virtual void S6() = 0;   // 6
	virtual void S7() = 0;   // 7
	virtual uint32_t Slot8() = 0;   // 8
	virtual void SetFont(cIGZFont *font) = 0;   // 9
	virtual bool SetFontID(uint32_t id) = 0;   // 10
	virtual bool GetFontID(uint32_t *id) = 0;   // 11
	virtual bool SetFontColorIdx(int32_t idx, uint32_t c) = 0;   // 12
	virtual bool SetFontColorAll(uint32_t c) = 0;   // 13
	virtual bool GetFontColorIdx(int32_t idx, uint32_t *out) = 0;   // 14
	virtual bool SetColorX(int32_t index, uint32_t value) = 0;   // 15
	virtual bool GetColorX(int32_t index, uint32_t *value) = 0;   // 16
	virtual bool ClearFontColor(int32_t idx) = 0;   // 17
	virtual void SetCaretColor(uint32_t c) = 0;   // 18
	virtual void S19() = 0;   // 19
	virtual void S20() = 0;   // 20
	virtual void S21() = 0;   // 21
	virtual void S22() = 0;   // 22
	virtual void SetHighlightColor(uint32_t c) = 0;   // 23
	virtual void GetOutline(uint32_t *color, uint8_t *flag) = 0;   // 24
	virtual void SetBackground(cIGZUnknown *image, uint8_t flag) = 0;   // 25
	virtual void ScrollLineUp() = 0;   // 26
	virtual void ScrollLineDown() = 0;   // 27
	virtual void S28() = 0;   // 28
	virtual void S29() = 0;   // 29
	virtual void S30() = 0;   // 30
	virtual void S31() = 0;   // 31
	virtual void S32() = 0;   // 32
	virtual void S33() = 0;   // 33
	virtual void S34() = 0;   // 34
	virtual void S35() = 0;   // 35
	virtual void S36() = 0;   // 36
	virtual void SetOutlineUse(bool on, uint32_t color) = 0;   // 37
	virtual void S38() = 0;   // 38
	virtual void S39() = 0;   // 39
	virtual void S40() = 0;   // 40
	virtual void S41() = 0;   // 41
	virtual void SetGutter(uint32_t value) = 0;   // 42
	virtual void S43() = 0;   // 43
	virtual void S44() = 0;   // 44
	virtual void S45() = 0;   // 45
	virtual void S46() = 0;   // 46
	virtual void S47() = 0;   // 47
	virtual void S48() = 0;   // 48
	virtual void S49() = 0;   // 49
	virtual void Slot50(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 50
	virtual void Slot51(uint32_t a, uint32_t b, uint32_t c) = 0;   // 51
	virtual void S52() = 0;   // 52
	virtual void Slot53(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;   // 53
	virtual void Slot54(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 54
	virtual void Slot55(uint32_t a, uint32_t b, uint32_t c) = 0;   // 55
	virtual void S56() = 0;   // 56
	virtual void S57() = 0;   // 57
	virtual void S58() = 0;   // 58
	virtual void Slot59(int32_t &a, int32_t &b, int32_t x, int32_t z) = 0;   // 59
	virtual void S60() = 0;   // 60
	virtual void GetLineAndColumn(uint32_t &line, uint32_t &column, uint32_t index) = 0;   // 61
	virtual void Slot62(uint32_t a, uint32_t b, uint32_t &index) = 0;   // 62
	virtual void S63() = 0;   // 63
	virtual bool SetFlagX(bool v) = 0;   // 64
	virtual bool GetFlagX() = 0;   // 65
	virtual void S66() = 0;   // 66
	virtual bool GetValA(uint32_t *out) = 0;   // 67
	virtual void Slot68(int32_t a, int32_t b) = 0;   // 68
	virtual bool GetValB(uint32_t *a, uint32_t *b) = 0;   // 69
	virtual void S70() = 0;   // 70
	virtual void MoveWords(int32_t words) = 0;   // 71
	virtual bool SetBlinkPeriod(uint32_t v) = 0;   // 72
	virtual bool GetBlinkPeriod(uint32_t *out) = 0;   // 73
	virtual bool GetValC(uint32_t *a, uint32_t *b) = 0;   // 74
	virtual void S75() = 0;   // 75
	virtual void AddEditFlag(uint32_t f) = 0;   // 76
	virtual void SetEditFlags(uint32_t f) = 0;   // 77
	virtual void RemoveEditFlag(uint32_t f) = 0;   // 78
	virtual bool HasEditFlag(uint32_t f) = 0;   // 79
	virtual void S80() = 0;   // 80
	virtual void S81() = 0;   // 81
	virtual void S82() = 0;   // 82
	virtual void S83() = 0;   // 83
	virtual void S84() = 0;   // 84
	virtual bool GetImageA(void **image, cRZRect *area) = 0;   // 85
	virtual bool GetImageB(void **image, cRZRect *area) = 0;   // 86
	virtual void S87() = 0;   // 87
	virtual void S88() = 0;   // 88
	virtual bool SetValD(int32_t idx, uint32_t v) = 0;   // 89
};

class cGZWinTextEdit : public cGZWin, public cIGZWinTextEditX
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
	void BlinkToggle();   // 0x009BC60E
	void BlinkOn();   // 0x009BC635
	void StartScrollTimer();   // 0x009BCC74
	void StopScrollTimer();   // 0x009BCC93
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	void TrimTrailingNewline();   // 0x009BD0AF
	virtual uint32_t Slot8();   // 8
	virtual void SetFont(cIGZFont *font);   // 9
	virtual bool SetFontID(uint32_t id);   // 10
	virtual bool GetFontID(uint32_t *id);   // 11
	virtual bool SetFontColorIdx(int32_t idx, uint32_t c);   // 12
	virtual bool SetFontColorAll(uint32_t c);   // 13
	virtual bool GetFontColorIdx(int32_t idx, uint32_t *out);   // 14
	virtual bool SetColorX(int32_t index, uint32_t value);   // 15
	virtual bool GetColorX(int32_t index, uint32_t *value);   // 16
	virtual bool ClearFontColor(int32_t idx);   // 17
	virtual void SetCaretColor(uint32_t c);   // 18
	virtual void SetHighlightColor(uint32_t c);   // 23
	virtual void GetOutline(uint32_t *color, uint8_t *flag);   // 24
	virtual void SetBackground(cIGZUnknown *image, uint8_t flag);   // 25
	virtual void ScrollLineUp();   // 26
	virtual void ScrollLineDown();   // 27
	virtual void SetOutlineUse(bool on, uint32_t color);   // 37
	virtual void SetGutter(uint32_t value);   // 42
	virtual void Slot50(uint32_t a, uint32_t b, uint32_t c, uint32_t d);   // 50
	virtual void Slot51(uint32_t a, uint32_t b, uint32_t c);   // 51
	virtual void Slot53(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);   // 53
	virtual void Slot54(uint32_t a, uint32_t b, uint32_t c, uint32_t d);   // 54
	virtual void Slot55(uint32_t a, uint32_t b, uint32_t c);   // 55
	virtual void Slot59(int32_t &a, int32_t &b, int32_t x, int32_t z);   // 59
	virtual void Slot62(uint32_t a, uint32_t b, uint32_t &index);   // 62
	virtual bool SetFlagX(bool v);   // 64
	virtual bool GetFlagX();   // 65
	virtual bool GetValA(uint32_t *out);   // 67
	virtual void Slot68(int32_t a, int32_t b);   // 68
	virtual bool GetValB(uint32_t *a, uint32_t *b);   // 69
	virtual void MoveWords(int32_t words);   // 71
	virtual bool SetBlinkPeriod(uint32_t v);   // 72
	virtual bool GetBlinkPeriod(uint32_t *out);   // 73
	virtual bool GetValC(uint32_t *a, uint32_t *b);   // 74
	virtual void AddEditFlag(uint32_t f);   // 76
	virtual void SetEditFlags(uint32_t f);   // 77
	virtual void RemoveEditFlag(uint32_t f);   // 78
	virtual bool HasEditFlag(uint32_t f);   // 79
	virtual bool GetImageA(void **image, cRZRect *area);   // 85
	virtual bool GetImageB(void **image, cRZRect *area);   // 86
	virtual bool SetValD(int32_t idx, uint32_t v);   // 89
	bool SetBlinking(bool on);   // 0x009BC65C
	void ClampSelection();   // 0x009BDA65
	void EnsureCaretVisible();   // 0x009BE302
	bool SelectWord();   // 0x009BE6CE

protected:
	uint8_t padDC[0xe0 - 0xdc];
	std::vector<char> text;      // +0xE0
	uint8_t padEC[0x114 - 0xec];
	uint32_t caretLine;          // +0x114
	uint32_t caretColumn;        // +0x118
	uint32_t caretIndex;         // +0x11C
	uint32_t selectionStart;     // +0x120
	uint32_t selectionEnd;       // +0x124
	uint32_t editFlags;          // +0x128
	uint8_t pad12C[0x158 - 0x12c];
	int32_t textX, textY, textW, textH;   // +0x158
	uint8_t pad168[0x1c0 - 0x168];
	uint32_t caretColor, highlightColor, outlineColor;   // +0x1C0

};

#pragma code_seg(".text$009BC5CC")
bool IsSpaceChar(char c)
{
	return c == ' ' || c == '\n';
}

#pragma code_seg(".text$009BC5E1")
bool cGZWinTextEdit::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0x231a1c57)
	{
		*outPtr = static_cast<cIGZWinTextEditX *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009BC60E")
void cGZWinTextEdit::BlinkToggle()
{
	if (GetFocusWindow() == (cIGZWin *)this)
	{
		AT8(0x228) = !AT8(0x228);
		InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009BC635")
void cGZWinTextEdit::BlinkOn()
{
	if (GetFocusWindow() == (cIGZWin *)this)
	{
		if (!AT8(0x228))
		{
			AT8(0x228) = 1;
			InvalidateSelfAndParents();
		}
	}
}

#pragma code_seg(".text$009BC65C")
bool cGZWinTextEdit::SetBlinking(bool on)
{
	bool changed = false;
	if (on)
	{
		cRZCallbackTimer *timer = (cRZCallbackTimer *)((char *)this + 0x22c);
		if (!timer->IsRunning())
		{
			timer->StartPeriodic((uint32_t)AT32(0x224) >> 1, (cIGZUnknown *)((char *)this + 0xd8));
			changed = true;
		}
	}
	else
	{
		cRZCallbackTimer *timer = (cRZCallbackTimer *)((char *)this + 0x22c);
		if (timer->IsRunning())
		{
			timer->Stop();
			changed = true;
		}
	}
	return changed;
}

#pragma code_seg(".text$009BC6B5")
bool cGZWinTextEdit::GZOnKeyUp(uint32_t key, uint32_t modifiers)
{
	if (key == 0x1b)
		return SendMsg((cIGZWin *)notificationTarget, 6, 0x1b, modifiers, 0);
	return true;
}

#pragma code_seg(".text$009BC6D8")
bool cGZWinTextEdit::GZOnMouseDownR(int32_t x, int32_t z, uint32_t flags)
{
	if (!(AT32(0x128) & 1))
		SendMsg((cIGZWin *)notificationTarget, 0x9b1552d7, (uint32_t)static_cast<cIGZWinTextEditX *>(this), x, z);
	return true;
}

#pragma code_seg(".text$009BC705")
bool cGZWinTextEdit::GZOnMouseWheel(int32_t x, int32_t z, uint32_t flags, int32_t delta)
{
	if (!IsMouseCaptured())
	{
		if (delta > 0)
		{
			for (int32_t n = delta / 100; n > 0; n--)
				ScrollLineUp();
		}
		else if (delta < 0)
		{
			for (int32_t n = delta / -100; n > 0; n--)
				ScrollLineDown();
		}
	}
	return true;
}

#pragma code_seg(".text$009BC75D")
bool cGZWinTextEdit::GZOnSetFocus(cIGZWin *lostFocus)
{
	InvalidateSelfAndParents();
	if (AT32(0x128) & 0x20000)
		SendMsg((cIGZWin *)notificationTarget, 0x9b1552da, (uint32_t)static_cast<cIGZWinTextEditX *>(this), 0, 0);
	return cGZWin::GZOnSetFocus(lostFocus);
}

#pragma code_seg(".text$009BC79D")
bool cGZWinTextEdit::GZOnKillFocus(cIGZWin *gainedFocus)
{
	InvalidateSelfAndParents();
	if (AT32(0x128) & 0x8000)
		SendMsg((cIGZWin *)notificationTarget, 0x9b1552d9, (uint32_t)static_cast<cIGZWinTextEditX *>(this), 0, 0);
	return cGZWin::GZOnKillFocus(gainedFocus);
}

#pragma code_seg(".text$009BC7DD")
uint32_t cGZWinTextEdit::SetFlag(uint32_t flag, bool value)
{
	if (flag == 1)
	{
		if (value)
		{
			if ((AT32(0x128) & 0x40) && (AT32(0x128) & 1))
				SetBlinking(true);
		}
		else
			SetBlinking(false);
	}
	return cGZWin::SetFlag(flag, value);
}

#pragma code_seg(".text$009BC8B8")
void cGZWinTextEdit::SetFillColor(uint32_t color)
{
	cGZWin::SetFillColor(color);
	if (AT32(0x128) & 0x20)
		InvalidateSelfAndParents();
}

#pragma code_seg(".text$009BC8DB")
bool cGZWinTextEdit::SetFillColor(cRZColor color)
{
	bool r = cGZWin::SetFillColor(cRZColor(color));
	if (AT32(0x128) & 0x20)
		InvalidateSelfAndParents();
	return r;
}

#pragma code_seg(".text$009BC81C")
void cGZWinTextEdit::AddEditFlag(uint32_t f)
{
	uint32_t cur = AT32(0xd8 + 0x50);
	if (!(cur & f))
		SetEditFlags(cur | f);
}

#pragma code_seg(".text$009BC837")
void cGZWinTextEdit::RemoveEditFlag(uint32_t f)
{
	uint32_t cur = AT32(0xd8 + 0x50);
	if (cur & f)
		SetEditFlags(cur & ~f);
}

#pragma code_seg(".text$009BC854")
bool cGZWinTextEdit::HasEditFlag(uint32_t f)
{
	return (AT32(0xd8 + 0x50) & f) != 0;
}

#pragma code_seg(".text$009BC864")
bool cGZWinTextEdit::GetImageA(void **image, cRZRect *area)
{
	*image = (void *)AT32(0xd8 + 0x104);
	*area = *(cRZRect *)((char *)this + 0xd8 + 0x10c);
	return *image != 0;
}

#pragma code_seg(".text$009BC88E")
bool cGZWinTextEdit::GetImageB(void **image, cRZRect *area)
{
	*image = (void *)AT32(0xd8 + 0x108);
	*area = *(cRZRect *)((char *)this + 0xd8 + 0x11c);
	return *image != 0;
}

#pragma code_seg(".text$009BC904")
bool cGZWinTextEdit::SetFontID(uint32_t id)
{
	AT32(0xd8 + 0xcc) = id;
	if (IsInitialized())
	{
		uint32_t key = AT32(0xd8 + 0xcc);
		if (!key)
			key = 0x68963c4c;
		cIGZFont *f = RZGetBtnService()->GetFont(key);
		if (f)
			SetFont(f);
	}
	return true;
}

#pragma code_seg(".text$009BC94E")
bool cGZWinTextEdit::GetFontID(uint32_t *id)
{
	if (AT32(0xd8 + 0xcc))
	{
		*id = AT32(0xd8 + 0xcc);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009BC967")
bool cGZWinTextEdit::SetColorX(int32_t index, uint32_t value)
{
	*(uint32_t *)((char *)this + 0xd8 + index * 4 + 0xd0) = value;
	return true;
}

#pragma code_seg(".text$009BC97B")
bool cGZWinTextEdit::GetColorX(int32_t index, uint32_t *value)
{
	*value = *(uint32_t *)((char *)this + 0xd8 + index * 4 + 0xd0);
	return true;
}

#pragma code_seg(".text$009BC991")
void cGZWinTextEdit::GetOutline(uint32_t *color, uint8_t *flag)
{
	*color = AT32(0xd8 + 0xa4);
	*flag = AT8(0xd8 + 0xa8);
}

#pragma code_seg(".text$009BC9AC")
void cGZWinTextEdit::SetBackground(cIGZUnknown *image, uint8_t flag)
{
	bool changed = false;
	if ((cIGZUnknown *)AT32(0xd8 + 0xa4) != image)
	{
		if (image)
			image->AddRef();
		if (AT32(0xd8 + 0xa4))
			((cIGZUnknown *)AT32(0xd8 + 0xa4))->Release();
		AT32(0xd8 + 0xa4) = (int32_t)image;
		changed = true;
	}
	if (AT8(0xd8 + 0xa8) != flag)
	{
		AT8(0xd8 + 0xa8) = flag;
		changed = true;
	}
	if (changed)
		InvalidateSelfAndParents();
}

#pragma code_seg(".text$009BCA09")
void cGZWinTextEdit::SetGutter(uint32_t value)
{
	if ((uint32_t)AT32(0xd8 + 0x84) != value)
	{
		AT32(0xd8 + 0x84) = value;
		if (IsInitialized())
			InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009BCA39")
void cGZWinTextEdit::Slot50(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
	Slot62(c, d, d);
	Slot51(a, b, d);
}

#pragma code_seg(".text$009BCA6B")
void cGZWinTextEdit::Slot54(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
	Slot62(a, b, b);
	Slot55(b, c, d);
}

#pragma code_seg(".text$009BCA9D")
void cGZWinTextEdit::Slot53(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
	Slot62(a, b, b);
	Slot62(c, d, a);
	if (b > a)
		Slot55(b, b - a, 0);
	else
		Slot55(b, a - b, 0);
}

#pragma code_seg(".text$009BCAFE")
bool cGZWinTextEdit::SetFlagX(bool v)
{
	if (v)
		AT32(0xd8 + 0x50) &= ~0x4000;
	else
		AT32(0xd8 + 0x50) |= 0x4000;
	return true;
}

#pragma code_seg(".text$009BCB14")
bool cGZWinTextEdit::GetFlagX()
{
	return ~((uint32_t)AT32(0xd8 + 0x50) >> 14) & 1;
}

#pragma code_seg(".text$009BCB20")
bool cGZWinTextEdit::GetValA(uint32_t *out)
{
	*out = AT32(0xd8 + 0x44);
	return true;
}

#pragma code_seg(".text$009BCB2E")
bool cGZWinTextEdit::GetValB(uint32_t *a, uint32_t *b)
{
	*a = AT32(0xd8 + 0x3c);
	*b = AT32(0xd8 + 0x40);
	return true;
}

#pragma code_seg(".text$009BCB45")
bool cGZWinTextEdit::SetBlinkPeriod(uint32_t v)
{
	uint32_t *p = (uint32_t *)((char *)this + 0xd8 + 0x14c);
	*p = v;
	if (*p < 250)
		*p = 250;
	if (*p > 10000)
		*p = 10000;
	if (IsInitialized() && (AT32(0xd8 + 0x50) & 0x40))
	{
		RemoveEditFlag(0x40);
		AddEditFlag(0x40);
	}
	return true;
}

#pragma code_seg(".text$009BCB9D")
bool cGZWinTextEdit::GetBlinkPeriod(uint32_t *out)
{
	*out = AT32(0xd8 + 0x14c);
	return true;
}

#pragma code_seg(".text$009BCBAE")
bool cGZWinTextEdit::GetValC(uint32_t *a, uint32_t *b)
{
	*a = AT32(0xd8 + 0x48);
	*b = AT32(0xd8 + 0x4c);
	return true;
}

#pragma code_seg(".text$009BCC57")
bool cGZWinTextEdit::SetValD(int32_t idx, uint32_t v)
{
	if (idx < 4)
	{
		*(uint32_t *)((char *)this + 0xd8 + idx * 4 + 0x1a4) = v;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009BCC74")
void cGZWinTextEdit::StartScrollTimer()
{
	cRZCallbackTimer *t = (cRZCallbackTimer *)((char *)this + 0x254);
	if (!t->IsRunning())
		t->StartPeriodic(0x64, 0);
}

#pragma code_seg(".text$009BCC93")
void cGZWinTextEdit::StopScrollTimer()
{
	cRZCallbackTimer *t = (cRZCallbackTimer *)((char *)this + 0x254);
	if (t->IsRunning())
		t->Stop();
}

#pragma code_seg(".text$009BCCAF")
void PostTextEditMsg(cIGZWin *win)
{
	cIGZWinMgr *mgr = RZGetWinMgr();
	if (mgr)
		mgr->PostMessageToTarget(win, 0x631b56cd, 0, 0, 0);
}

#pragma code_seg(".text$009BD3B9")
uint32_t cGZWinTextEdit::Slot8()
{
	return AT32(0xd8 + 0xc8);
}

#pragma code_seg(".text$009BD3C0")
bool cGZWinTextEdit::SetFontColorAll(uint32_t c)
{
	AT32(0xd8 + 0xd0) = ConvertNativeToPackedRGB(c);
	return true;
}

#pragma code_seg(".text$009BD3E1")
bool cGZWinTextEdit::SetFontColorIdx(int32_t idx, uint32_t c)
{
	uint32_t p = ConvertNativeToPackedRGB(c);
	return SetColorX(idx, p);
}

#pragma code_seg(".text$009BD406")
bool cGZWinTextEdit::GetFontColorIdx(int32_t idx, uint32_t *out)
{
	uint32_t packed = 0xff000000;
	if (GetColorX(idx, &packed))
	{
		*out = ConvertPackedRGBToNative(packed);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009BD447")
bool cGZWinTextEdit::ClearFontColor(int32_t idx)
{
	if (idx == 0 || idx == 2)
		*(uint32_t *)((char *)this + 0xd8 + idx * 4 + 0xd0) = 0xff000000;
	else if (idx == 4)
		AT32(0xd8 + 0xe0) = -1;
	else
		*(uint32_t *)((char *)this + 0xd8 + idx * 4 + 0xd0) = 0x40000000;
	return true;
}

#pragma code_seg(".text$009BD37A")
void cGZWinTextEdit::SetCaretColor(uint32_t c)
{
	AT32(0xd8 + 0xe8) = ConvertNativeToPackedRGB(c);
}

#pragma code_seg(".text$009BD495")
void cGZWinTextEdit::SetHighlightColor(uint32_t c)
{
	AT32(0xd8 + 0xec) = ConvertPackedRGBToNative(c);
}

#pragma code_seg(".text$009BD4B4")
void cGZWinTextEdit::SetOutlineUse(bool on, uint32_t color)
{
	if (on)
		AT32(0xd8 + 0x50) |= 0x10;
	else
		AT32(0xd8 + 0x50) &= ~0x10;
	AT32(0xd8 + 0xf0) = ConvertNativeToPackedRGB(color);
}

#pragma code_seg(".text$009BD0AF")
void cGZWinTextEdit::TrimTrailingNewline()
{
	uint32_t n = AT32(0x11c);
	if (n > 0)
	{
		uint32_t *pl = (uint32_t *)((char *)this + 0x118);
		uint32_t l = *pl;
		if (l > 0)
		{
			if (((char *)AT32(0xe0))[n - 1] == 10)
			{
				l--;
				n--;
				*pl = l;
				AT32(0x11c) = n;
			}
		}
	}
}

#pragma code_seg(".text$009BD1CD")
bool cGZWinTextEdit::GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags)
{
	if (AT32(0x128) & 1)
	{
		if (IsMouseCaptured())
		{
			ReleaseMouse();
			StopScrollTimer();
		}
	}
	return true;
}


// (the interface half of the object: methods compiled with this at +0xD8)
struct cTextEditI
{
	void *vptr;
	uint8_t pad04[0x50 - 4];
	uint32_t editFlags;   // +0x50
	uint8_t pad54[0x80 - 0x54];
	int32_t textX, textY, textW, textH;   // +0x80
	uint8_t pad90[0xe8 - 0x90];
	uint32_t caretColor, highlightColor, outlineColor;   // +0xE8
	cGZWin *outer() { return (cGZWin *)((char *)this - 0xd8); }
	void GetTextArea(cRZRect *r);       // 0x009BD19B
};

#pragma code_seg(".text$009BD19B")
void cTextEditI::GetTextArea(cRZRect *r)
{
	r->Set(textX, textY, textX + textW, textY + textH);
}
#pragma code_seg(".text$009BD89D")
void cGZWinTextEdit::MoveWords(int32_t words)
{
	if (text.size() == 0)
		return;
	if (words > 0)
	{
		for (int32_t i = 0; i < words; i++)
		{
			int32_t last = text.size() - 1;
			int32_t index = caretIndex;
			if (index < last)
			{
				const char *characters = &text[0];
				do
				{
					if (IsSpaceChar(characters[index]) && !IsSpaceChar(characters[index + 1]))
					{
						caretIndex = index + 1;
						goto nextForward;
					}
					index++;
				} while (index < last);
			}
			caretIndex = text.size();
			break;
		nextForward:;
		}
	}
	else if (words < 0)
	{
		for (int32_t i = 0; i > words; i--)
		{
			int32_t index = caretIndex - 1;
			if (index > 0)
			{
				const char *characters = &text[0];
				do
				{
					if (IsSpaceChar(characters[index - 1]) && !IsSpaceChar(characters[index]))
					{
						caretIndex = index;
						goto nextBackward;
					}
					index--;
				} while (index > 0);
			}
			caretIndex = 0;
			break;
		nextBackward:;
		}
	}
	else
		return;
	if ((int32_t)caretIndex < 0)
		caretIndex = 0;
	else if (caretIndex > text.size())
		caretIndex = text.size();
	GetLineAndColumn(caretLine, caretColumn, caretIndex);
}

// Selects the word at the caret.
#pragma code_seg(".text$009BE6CE")
bool cGZWinTextEdit::SelectWord()
{
	if (!text.empty())
	{
		if (IsSpaceChar(text[caretIndex]))
		{
			if (caretIndex <= 0 || IsSpaceChar(text[caretIndex - 1]))
				goto done;
			selectionStart = selectionEnd = caretIndex = caretIndex - 1;
		}
		while (selectionStart > 0)
		{
			if (IsSpaceChar(text[selectionStart - 1]))
				break;
			selectionStart--;
		}
		while (selectionEnd < text.size())
		{
			if (IsSpaceChar(text[selectionEnd]))
				break;
			caretIndex = selectionEnd = selectionEnd + 1;
		}
		ClampSelection();
	done:
		EnsureCaretVisible();
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/o1/cGZWinTextEdit/GZWinTextEdit.cpp
// merge-vas: 009BD89D 009BE6CE
