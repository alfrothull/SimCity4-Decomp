// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "cIGZWin.h"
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
#include "cIGZFont.h"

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

#include <string>
#include <algorithm>
#pragma warning(disable: 4716)

// ---- cGZWinBtn_009B09B7 (name from the Mac build symbols, interface ID 0x8810 =
// cIGZWinBtn_009B09B7): a button. Unlike the other cGZWin subclasses the interface is
// the FIRST base: cIGZWinBtn_009B09B7 at +0, cGZWin at +4 (its members start at +0xDC).
// Overrides of cGZWin virtuals are compiled with `this` at +4; the interface
// side (methods compiled with `this` at +0) is numbered by vtable slot.

class cIGZBtnImage_009B09B7;

// (the draw service at 0x00913C72: slot 5 looks up a font, slot 7 a buffer, slot 29 a sound)
class cIGZBtnService_009B09B7 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZFont *GetFont(uint32_t id) = 0;   // slot 5
	virtual void Unused06() = 0;
	virtual cIGZBtnImage_009B09B7 *GetImage_009B09B7(uint32_t id) = 0;   // slot 7
	virtual void Unused08() = 0; virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual void Unused11() = 0; virtual void Unused12() = 0; virtual void Unused13() = 0;
	virtual void Unused14() = 0; virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual void Unused17() = 0; virtual void Unused18() = 0; virtual void Unused19() = 0;
	virtual void Unused20() = 0; virtual void Unused21() = 0; virtual void Unused22() = 0;
	virtual void Unused23() = 0; virtual void Unused24() = 0; virtual void Unused25() = 0;
	virtual void Unused26() = 0; virtual void Unused27() = 0; virtual void Unused28() = 0;
	virtual uint32_t GetSound_009B09B7(int32_t type) = 0;   // slot 29
};

// (the sound service at 0x00913C9E)
class cIGZBtnSound_009B09B7 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0;
	virtual void Play_009B09B7(cIGZUnknown *sound) = 0;   // slot 8
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0;
	virtual bool Create(int32_t a, uint32_t iid, cIGZUnknown **outPtr, uint32_t id, uint32_t b, uint32_t c, uint32_t d) = 0;   // slot 13
};
cIGZBtnSound_009B09B7 *RZGetBtnSound_009B09B7();   // 0x00913C9E

void RZDrawNineSlice_009B09B7(cIGZDrawContext *draw, cIGZBuffer *image, const cRZRect *corner, const cRZRect *dest, int32_t flag);   // 0x008D8800
void RZDrawBevelRect(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, bool raised, int32_t width);   // 0x008D9900
void RZDrawRectangleOutline(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, int32_t width);        // 0x008D9360
cIGZBtnService_009B09B7 *RZGetBtnService_009B09B7();   // 0x00913C72

// (an image buffer: slot 12 gives its area)
class cIGZBtnImage_009B09B7 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual uint32_t GetImageWidth_009B09B7() = 0;    // slot 9
	virtual uint32_t GetImageHeight_009B09B7() = 0;   // slot 10
	virtual void Unused11() = 0;
	virtual const cRZRect *GetImageRect_009B09B7() = 0;   // slot 12
};

template <class T>
class cRZAutoRefCountA_009B09B7 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009B09B7 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

// (the window manager at 0x00913C46: slot 14 sends a message to a window)
class cIGZBtnWinMgr_009B09B7 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0;
	virtual bool PostMsgData(cIGZWin *win, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3) = 0;   // slot 14
};
cIGZBtnWinMgr_009B09B7 *RZGetBtnWinMgr_009B09B7();   // 0x00913C46

// (the tip service at 0x00913B97: slot 3 takes a message)
class cIGZTipService_009B09B7 : public cIGZUnknown
{
public:
	virtual bool SendTipMessage_009B09B7(cGZMessage *msg) = 0;   // slot 3
};
cIGZTipService_009B09B7 *RZGetTipService_009B09B7();   // 0x00913B97

// (the tip request a message points to)
struct cTipRequest_009B09B7
{
	cTipRequest_009B09B7();   // 0x009B035D
	int32_t kind;
	uint32_t flags;
	cIGZString *text;
	cRZRect area;
	uint32_t colors[3];
	uint32_t handle;
};

typedef void (__cdecl *TimerFunc)(void *arg);
class cIGZScheduler_009B09B7;
class cRZCallbackTimer_009B09B7
{
public:
	cRZCallbackTimer_009B09B7();   // 0x00932C23
	virtual ~cRZCallbackTimer_009B09B7();
	virtual bool SetPeriod_009B09B7(uint32_t period);
	virtual bool GetPeriod_009B09B7(uint32_t *out);
	virtual bool SetInterval_009B09B7(uint32_t interval);
	virtual bool GetInterval_009B09B7(uint32_t *out);
	virtual bool StartPeriodic(uint32_t interval, cIGZUnknown *userObj);
	virtual bool StartOneShot_009B09B7(uint32_t delay, cIGZUnknown *userObj);
	virtual bool Stop_009B09B7();
	virtual bool IsRunning_009B09B7();
	virtual bool SetCallback_009B09B7(TimerFunc func, void *arg);
	virtual bool SetCallback2_009B09B7(TimerFunc func, void *arg);
	virtual bool SetEnabled_009B09B7(bool enable);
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
	cIGZScheduler_009B09B7 *scheduler;
	cIGZUnknown *userObj;
};

class cIGZWinBtn_009B09B7 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;                                    // 3
	virtual bool GetBtnFlag_009B09B7(int32_t flag) = 0;                          // 4
	virtual bool SetBtnFlag_009B09B7(int32_t flag, bool value) = 0;              // 5
	virtual bool ToggleOn_009B09B7() = 0;                                        // 6
	virtual bool ToggleOff_009B09B7() = 0;                                       // 7
	virtual int32_t IsOn_009B09B7() = 0;                                         // 8
	virtual bool SetChecked_009B09B7(bool value) = 0;                            // 9
	virtual int32_t IsChecked_009B09B7() = 0;                                    // 10
	virtual int32_t GetStyle_009B09B7() = 0;                                     // 11
	virtual bool SetStyle_009B09B7(int32_t style, cIGZBuffer *image, const cRZRect *area) = 0;   // 12
	virtual bool SetButtonStyle_009B09B7(int32_t style) = 0;                     // 13
	virtual int32_t GetImageW_009B09B7() = 0;                                    // 14
	virtual int32_t GetImageH_009B09B7() = 0;                                    // 15
	virtual bool GetImageArea_009B09B7(cRZRect *area) = 0;                       // 16
	virtual bool SetBuffer_009B09B7(cIGZBuffer *image) = 0;                      // 17
	virtual bool GetBuffer_009B09B7(cIGZBuffer **image) = 0;                     // 18
	virtual bool SetFont_009B09B7(cIGZFont *font) = 0;                           // 19
	virtual bool SetFontStyle_009B09B7(uint32_t style) = 0;                      // 20
	virtual bool GetFontStyle_009B09B7(uint32_t *style) = 0;                     // 21
	virtual bool SetFontColorPacked_009B09B7(int32_t index, uint32_t color) = 0;    // 22
	virtual bool SetFontColorNative_009B09B7(int32_t index, uint32_t color) = 0;    // 23
	virtual bool GetFontColorPacked_009B09B7(int32_t index, uint32_t *color) = 0;   // 24
	virtual bool GetFontColorNative_009B09B7(int32_t index, uint32_t *color) = 0;   // 25
	virtual bool ClearFontColor_009B09B7(int32_t index) = 0;                     // 26
	virtual bool SetCaptionStyle_009B09B7(int32_t style) = 0;                    // 27
	virtual bool GetCaptionStyle_009B09B7(int32_t *style) = 0;                   // 28
	virtual bool SetGutters4_009B09B7(uint8_t a, uint8_t b, uint8_t c, uint8_t d) = 0;   // 29
	virtual bool SetGutters2_009B09B7(uint8_t a, uint8_t b) = 0;                 // 30
	virtual bool GetGutters4_009B09B7(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 31
	virtual bool GetGutters2_009B09B7(int32_t *a, int32_t *b) = 0;               // 32
	virtual bool FitSizeToContent_009B09B7() = 0;                                // 33
	virtual bool GetMinMaxInfo(cRZRect *info) = 0;                      // 34
	virtual bool SetTipText_009B09B7(cIGZString *text) = 0;                      // 35
	virtual bool GetTipText_009B09B7(cIGZString *text) = 0;                      // 36
	virtual bool ClearTipText_009B09B7() = 0;                                    // 37
	virtual bool SetTipPlacementType_009B09B7(int32_t type) = 0;                 // 38
	virtual bool GetTipPlacementType_009B09B7(int32_t *type) = 0;                // 39
	virtual bool SetTipPlacementOffsets_009B09B7(int32_t x, int32_t y) = 0;      // 40
	virtual bool GetTipPlacementOffsets_009B09B7(int32_t *x, int32_t *y) = 0;    // 41
	virtual bool SetTipColor_009B09B7(int32_t index, uint8_t red, uint8_t green, uint8_t blue) = 0;   // 42
	virtual bool GetTipColor_009B09B7(int32_t index, uint8_t *red, uint8_t *green, uint8_t *blue) = 0;   // 43
	virtual void Flash_009B09B7(uint32_t count, uint32_t period) = 0;            // 44
	virtual bool SetSoundID_009B09B7(int32_t type, uint32_t soundID) = 0;        // 45
	virtual uint32_t GetSoundID_009B09B7(int32_t type) = 0;                      // 46
	virtual void SetID(uint32_t id) = 0;                                // 47 (also cGZWin's)
	virtual uint32_t GetID() const = 0;                                 // 48 (also cGZWin's)
	virtual cIGZString &SetCaption(cIGZString const &text) = 0;         // 49 (also cGZWin's)
	virtual cIGZString *GetCaption() const = 0;                         // 50 (also cGZWin's)
	virtual bool ButtonActivated_009B09B7() = 0;                                 // 51
	virtual bool ButtonRightClicked_009B09B7() = 0;                              // 52
};

class cGZWinBtn_009B09B7 : public cIGZWinBtn_009B09B7, public cGZWin
{
public:
	cGZWinBtn_009B09B7();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual void SetKeyEquivalent(uint32_t value);
	virtual bool GZPaint();
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseDownR(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpR(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnCaptureChanged(cIGZWin *oldCapture, cIGZWin *newCapture);
	virtual bool GZOnMouseEnter(cIGZWin *previous);
	virtual bool GZOnMouseExit(cIGZWin *next);
	virtual ~cGZWinBtn_009B09B7();
	virtual cIGZWin *AsIGZWin();
	virtual bool GetBtnFlag_009B09B7(int32_t flag);
	virtual bool SetBtnFlag_009B09B7(int32_t flag, bool value);
	virtual bool ToggleOn_009B09B7();
	virtual bool ToggleOff_009B09B7();
	virtual int32_t IsOn_009B09B7();
	virtual bool SetChecked_009B09B7(bool value);
	virtual int32_t IsChecked_009B09B7();
	virtual int32_t GetStyle_009B09B7();
	virtual bool SetStyle_009B09B7(int32_t style, cIGZBuffer *image, const cRZRect *area);
	virtual bool SetButtonStyle_009B09B7(int32_t style);
	virtual int32_t GetImageW_009B09B7();
	virtual int32_t GetImageH_009B09B7();
	virtual bool GetImageArea_009B09B7(cRZRect *area);
	virtual bool SetBuffer_009B09B7(cIGZBuffer *image);
	virtual bool GetBuffer_009B09B7(cIGZBuffer **image);
	virtual bool SetFont_009B09B7(cIGZFont *font);
	virtual bool SetFontStyle_009B09B7(uint32_t style);
	virtual bool GetFontStyle_009B09B7(uint32_t *style);
	virtual bool SetFontColorPacked_009B09B7(int32_t index, uint32_t color);
	virtual bool SetFontColorNative_009B09B7(int32_t index, uint32_t color);
	virtual bool GetFontColorPacked_009B09B7(int32_t index, uint32_t *color);
	virtual bool GetFontColorNative_009B09B7(int32_t index, uint32_t *color);
	virtual bool ClearFontColor_009B09B7(int32_t index);
	virtual bool SetCaptionStyle_009B09B7(int32_t style);
	virtual bool GetCaptionStyle_009B09B7(int32_t *style);
	virtual bool SetGutters4_009B09B7(uint8_t a, uint8_t b, uint8_t c, uint8_t d);
	virtual bool SetGutters2_009B09B7(uint8_t a, uint8_t b);
	virtual bool GetGutters4_009B09B7(int32_t *a, int32_t *b, int32_t *c, int32_t *d);
	virtual bool GetGutters2_009B09B7(int32_t *a, int32_t *b);
	virtual bool FitSizeToContent_009B09B7();
	virtual bool GetMinMaxInfo(cRZRect *info);
	virtual bool SetTipText_009B09B7(cIGZString *text);
	virtual bool GetTipText_009B09B7(cIGZString *text);
	virtual bool ClearTipText_009B09B7();
	virtual bool SetTipPlacementType_009B09B7(int32_t type);
	virtual bool GetTipPlacementType_009B09B7(int32_t *type);
	virtual bool SetTipPlacementOffsets_009B09B7(int32_t x, int32_t y);
	virtual bool GetTipPlacementOffsets_009B09B7(int32_t *x, int32_t *y);
	virtual bool SetTipColor_009B09B7(int32_t index, uint8_t red, uint8_t green, uint8_t blue);
	virtual bool GetTipColor_009B09B7(int32_t index, uint8_t *red, uint8_t *green, uint8_t *blue);
	virtual void Flash_009B09B7(uint32_t count, uint32_t period);
	virtual bool SetSoundID_009B09B7(int32_t type, uint32_t soundID);
	virtual uint32_t GetSoundID_009B09B7(int32_t type);
	virtual void SetID(uint32_t id);
	virtual uint32_t GetID() const;
	virtual cIGZString & SetCaption(cIGZString const &text);
	virtual cIGZString *GetCaption() const;
	virtual bool ButtonActivated_009B09B7();
	virtual bool ButtonRightClicked_009B09B7();

	bool set_btn_flag_009B09B7(int32_t flag, bool value);   // 0x009B13DD
	void play_sound_009B09B7(int32_t type);                 // 0x009B071A
	void update_text_size();                       // 0x009B09B7
	void update_text_pos_009B09B7(const cRZRect *area);     // 0x009B0B87
	bool on_layout_009B09B7(int32_t width, int32_t height); // 0x009B0C08
	bool hide_tip_009B09B7();                               // 0x009B101E
	bool show_tip_009B09B7();                               // 0x009B1AC0
	static void __cdecl FlashTick_009B09B7(void *arg);      // 0x009B0311
	bool btn_paint_bmp_009B09B7();                          // 0x009B0575
	bool btn_paint_flat_009B09B7();                         // 0x009B066C
	void btn_paint_label_009B09B7();                        // 0x009B1541

protected:
	const std::string &CaptionString_009B09B7() const
	{
		return *reinterpret_cast<const std::string *>(reinterpret_cast<const char *>(&caption) + 4);
	}
	std::string &TipString_009B09B7()
	{
		return *reinterpret_cast<std::string *>(reinterpret_cast<char *>(&tipText) + 4);
	}

	uint32_t btnFlags;                     // +0xDC
	cRZString unusedString;                // +0xE0
	int16_t textX, textY;                  // +0xF4
	int16_t textW, textH;                  // +0xF8
	int32_t captionStyle;                  // +0xFC
	int16_t captionAlign;                  // +0x100
	uint8_t gutterL, gutterT, gutterR, gutterB;   // +0x102
	cRZAutoRefCountA_009B09B7<cIGZFont> font;       // +0x108
	uint32_t fontStyle;                    // +0x10C
	uint32_t fontColors[6];                // +0x110 (0x8000000: unset)
	uint32_t soundIDs[3];                  // +0x128
	int32_t style;                         // +0x134
	int32_t state;                         // +0x138
	cRZRect imageRect;                     // +0x13C
	int32_t drawX, drawY, drawZ;           // +0x14C
	cRZAutoRefCountA_009B09B7<cIGZBuffer> image;    // +0x158
	cRZString tipText;                     // +0x15C
	uint32_t tipHandle;                    // +0x170
	uint32_t tipFlags;                     // +0x174
	int16_t tipOffsetX, tipOffsetY;        // +0x178
	uint32_t tipColors[3];                 // +0x17C
	uint32_t flashCount;                   // +0x188
	cRZCallbackTimer_009B09B7 flashTimer;           // +0x18C
};

#pragma code_seg(".text$009B09B7")
void cGZWinBtn_009B09B7::update_text_size()
{
	if (!font)
	{
		cIGZBtnService_009B09B7 *service = RZGetBtnService_009B09B7();
		if (service)
		{
			if (fontStyle)
				font.Assign(service->GetFont(fontStyle));
			if (!font)
				font.Assign(service->GetFont(0x68963C54));
			if (!font)
				font.Assign(service->GetFont(0x68963C4C));
		}
	}
	if (font && (btnFlags & 4))
	{
		if (btnFlags & 0x40)
		{
			int32_t available;
			if (style == 4)
				available = GetW() - gutterR - gutterL - imageRect.Width();
			else
				available = GetW() - gutterR - gutterL;
			int32_t lines = font->CalculateNumberOfLines(const_cast<char *>(caption.Data()), caption.Strlen(), available);
			textH = font->CharHeight(NULL, 0) * lines;
			if (lines == 1)
			{
				cRZRect area;
				font->TextArea(const_cast<char *>(caption.Data()), caption.Strlen(), area);
				textW = area.right - area.left;
			}
			else
				textW = font->CalculateWidthOfLines(const_cast<char *>(caption.Data()), caption.Strlen(), textH);
		}
		else
		{
			cRZRect area;
			font->TextArea(const_cast<char *>(caption.Data()), caption.Strlen(), area);
			textW = area.right - area.left;
			textH = area.bottom - area.top;
		}
	}
	else
	{
		textW = 0;
		textH = 0;
	}
}

#pragma code_seg()
// submitted: e8-a; model claude-fable-5-2
