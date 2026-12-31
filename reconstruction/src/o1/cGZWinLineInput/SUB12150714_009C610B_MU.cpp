// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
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

template <class T>
class cRZAutoRefCountA_009C610B : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C610B &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

// ---- cGZWinLineInput_009C610B (name from the registry: "GZWinLineInput" = class
// 0x21335C5A, interface id 0x21335C59 at +0xD8; names inferred). A single-line
// text input window.
class cIGZLineFont : public cIGZUnknown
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
	virtual void Unused38() = 0; virtual void Unused39() = 0; virtual void Unused40() = 0;
	virtual void Unused41() = 0;
	virtual int32_t Measure(const char *text, uint32_t length, int32_t a, int32_t b) = 0;   // slot 42
	virtual void Unused43() = 0; virtual void Unused44() = 0; virtual void Unused45() = 0;
	virtual void Unused46() = 0; virtual void Unused47() = 0;
	virtual int32_t Width(const char *text, uint32_t length) = 0;   // slot 48
	virtual void Unused49_009C610B() = 0; virtual void Unused50() = 0;
	virtual void DrawText(void *buffer, int32_t x, int32_t y, const char *text, uint32_t length, uint32_t color, uint32_t flags, uint32_t a, uint32_t b) = 0;   // slot 51
};

class cIGZLineInputService : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04();
	virtual cIGZLineFont *GetFont(uint32_t id);   // slot 5
	virtual void U06(); 	virtual void U07(); 
	virtual void U08(); 	virtual void U09(); 	virtual void U10(); 	virtual void U11(); 
	virtual void U12(); 	virtual void U13(); 	virtual void U14(); 	virtual void U15(); 
	virtual void U16(); 	virtual void U17(); 	virtual void U18(); 	virtual void U19(); 
	virtual void U20(); 	virtual void U21(); 	virtual void U22(); 	virtual void U23(); 
	virtual void U24(); 	virtual void U25(); 	virtual void U26(); 	virtual void U27(); 
	virtual void U28(); 	virtual void U29(); 	virtual void U30(); 	virtual void U31(); 

	virtual uint32_t GetColorValue(uint32_t id);   // slot 32
};
cIGZLineInputService *RZGetLineInputService();   // 0x00913C72
int32_t RZGetEncoding();   // 0x00940DA8

class cIGZLineText_009C610B : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0;
	virtual void CopyFrom_009C610B(cIGZUnknown *text) = 0;   // slot 14
};

class cIGZWinLineInput_009C610B : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual bool SetFont_009C610B(cIGZLineFont *font) = 0;                  // 4
	virtual bool SetFontColor_009C610B(int32_t index, uint32_t color) = 0;  // 5
	virtual bool SetFontColorAll_009C610B(uint32_t color) = 0;
	virtual bool GetFontColor_009C610B(int32_t index, uint32_t *color) = 0;
	virtual bool ClearFontColor_009C610B(int32_t index) = 0;
	virtual bool SetFlag138_009C610B(bool value) = 0;                       // 9
	virtual bool GetFlag138_009C610B() = 0;
	virtual bool SetBackgroundType_009C610B(int32_t type) = 0;              // 11
	virtual bool GetBackgroundType_009C610B(int32_t *type) = 0;
	virtual bool SetColorAll_009C610B(uint32_t color) = 0;                  // 13
	virtual bool SetColor(int32_t index, uint32_t color) = 0;
	virtual bool GetColor(int32_t index, uint32_t *color) = 0;
	virtual bool SetBackgroundFlag_009C610B(bool value) = 0;                // 16
	virtual bool SetCaretColor_009C610B(uint32_t color) = 0;
	virtual bool GetCaretColor_009C610B(uint32_t *color) = 0;
	virtual bool SetAlpha(float alpha) = 0;                        // 19
	virtual bool GetAlpha_009C610B(float *alpha) = 0;
	virtual int32_t GetText_009C610B(cIGZString *out) = 0;                  // 21
	virtual bool SetTextChars_009C610B(const char *text) = 0;
	virtual bool SetTextString_009C610B(cIGZString *text) = 0;              // 23
	virtual bool SetTextString2_009C610B(cIGZString *text) = 0;             // 24
	virtual bool SetCursorLoc_009C610B(uint32_t pos) = 0;                    // 25
	virtual bool GetCursorLoc_009C610B(uint32_t *pos) = 0;                   // 26
	virtual bool GetFlag139_009C610B() = 0;                                 // 27
	virtual bool SetEditable_009C610B(bool value) = 0;
	virtual bool SetCharacterLimit_009C610B(int32_t limit) = 0;                      // 29
	virtual bool GetCharacterLimit_009C610B(int32_t *limit) = 0;
	virtual bool SetSelection_009C610B(uint32_t start, uint32_t length) = 0;   // 31
	virtual bool GetSelection_009C610B(uint32_t *start, uint32_t *length) = 0;
	virtual bool SetGutters_009C610B(uint8_t a, uint8_t b, uint8_t c, uint8_t d) = 0;   // 33
	virtual bool GetGutters_009C610B(uint8_t *a, uint8_t *b, uint8_t *c, uint8_t *d) = 0;
	virtual bool GetMinMaxInfo_009C610B(cRZRect *out) = 0;                      // 35
	virtual bool SetImage_009C610B(int32_t index, void *image) = 0;         // 36
	virtual bool Slot37_009C610B(int32_t index) = 0;                        // 37
};

class cIGZLineSvc_009C610B : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06(); virtual void U07();
	virtual bool Play_009C610B(cIGZUnknown *obj);   // slot 8
	virtual void U09(); virtual void U10(); virtual void U11(); virtual void U12();
	virtual bool Find(uint32_t type, uint32_t iid, cIGZUnknown **out, void *obj, uint32_t a, uint32_t b, uint32_t c);   // slot 13
};
cIGZLineSvc_009C610B *RZGetLineSvc_009C610B();   // 0x00913C9E

// (the string at +0xF4: an STLport string)
struct cLIStr_009C610B
{
	void erase(uint32_t pos, uint32_t n);        // 0x004425C0
	void resize(uint32_t n, char c);             // 0x00442E90
};

struct cTmpStr_009C610B
{
	cTmpStr_009C610B(const char *s);   // 0x00408480
	void *vp;
	std::string str;
	uint32_t refCount;
	~cTmpStr_009C610B() { vp = (void *)0xA80810; }
};

class cLIText : public std::string
{
public:
	cLIText();            // 0x00578390
	virtual ~cLIText();   // 0x00414250
private:
	uint32_t refCount;
};

int __cdecl Fn009106A9_009C610B(const char *text, uint32_t length, int encoding);   // 0x009106A9

void RZDrawRectangleOutline(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, int32_t width);   // 0x008D9360
void RZDrawBevel(cIGZDrawContext *draw, const cRZRect *rect, uint32_t colorA, uint32_t colorB);   // 0x008D9470

struct cTmpStr2_009C610B
{
	cTmpStr2_009C610B(const char *s, uint32_t n);   // 0x0044ABE0
	void *vp;
	std::string str;
	uint32_t refCount;
};

int __cdecl Fn0091073C_009C610B(const char *text, uint32_t length, int encoding);   // 0x0091073C

struct cLineTextView_009C610B { void *vp; char *begin; char *end; };

class cGZWinLineInput_009C610B : public cGZWin, public cIGZWinLineInput_009C610B
{
public:
	cGZWinLineInput_009C610B(bool flag);   // 0x009C68AC
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZPaint();
	virtual bool GZOnCharacter(uint8_t character);
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnSetFocus(cIGZWin *lostFocus);
	virtual bool GZOnKillFocus(cIGZWin *gainedFocus);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZWinLineInput_009C610B();
	virtual cIGZWin *AsIGZWin();
	virtual bool SetFont_009C610B(cIGZLineFont *font);
	virtual bool SetFontColor_009C610B(int32_t index, uint32_t color);
	virtual bool SetFontColorAll_009C610B(uint32_t color);
	virtual bool GetFontColor_009C610B(int32_t index, uint32_t *color);
	virtual bool ClearFontColor_009C610B(int32_t index);
	virtual bool SetFlag138_009C610B(bool value);
	virtual bool GetFlag138_009C610B();
	virtual bool SetBackgroundType_009C610B(int32_t type);
	virtual bool GetBackgroundType_009C610B(int32_t *type);
	virtual bool SetColorAll_009C610B(uint32_t color);
	virtual bool SetColor(int32_t index, uint32_t color);
	virtual bool GetColor(int32_t index, uint32_t *color);
	virtual bool SetBackgroundFlag_009C610B(bool value);
	virtual bool SetCaretColor_009C610B(uint32_t color);
	virtual bool GetCaretColor_009C610B(uint32_t *color);
	virtual bool SetAlpha(float alpha);
	virtual bool GetAlpha_009C610B(float *alpha);
	virtual int32_t GetText_009C610B(cIGZString *out);
	virtual bool SetTextChars_009C610B(const char *text);
	virtual bool SetTextString_009C610B(cIGZString *text);
	virtual bool SetTextString2_009C610B(cIGZString *text);
	virtual bool SetCursorLoc_009C610B(uint32_t pos);
	virtual bool GetCursorLoc_009C610B(uint32_t *pos);
	virtual bool GetFlag139_009C610B();
	virtual bool SetEditable_009C610B(bool value);
	virtual bool SetCharacterLimit_009C610B(int32_t limit);
	virtual bool GetCharacterLimit_009C610B(int32_t *limit);
	virtual bool SetSelection_009C610B(uint32_t start, uint32_t length);
	virtual bool GetSelection_009C610B(uint32_t *start, uint32_t *length);
	virtual bool SetGutters_009C610B(uint8_t a, uint8_t b, uint8_t c, uint8_t d);
	virtual bool GetGutters_009C610B(uint8_t *a, uint8_t *b, uint8_t *c, uint8_t *d);
	virtual bool GetMinMaxInfo_009C610B(cRZRect *out);
	virtual bool SetImage_009C610B(int32_t index, void *image);
	virtual bool Slot37_009C610B(int32_t index);

	uint32_t LenWithoutSelection_009C610B()
	{
		uint32_t n = text.size();
		if (selStart != selEnd)
			n -= abs(selEnd - selStart);
		return n;
	}
	void DrawBackground_009C610B();                     // 0x009C5FEB
	bool UpdateScroll_009C610B();                       // 0x009C61D1
	int32_t PosFromX(int32_t x);               // 0x009C610B
	bool EraseRange_009C610B(uint32_t pos, uint32_t n); // 0x009C647A
	void DrawSegment_009C610B(int32_t x, int32_t y, uint32_t pos, uint32_t n, uint32_t flags);   // 0x009C69E0
	bool InsertChar_009C610B(int32_t ch, uint32_t pos); // 0x009C6F14
	void NotifyChanged_009C610B();      // 0x009C5F4E
	void NotifyChanged2_009C610B();     // 0x009C5F72

protected:
	int32_t encoding;                          // +0xDC
	uint32_t caret;                            // +0xE0
	int32_t selStart;                          // +0xE4
	int32_t selEnd;                            // +0xE8
	uint32_t scroll;                           // +0xEC
	cLIText text;                              // +0xF0
	uint8_t flag104;                           // +0x104
	uint8_t pad105[3];
	cIGZLineFont *font;                        // +0x108
	int32_t fontHeight;                        // +0x10C
	uint32_t fontColors[3];                    // +0x110
	int32_t backgroundType;                    // +0x11C
	uint32_t colors[4];                        // +0x120
	uint32_t caretColor;                       // +0x130
	float alpha;                               // +0x134
	bool flag138;                              // +0x138
	bool flag139;                              // +0x139
	uint8_t pad13A[2];
	int32_t limit;                             // +0x13C
	int8_t gutters[4];                        // +0x140
	void *images[3];                           // +0x144
};

#pragma code_seg(".text$009C610B")
int32_t cGZWinLineInput_009C610B::PosFromX(int32_t x)
{
	int32_t prevWidth = 0;
	int32_t count = 0;
	int32_t step = 0;
	int32_t remain = text.size() - scroll;
	x -= gutters[0];
	if (x <= 0)
		return scroll;
	while (count < remain)
	{
		int32_t width = font->Width(&text[scroll], count);
		if (width > x)
		{
			if (width - x < x - prevWidth)
				return scroll + count;
			return scroll - step + count;
		}
		prevWidth = width;
		step = Fn009106A9_009C610B(text.begin() + scroll + count, text.size() - scroll - count, encoding);
		count += step;
	}
	return text.size();
}
#pragma code_seg()
// submitted: noratheexplora
