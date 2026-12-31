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
#pragma warning(disable: 4716)

// ---- cGZWinText (name from the Mac build symbols and the interface ID
// 0x212CDC1F = cIGZWinText): a window that draws a caption in a font. Second
// base cIGZWinText at +0xD8. The interface methods are numbered by vtable slot
// (overloads would be regrouped by the compiler); names after the Mac build.

// (the draw service: slot 5 looks up a font by ID)
class cIGZFontService : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZFont *GetFont(uint32_t id) = 0;   // slot 5
};

cIGZFontService *RZGetFontService();   // 0x00913C72 (the draw service)
void RZDrawRectangleOutline(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, int32_t width);   // 0x008D9360

template <class T>
class cRZAutoRefCountA : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

struct cFontColor
{
	cFontColor() : value(0xFF000000) {}
	uint32_t value;
};

class cIGZWinText : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual cIGZString &SetCaption(cIGZString const &caption) = 0;
	virtual bool FitWindowToText(bool a, bool b) = 0;
	virtual bool GetWinTextFlag(uint32_t flag) = 0;
	virtual bool SetWinTextFlag(uint32_t flag, bool value) = 0;
	virtual bool SetTextColorIdx(int32_t index, uint32_t color) = 0;       // slot 8
	virtual bool SetTextColorRef(int32_t index, uint32_t color) = 0;       // 9
	virtual bool SetTextColor0(uint32_t color) = 0;                        // 10
	virtual bool GetTextColorIdx(int32_t index, uint32_t *color) = 0;      // 11
	virtual bool GetTextColorRef(int32_t index, uint32_t *color) = 0;      // 12
	virtual bool GetTextColor0(uint32_t *color) = 0;                       // 13
	virtual bool ClearTextColorIdx(int32_t index) = 0;                     // 14
	virtual bool ClearTextColor() = 0;                                     // 15
	virtual bool SetBackgroundOpaque(bool value) = 0;
	virtual bool IsBackgroundOpaque() = 0;
	virtual bool SetFont(cIGZFont *font) = 0;
	virtual bool SetFontStyle(uint32_t style) = 0;
	virtual bool GetFontStyle(uint32_t *style) = 0;
	virtual bool SetAlignment(uint32_t alignment) = 0;
	virtual bool GetAlignment(uint32_t *alignment) = 0;
	virtual bool SetGutters(int8_t x, int8_t y) = 0;
	virtual bool GetGutters(int8_t *x, int8_t *y) = 0;
	virtual bool SetTextOffsets(int8_t x, int8_t y) = 0;
	virtual bool GetTextOffsets(int8_t *x, int8_t *y) = 0;
	virtual void SetOutlineUse(bool use, uint32_t color) = 0;
	virtual void GetOutlineUse(bool *use, uint32_t *color) = 0;
};

class cGZWinText : public cGZWin, public cIGZWinText
{
public:
	cGZWinText();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual cIGZString &SetCaption(cIGZString const &text);
	virtual bool GZPaint();
	virtual void SetFillColor(uint32_t color);
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual ~cGZWinText();
	virtual cIGZWin *AsIGZWin();
	virtual bool FitWindowToText(bool a, bool b);
	virtual bool GetWinTextFlag(uint32_t flag);
	virtual bool SetWinTextFlag(uint32_t flag, bool value);
	virtual bool SetTextColorIdx(int32_t index, uint32_t color);
	virtual bool SetTextColorRef(int32_t index, uint32_t color);
	virtual bool SetTextColor0(uint32_t color);
	virtual bool GetTextColorIdx(int32_t index, uint32_t *color);
	virtual bool GetTextColorRef(int32_t index, uint32_t *color);
	virtual bool GetTextColor0(uint32_t *color);
	virtual bool ClearTextColorIdx(int32_t index);
	virtual bool ClearTextColor();
	virtual bool SetBackgroundOpaque(bool value);
	virtual bool IsBackgroundOpaque();
	virtual bool SetFont(cIGZFont *newFont);
	virtual bool SetFontStyle(uint32_t style);
	virtual bool GetFontStyle(uint32_t *style);
	virtual bool SetAlignment(uint32_t newAlignment);
	virtual bool GetAlignment(uint32_t *outAlignment);
	virtual bool SetGutters(int8_t x, int8_t y);
	virtual bool GetGutters(int8_t *x, int8_t *y);
	virtual bool SetTextOffsets(int8_t x, int8_t y);
	virtual bool GetTextOffsets(int8_t *x, int8_t *y);
	virtual void SetOutlineUse(bool use, uint32_t color);
	virtual void GetOutlineUse(bool *use, uint32_t *color);
	void GetMinTextArea(cRZRect &area, bool multiLine, bool bounded);   // 0x009C1BD9
	void CalcTextPos();   // 0x009C1E6D

protected:
	const char *CapData() const { return *reinterpret_cast<const char *const *>(reinterpret_cast<const char *>(&caption) + 4); }
	int32_t CapLen() const { return *reinterpret_cast<const int32_t *>(reinterpret_cast<const char *>(&caption) + 8) - *reinterpret_cast<const int32_t *>(reinterpret_cast<const char *>(&caption) + 4); }
	const std::string &CaptionString() const
	{
		return *reinterpret_cast<const std::string *>(reinterpret_cast<const char *>(&caption) + 4);
	}

	cRZAutoRefCountA<cIGZFont> font;   // +0xDC
	uint32_t fontStyle;                // +0xE0
	int8_t gutterX, gutterY;           // +0xE4
	int8_t offsetX, offsetY;           // +0xE6
	cRZRect textPos;                   // +0xE8
	uint32_t textFlags;                // +0xF8
	uint32_t outlineColor;             // +0xFC
	uint32_t unknown100;
	uint32_t alignment;                // +0x104
	cFontColor colors[2];              // +0x108 (0xDEADBEEF: unset)
	uint32_t horizontalAlign;          // +0x110
};

#pragma code_seg(".text$009C1889")
bool cGZWinText::SetTextColorIdx(int32_t index, uint32_t color)
{
	switch (index)
	{
	case 0:
		colors[0].value = color;
		break;
	case 1:
		colors[1].value = color;
		break;
	default:
		return false;
	}
	if (font)
	{
		uint32_t c = colors[0].value;
		SetWinTextFlag(0x10000000, c == ConvertNativeToPackedRGB(font->GetFontColor()) && (c = colors[1].value, c == ConvertNativeToPackedRGB(font->GetFontBackgroundColor())));
	}
	else
		SetWinTextFlag(0x10000000, false);
	InvalidateSelfAndParents();
	return true;
}


#pragma code_seg()
