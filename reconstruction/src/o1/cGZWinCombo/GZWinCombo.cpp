// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZUnknown.h"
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
// ---- cGZWinCombo (Mac name; interface id 0x412CE496 at +0xD8): a combo box.
// Vtables 0xAE2970 (window, own virtuals from slot 151) and 0xAE2BE8
// (cIGZWinCombo, 42 slots). A text edit child (id 0x53430D98) shows the
// selection; the arrow button is drawn by the combo itself.

class cIGZStrX : public cIGZUnknown
{
public:
	virtual void u03() = 0; virtual void u04() = 0; virtual void u05() = 0; virtual void u06() = 0;
	virtual void u07() = 0; virtual void u08() = 0; virtual void u09() = 0;
	virtual bool IsEqual(const void *other, bool caseSensitive) = 0;   // slot 10
	virtual void u11() = 0; virtual void u12() = 0; virtual void u13() = 0;
	virtual void CopyFrom(void *other) = 0;   // slot 14
};

class cIGZImgX : public cIGZUnknown
{
public:
	virtual void u03() = 0; virtual void u04() = 0; virtual void u05() = 0; virtual void u06() = 0;
	virtual void u07() = 0; virtual void u08() = 0;
	virtual int32_t GetWidth() = 0;   // 9
	virtual int32_t GetHeight() = 0;   // 10
};

class cIGZDrawSvcC : public cIGZUnknown
{
public:
	virtual void u03() = 0; virtual void u04() = 0;
	virtual cIGZUnknown *GetFont(uint32_t id) = 0;   // slot 5
	virtual void u06() = 0;
	virtual cIGZUnknown *GetImage(uint32_t id) = 0;   // slot 7
	virtual void u08() = 0; virtual void u09() = 0; virtual void u10() = 0; virtual void u11() = 0;
	virtual void u12() = 0; virtual void u13() = 0; virtual void u14() = 0; virtual void u15() = 0;
	virtual void u16() = 0; virtual void u17() = 0; virtual void u18() = 0; virtual void u19() = 0;
	virtual void u20() = 0; virtual void u21() = 0; virtual void u22() = 0; virtual void u23() = 0;
	virtual void u24() = 0; virtual void u25() = 0; virtual void u26() = 0; virtual void u27() = 0;
	virtual void u28() = 0; virtual void u29() = 0; virtual void u30() = 0; virtual void u31() = 0;
	virtual uint32_t GetColorValue(uint32_t id) = 0;   // slot 32
};
cIGZDrawSvcC *RZGetDrawSvcC();   // 0x00913C72

struct cStrAlloc { cStrAlloc() {} };
struct cStrList
{
	cStrList(const cStrAlloc &alloc = cStrAlloc());   // 0x0043AEF0 (a list of cRZString)
	~cStrList();   // 0x0043AF20
	void *node;
};
struct cStrNode { cStrNode *next; cStrNode *prev; };

void __cdecl ComboDrawArrow(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, uint32_t a, uint32_t b);   // 0x008D9900
class cGZWinTextEditX
{
public:
	cGZWinTextEditX(uint32_t id);   // 0x009C01AF
	uint8_t data[0x290];
};

class cIGZTEditX : public cIGZUnknown
{
public:
	virtual void u03() = 0;
	virtual void u04() = 0;
	virtual cIGZWin *AsIGZWin() = 0;
	virtual void u06() = 0;
	virtual void u07() = 0;
	virtual void u08() = 0;
	virtual void SetFont(cIGZUnknown *font) = 0;
	virtual void u10() = 0;
	virtual void u11() = 0;
	virtual bool SetFontColor(int32_t index, uint32_t color) = 0;
	virtual void u13() = 0;
	virtual void u14() = 0;
	virtual void u15() = 0;
	virtual void u16() = 0;
	virtual void u17() = 0;
	virtual void u18() = 0;
	virtual void u19() = 0;
	virtual void u20() = 0;
	virtual void u21() = 0;
	virtual void u22() = 0;
	virtual void u23() = 0;
	virtual void u24() = 0;
	virtual void u25() = 0;
	virtual void u26() = 0;
	virtual void u27() = 0;
	virtual void u28() = 0;
	virtual void u29() = 0;
	virtual void u30() = 0;
	virtual void u31() = 0;
	virtual void u32() = 0;
	virtual void u33() = 0;
	virtual void u34() = 0;
	virtual void u35() = 0;
	virtual void u36() = 0;
	virtual void u37() = 0;
	virtual void u38() = 0;
	virtual void u39() = 0;
	virtual void SetGutterA(int32_t value) = 0;
	virtual void u41() = 0;
	virtual void SetGutterB(int32_t value) = 0;
	virtual void u43() = 0;
	virtual void u44() = 0;
	virtual void u45() = 0;
	virtual void u46() = 0;
	virtual void u47() = 0;
	virtual void u48() = 0;
	virtual void u49() = 0;
	virtual void u50() = 0;
	virtual void u51() = 0;
	virtual void u52() = 0;
	virtual void u53() = 0;
	virtual void u54() = 0;
	virtual void u55() = 0;
	virtual void u56() = 0;
	virtual void u57() = 0;
	virtual void u58() = 0;
	virtual void u59() = 0;
	virtual void u60() = 0;
	virtual void u61() = 0;
	virtual void u62() = 0;
	virtual void u63() = 0;
	virtual void u64() = 0;
	virtual void u65() = 0;
	virtual void u66() = 0;
	virtual void u67() = 0;
	virtual void u68() = 0;
	virtual void u69() = 0;
	virtual void u70() = 0;
	virtual void u71() = 0;
	virtual void u72() = 0;
	virtual void u73() = 0;
	virtual void u74() = 0;
	virtual void u75() = 0;
	virtual void SetTextFlag(uint32_t flag) = 0;
	virtual void u77() = 0;
	virtual void ClearTextFlag(uint32_t flag) = 0;
	virtual void u79() = 0;
};
class cIGZWinCombo : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual cIGZUnknown *GetLineInput() = 0;
	virtual cIGZTEditX *GetTextEditAuto() = 0;
	virtual void SetFlagBits(uint32_t flags) = 0;
	virtual void SetFlags(uint32_t flags) = 0;
	virtual void ClearFlag(uint32_t flags) = 0;
	virtual uint32_t IsFlagSet(uint32_t flag) = 0;
	virtual uint32_t GetFlags() = 0;
	virtual void SetFont(cIGZUnknown *font) = 0;
	virtual bool SetFontColor(int32_t index, uint32_t color) = 0;
	virtual bool GetFontColor(int32_t index, uint32_t *color) = 0;
	virtual uint32_t GetFontColorRaw(int32_t index) = 0;
	virtual bool ClearFontColor(int32_t index) = 0;
	virtual bool SetHighlightColor(uint32_t color) = 0;
	virtual bool GetHighlightColor(uint32_t *color) = 0;
	virtual bool SetHighlightFillAlpha(float alpha) = 0;
	virtual bool GetHighlightFillAlpha(float *alpha) = 0;
	virtual bool GetEditable() = 0;
	virtual bool SetEditable(bool editable) = 0;
	virtual bool SetDropDownOutlineColor(uint32_t color) = 0;
	virtual bool GetDropDownOutlineColor(uint32_t *color) = 0;
	virtual bool RemoveString(int32_t index) = 0;
	virtual bool FindString(cIGZString *text, int32_t *index) = 0;
	virtual void RemoveAllStrings() = 0;
	virtual bool InsertString(cIGZString *text, int32_t index) = 0;
	virtual bool SetSelection(int32_t index, bool notify) = 0;
	virtual bool GetSelectionText(int32_t *index, cIGZString *text) = 0;
	virtual int32_t GetSelection() = 0;
	virtual bool GetStringFromIndex(int32_t index, cIGZString *text) = 0;
	virtual bool GetIndexFromString(int32_t *index, cIGZString *text) = 0;
	virtual bool SetComboDownArrow(cIGZUnknown *image, const cRZRect *rect) = 0;
	virtual bool GetComboDownArrow(cIGZUnknown **image, cRZRect *rect) = 0;
	virtual bool SetFieldA(int32_t value) = 0;
	virtual bool GetFieldA(int32_t *value) = 0;
	virtual bool SetBtnGutter(int8_t value) = 0;
	virtual bool GetBtnGutter(int8_t *value) = 0;
	virtual bool SetTextGutters(int8_t x, int8_t y) = 0;
	virtual bool GetTextGutters(int8_t *x, int8_t *y) = 0;
	virtual bool GetMinMaxInfo(int32_t *info) = 0;
};

class cGZWinCombo : public cGZWin, public cIGZWinCombo
{
public:
	cGZWinCombo(bool editable);   // 0x009CF772
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();   // 0x008FB729
	virtual uint32_t Release();   // 0x008FB72E
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZPaint();
	virtual void SetFillColor(uint32_t color);
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x009BC237
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZWinCombo();
	virtual cIGZTEditX *GetTextEdit();
	virtual bool create_text_edit();
	virtual bool get_string_address_from_index(int32_t index, void **node);
	virtual bool layout(int32_t width, int32_t height);
	virtual bool do_drop_down();   // 0x009CF3C8
	virtual bool send_combo_changed_msg();
	virtual cIGZWin *AsIGZWin();   // 0x0095BA6F
	virtual cIGZUnknown *GetLineInput();   // 0x0092EC14
	virtual cIGZTEditX *GetTextEditAuto();
	virtual void SetFlagBits(uint32_t flags);
	virtual void SetFlags(uint32_t flags);
	virtual void ClearFlag(uint32_t flags);
	virtual uint32_t IsFlagSet(uint32_t flag);   // 0x00999055
	virtual uint32_t GetFlags();   // 0x009D7E63
	virtual void SetFont(cIGZUnknown *font);
	virtual bool SetFontColor(int32_t index, uint32_t color);
	virtual bool GetFontColor(int32_t index, uint32_t *color);
	virtual uint32_t GetFontColorRaw(int32_t index);
	virtual bool ClearFontColor(int32_t index);
	virtual bool SetHighlightColor(uint32_t color);
	virtual bool GetHighlightColor(uint32_t *color);
	virtual bool SetHighlightFillAlpha(float alpha);
	virtual bool GetHighlightFillAlpha(float *alpha);
	virtual bool GetEditable();
	virtual bool SetEditable(bool editable);
	virtual bool SetDropDownOutlineColor(uint32_t color);
	virtual bool GetDropDownOutlineColor(uint32_t *color);
	virtual bool RemoveString(int32_t index);
	virtual bool FindString(cIGZString *text, int32_t *index);
	virtual void RemoveAllStrings();
	virtual bool InsertString(cIGZString *text, int32_t index);
	virtual bool SetSelection(int32_t index, bool notify);
	virtual bool GetSelectionText(int32_t *index, cIGZString *text);
	virtual int32_t GetSelection();
	virtual bool GetStringFromIndex(int32_t index, cIGZString *text);
	virtual bool GetIndexFromString(int32_t *index, cIGZString *text);
	virtual bool SetComboDownArrow(cIGZUnknown *image, const cRZRect *rect);
	virtual bool GetComboDownArrow(cIGZUnknown **image, cRZRect *rect);
	virtual bool SetFieldA(int32_t value);
	virtual bool GetFieldA(int32_t *value);
	virtual bool SetBtnGutter(int8_t value);
	virtual bool GetBtnGutter(int8_t *value);
	virtual bool SetTextGutters(int8_t x, int8_t y);
	virtual bool GetTextGutters(int8_t *x, int8_t *y);
	virtual bool GetMinMaxInfo(int32_t *info);

protected:
	uint32_t flags;                // +0xDC
	cStrList stringList;           // +0xE0 (the std::list of strings)
	int32_t selection;             // +0xE4
	bool locked;                   // +0xE8
	uint8_t pad1[3];
	int32_t stringCount;           // +0xEC
	cIGZUnknown *font;             // +0xF0
	uint32_t fontColors[3];        // +0xF4
	uint32_t highlightColor;       // +0x100
	float highlightAlpha;          // +0x104
	uint32_t outlineColor;         // +0x108
	bool editable;                 // +0x10C
	uint8_t pad2[3];
	cIGZUnknown *arrowImage;       // +0x110
	int32_t imgLeft;               // +0x114
	int32_t imgTop;                // +0x118
	int32_t frameW;                // +0x11C
	int32_t frameH;                // +0x120
	int32_t arrowX;                // +0x124
	int32_t arrowY;                // +0x128
	int32_t frameX;                // +0x12C
	int32_t arrowColor;            // +0x130
	int8_t btnWidth;               // +0x134
	int8_t textGutterX;            // +0x135
	int8_t textGutterY;            // +0x136
	bool dirty;                    // +0x137
	uint32_t unknown138;           // +0x138
};

#pragma code_seg(".text$009CE7B3")
bool cGZWinCombo::Init()
{
	if (IsInitialized())
		return true;
	cIGZDrawSvcC *svc = RZGetDrawSvcC();
	if (svc)
	{
		if (!arrowImage)
			SetComboDownArrow(svc->GetImage(0x68963ED8), 0);
		if (arrowColor == 0xDEADBEEF)
			SetFieldA(svc->GetColorValue(0x28963F93));
		if (!font)
			SetFont(svc->GetFont(0x68963C4C));
		if (fontColors[1] == 0xDEADBEEF)
			SetFontColor(1, svc->GetColorValue(0x08963FB9));
		if (fontColors[2] == 0xDEADBEEF)
			SetFontColor(2, svc->GetColorValue(0x28963FBC));
		if (highlightColor == 0xDEADBEEF)
			SetHighlightColor(svc->GetColorValue(0x88963FB4));
	}
	if (!font)
		return false;
	create_text_edit();
	SetFlag(2, GetFlag(2));
	SetSelection(selection, false);
	layout(GetW(), GetH());
	return cGZWin::Init();
}

#pragma code_seg(".text$009CE936")
bool cGZWinCombo::Shutdown()
{
	HideWindow();
	if (arrowImage)
	{
		arrowImage->Release();
		arrowImage = 0;
	}
	if (font)
	{
		font->Release();
		font = 0;
	}
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009CEA4B")
void cGZWinCombo::SetFillColor(uint32_t color)
{
	cGZWin::SetFillColor(color);
	cIGZTEditX *edit = GetTextEdit();
	if (edit)
		edit->AsIGZWin()->SetFillColor(color);
}

#pragma code_seg(".text$009CEB87")
bool cGZWinCombo::SetTextGutters(int8_t x, int8_t y)
{
	textGutterX = x;
	textGutterY = y;
	cIGZTEditX *edit = GetTextEdit();
	if (edit)
	{
		edit->SetGutterA(textGutterX);
		edit->SetGutterB(textGutterY);
		SetSize(GetW(), GetH());
	}
	return true;
}

#pragma code_seg(".text$009CED9F")
bool cGZWinCombo::DoMessage(cGZMessage &msg)
{
	switch (msg.type)
	{
	case 0x9B1552D5:
		send_combo_changed_msg();
		break;
	case 0x9B1552D6:
	case 0x9B1552D7:
		if (!editable)
			do_drop_down();
		break;
	default:
		return cGZWin::DoMessage(msg);
	}
	return true;
}

#pragma code_seg(".text$009CEDE5")
bool cGZWinCombo::GetSelectionText(int32_t *index, cIGZString *text)
{
	*index = selection;
	GetStringFromIndex(selection, text);
	return true;
}

#pragma code_seg(".text$009CEDFF")
bool cGZWinCombo::GetStringFromIndex(int32_t index, cIGZString *text)
{
	void *node;
	bool result = get_string_address_from_index(index, &node);
	if (result)
	{
		((cIGZStrX *)text)->CopyFrom(node);
		result = true;
	}
	return result;
}

#pragma code_seg(".text$009CEE5E")
cIGZTEditX *cGZWinCombo::GetTextEdit()
{
	cIGZTEditX *edit = 0;
	if (GetChildAs(0x53430D98, 0x231A1C57, (void **)&edit))
	{
		edit->Release();
		return edit;
	}
	return 0;
}

#pragma code_seg(".text$009CEFF6")
bool cGZWinCombo::layout(int32_t width, int32_t height)
{
	if (!arrowImage)
		frameH = height;
	arrowX = width - frameW;
	arrowY = (height - frameH) / 2;
	cIGZTEditX *edit = GetTextEdit();
	if (edit)
		edit->AsIGZWin()->SetSize(arrowX - btnWidth, height);
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009CF1FB")
bool cGZWinCombo::GetComboDownArrow(cIGZUnknown **image, cRZRect *rect)
{
	*image = arrowImage;
	cRZRect r;
	r.left = imgLeft;
	r.top = imgTop;
	r.right = imgLeft + frameW * 4;
	r.bottom = frameH + imgTop;
	*rect = r;
	return *image != 0;
}

#pragma code_seg(".text$009CF2DD")
bool cGZWinCombo::GetMinMaxInfo(int32_t *info)
{
	info[0] = frameW;
	if (arrowImage)
	{
		info[0] = frameW;
		info[1] = frameH;
	}
	else
	{
		info[0] = 0x10;
		info[1] = 8;
	}
	if (GetTextEdit())
	{
		info[0] += btnWidth + 1;
		int32_t h = info[1];
		if (h < 1)
			h = 1;
		info[1] = h;
	}
	info[2] = 0x7FFFFFFF;
	info[3] = 0x7FFFFFFF;
	return true;
}

#pragma code_seg(".text$009CF343")
bool cGZWinCombo::GetIndexFromString(int32_t *index, cIGZString *text)
{
	int32_t i = 0;
	for (cStrNode *p = ((cStrNode *)stringList.node)->next; p != (cStrNode *)stringList.node; p = p->next)
	{
		if (((cIGZStrX *)text)->IsEqual((char *)p + 8, true))
		{
			*index = i;
			return true;
		}
		i++;
	}
	return false;
}

#pragma code_seg(".text$009CF38C")
bool cGZWinCombo::get_string_address_from_index(int32_t index, void **node)
{
	int32_t n = stringCount;
	if (index <= n - 1)
	{
		cStrNode *p = ((cStrNode *)stringList.node)->next;
		for (int32_t i = 0; i < n; i++)
		{
			if (i == index)
			{
				*node = (char *)p + 8;
				return true;
			}
			p = p->next;
		}
	}
	return false;
}

#pragma code_seg(".text$009CF772")
#pragma optimize("y", off)
cGZWinCombo::cGZWinCombo(bool ed) : flags(0), stringList(*(const cStrAlloc *)((char *)&ed + 3))
{
	selection = -1;
	highlightAlpha = 1.0f;
	locked = false;
	stringCount = 0;
	font = 0;
	highlightColor = 0xDEADBEEF;
	outlineColor = 0;
	editable = ed;
	arrowImage = 0;
	imgLeft = 0;
	imgTop = 0;
	frameW = 0x10;
	frameH = 8;
	arrowX = 0;
	arrowY = 0;
	frameX = 0;
	arrowColor = 0xDEADBEEF;
	btnWidth = 1;
	textGutterX = 3;
	textGutterY = 0;
	dirty = false;
	unknown138 = 0;
	for (int i = 0; i < 3; i++)
		fontColors[i] = 0xDEADBEEF;
	SetFillColor(RZGetDrawSvcC()->GetColorValue(0xA8963FB2));
}

#pragma optimize("y", on)

#pragma code_seg(".text$009CF880")
cGZWinCombo::~cGZWinCombo()
{
	Shutdown();
}

#pragma code_seg()

#pragma code_seg()
