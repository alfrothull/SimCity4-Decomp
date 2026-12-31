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

#pragma code_seg(".text$009C160F")
bool cGZWinText::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x212CDC1F)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinText *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009C163C")
bool cGZWinText::DoMessage(cGZMessage &msg)
{
	uint32_t type = msg.type;
	if (type == 5 || type == 6)
		return cGZWin::DoMessage(msg);
	if (GetWinTextFlag(1) && parent)
	{
		if (msg.type >= 7 && msg.type <= 0xE)
		{
			msg.data1 += GetL();
			msg.data2 += GetT();
		}
		return parent->DoMessage(msg);
	}
	return false;
}

#pragma code_seg(".text$009C16A9")
void cGZWinText::SetFillColor(uint32_t color)
{
	cGZWin::SetFillColor(color);
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C16C3")
bool cGZWinText::SetTextColor0(uint32_t color)
{
	return SetTextColorRef(0, color);
}

#pragma code_seg(".text$009C16D1")
bool cGZWinText::GetTextColor0(uint32_t *color)
{
	return GetTextColorRef(0, color);
}

#pragma code_seg(".text$009C16DF")
bool cGZWinText::ClearTextColor()
{
	return ClearTextColorIdx(0);
}

#pragma code_seg(".text$009C16E7")
bool cGZWinText::SetBackgroundOpaque(bool value)
{
	return SetWinTextFlag(4, value);
}

#pragma code_seg(".text$009C16F5")
bool cGZWinText::IsBackgroundOpaque()
{
	return GetWinTextFlag(4);
}

#pragma code_seg(".text$009C16FD")
bool cGZWinText::SetFontStyle(uint32_t style)
{
	fontStyle = style;
	if (IsInitialized())
	{
		uint32_t id = fontStyle ? fontStyle : 0x68963C4C;
		cIGZFont *newFont = RZGetFontService()->GetFont(id);
		if (newFont)
			SetFont(newFont);
	}
	return true;
}

#pragma code_seg(".text$009C1745")
bool cGZWinText::GetFontStyle(uint32_t *style)
{
	if (fontStyle)
	{
		*style = fontStyle;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C175B")
bool cGZWinText::GetGutters(int8_t *x, int8_t *y)
{
	*x = gutterX;
	*y = gutterY;
	return true;
}

#pragma code_seg(".text$009C1772")
bool cGZWinText::SetTextOffsets(int8_t x, int8_t y)
{
	offsetX = x;
	offsetY = y;
	return true;
}

#pragma code_seg(".text$009C1785")
bool cGZWinText::GetTextOffsets(int8_t *x, int8_t *y)
{
	*x = offsetX;
	*y = offsetY;
	return true;
}

#pragma code_seg(".text$009C179C")
void cGZWinText::SetOutlineUse(bool use, uint32_t color)
{
	if (use)
		textFlags |= 8;
	else
		textFlags &= ~8;
	outlineColor = color;
}

#pragma code_seg(".text$009C17B7")
void cGZWinText::GetOutlineUse(bool *use, uint32_t *color)
{
	*use = (textFlags & 8) != 0;
	*color = outlineColor;
}

#pragma code_seg(".text$009C17D1")
bool cGZWinText::GetAlignment(uint32_t *outAlignment)
{
	*outAlignment = alignment;
	return true;
}

#pragma code_seg(".text$009C17DF")
bool cGZWinText::Init()
{
	if (!IsInitialized())
	{
		cGZWin::Init();
		if (!font)
		{
			cIGZFontService *service = RZGetFontService();
			if (service)
			{
				uint32_t id = fontStyle;
				if (!id)
					id = 0x68963C4C;
				cIGZFont *newFont = service->GetFont(id);
				if (!newFont)
					newFont = service->GetFont(0x68963C4C);
				SetFont(newFont);
			}
		}
	}
	return true;
}

#pragma code_seg(".text$009C183F")
bool cGZWinText::Shutdown()
{
	if (IsInitialized())
	{
		font.Assign(NULL);
		return cGZWin::Shutdown();
	}
	return true;
}

#pragma code_seg(".text$009C1864")
bool cGZWinText::SetTextColorRef(int32_t index, uint32_t color)
{
	uint32_t packed = ConvertNativeToPackedRGB(color);
	return SetTextColorIdx(index, packed);
}

#pragma code_seg(".text$009C1931")
bool cGZWinText::GetTextColorRef(int32_t index, uint32_t *color)
{
	if (index >= 0 && index <= 1)
	{
		uint32_t packed = colors[index].value;
		if (packed != 0xDEADBEEF)
		{
			*color = ConvertPackedRGBToNative(packed);
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009C1967")
bool cGZWinText::GetTextColorIdx(int32_t index, uint32_t *color)
{
	if (index >= 0 && index <= 1)
	{
		uint32_t packed = colors[index].value;
		if (packed != 0xDEADBEEF)
		{
			*color = packed;
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009C198E")
bool cGZWinText::ClearTextColorIdx(int32_t index)
{
	switch (index)
	{
	case 0:
		return SetTextColorRef(0, font->GetFontColor());
	case 1:
		return SetTextColorRef(1, font->GetFontBackgroundColor());
	}
	return false;
}

#pragma code_seg(".text$009C2094")
bool cGZWinText::SetGutters(int8_t x, int8_t y)
{
	gutterX = x;
	gutterY = y;
	CalcTextPos();
	return true;
}

#pragma code_seg(".text$009C20B2")
cIGZString &cGZWinText::SetCaption(cIGZString const &text)
{
	cGZWin::SetCaption(text);
	CalcTextPos();
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C19C8")
cGZWinText::cGZWinText()
	: fontStyle(0), gutterX(2), gutterY(2), offsetX(0), offsetY(0), textPos(0, 0, 8, 8),
	  textFlags(6), outlineColor(0), alignment(0)
{
	flags &= ~0x8000;
	horizontalAlign = 0;
	for (int i = 0; i < 2; i++)
		colors[i].value = 0xDEADBEEF;
}

#pragma code_seg(".text$009C1A6B")
cGZWinText::~cGZWinText()
{
	cGZWinText::Shutdown();
}

#pragma code_seg(".text$009C1E18")
bool cGZWinText::FitWindowToText(bool a, bool b)
{
	cRZRect area;
	GetMinTextArea(area, a, b);
	area.right += gutterX * 2;
	area.bottom += gutterY * 2;
	SetSize(area.right - area.left, area.bottom - area.top);
	return true;
}

#pragma code_seg(".text$009C1F89")
bool cGZWinText::SetWinTextFlag(uint32_t flag, bool value)
{
	if (value)
		textFlags |= flag;
	else
		textFlags &= ~flag;
	switch (flag)
	{
	case 4:
		SetFlag(0x20000, !value);
		SetFlag(0x40000, GetFlag(0x20000));
		InvalidateSelfAndParents();
		break;
	case 2:
		CalcTextPos();
		InvalidateSelfAndParents();
		break;
	}
	return true;
}

#pragma code_seg(".text$009C200E")
bool cGZWinText::SetFont(cIGZFont *newFont)
{
	if (newFont != font)
	{
		font.Assign(newFont);
		if (font)
		{
			if (colors[0].value == 0xDEADBEEF)
				SetTextColorRef(0, font->GetFontColor());
			if (colors[1].value == 0xDEADBEEF)
				SetTextColorRef(1, font->GetFontBackgroundColor());
		}
		SetTextColorIdx(0, colors[0].value);
		SetTextColorIdx(1, colors[1].value);
		CalcTextPos();
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C20D3")
void cGZWinText::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	int32_t width = right - left;
	int32_t height = bottom - top;
	if (width < 0)
		width = 0;
	if (height < 0)
		height = 0;
	bool widthChanged = width != GetW();
	bool heightChanged = height != GetH();
	cGZWin::SetArea(left, top, right, bottom);
	if (widthChanged || heightChanged)
		CalcTextPos();
}

#pragma code_seg()
