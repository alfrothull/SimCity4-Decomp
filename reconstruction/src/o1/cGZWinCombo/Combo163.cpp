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
#include "cIGZString.h"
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
struct cStrNode;
struct cStrIter
{
	cStrIter() {}
	cStrIter(cStrNode *n) : node(n) {}
	cStrIter(const cStrIter &o) : node(o.node) {}
	cStrNode *node;
};
struct cStrList
{
	cStrList(const cStrAlloc &alloc = cStrAlloc());   // 0x0043AEF0 (a list of cRZString)
	~cStrList();   // 0x0043AF20
	void pop_front();   // 0x004974C0
	cStrIter erase(cStrIter it);   // 0x00456AB0
	void erase_range(cStrIter first, cStrIter &last);   // 0x007B6F80
	cStrIter erase2(cStrIter first, cStrIter last);   // 0x007B6F80
	cStrIter begin();
	cStrIter end();
	void push_front(const cRZString &s);   // 0x0091B32D
	cStrIter insert(cStrIter pos, const cRZString &s);   // 0x00457250
	void push_back(const cRZString &s);   // 0x004580E0
	void *node;
};
struct cStrNode { cStrNode *next; cStrNode *prev; };
inline cStrIter cStrList::begin() { return cStrIter(((cStrNode *)node)->next); }
inline cStrIter cStrList::end() { return cStrIter((cStrNode *)node); }

void __cdecl ComboDrawArrow(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, uint32_t a, uint32_t b);   // 0x008D9900
class cBaseTEX
{
public:
	virtual void Unused0();
	uint8_t pad[0xd4];
};
class cIGZTEditX
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void u03();
	virtual void u04();
	virtual cIGZWin *AsIGZWin();
	virtual void u06();
	virtual void u07();
	virtual void u08();
	virtual void SetFont(cIGZUnknown *font);
	virtual void u10();
	virtual void u11();
	virtual bool SetFontColor(int32_t index, uint32_t color);
	virtual void u13();
	virtual void u14();
	virtual void u15();
	virtual void u16();
	virtual void u17();
	virtual void u18();
	virtual void u19();
	virtual void u20();
	virtual void u21();
	virtual void u22();
	virtual void u23();
	virtual void u24();
	virtual void u25();
	virtual void u26();
	virtual void u27();
	virtual void u28();
	virtual void u29();
	virtual void u30();
	virtual void u31();
	virtual void u32();
	virtual void u33();
	virtual void u34();
	virtual void u35();
	virtual void u36();
	virtual void SetOutline(bool on, uint32_t color);
	virtual void u38();
	virtual void u39();
	virtual void SetGutterA(int32_t value);
	virtual void u41();
	virtual void SetGutterB(int32_t value);
	virtual void u43();
	virtual void u44();
	virtual void u45();
	virtual void u46();
	virtual void u47();
	virtual void u48();
	virtual void SetTextRange(const char *text, uint32_t len, bool flag);
	virtual void u50();
	virtual void u51();
	virtual void u52();
	virtual void u53();
	virtual void u54();
	virtual void u55();
	virtual void u56();
	virtual void u57();
	virtual void u58();
	virtual void u59();
	virtual void u60();
	virtual void u61();
	virtual void u62();
	virtual void u63();
	virtual void u64();
	virtual void u65();
	virtual void u66();
	virtual void u67();
	virtual void u68();
	virtual void u69();
	virtual void u70();
	virtual void u71();
	virtual void u72();
	virtual void u73();
	virtual void u74();
	virtual void u75();
	virtual void SetTextFlag(uint32_t flag);
	virtual void u77();
	virtual void ClearTextFlag(uint32_t flag);
	virtual void u79();
};
class cTEObjX : public cBaseTEX, public cIGZTEditX
{
public:
	cTEObjX(uint32_t id);   // 0x009C01AF
	uint8_t pad2[0x290 - 0xdc];
};
class cIGZCOMX
{
public:
	virtual bool u0(); virtual bool u1(); virtual bool u2();
	virtual bool GetClassObject(uint32_t clsid, uint32_t iid, void **outPtr);
};
cIGZCOMX *GZCOMX();   // 0x0090DDF1

class cIGZFontW
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void u03(); virtual void u04(); virtual void u05(); virtual void u06(); virtual void u07();
	virtual void u08(); virtual void u09(); virtual void u10(); virtual void u11(); virtual void u12();
	virtual void u13(); virtual void u14(); virtual void u15(); virtual void u16(); virtual void u17();
	virtual void u18(); virtual void u19(); virtual void u20(); virtual void u21(); virtual void u22();
	virtual void u23(); virtual void u24(); virtual void u25(); virtual void u26(); virtual void u27();
	virtual void u28(); virtual void u29(); virtual void u30(); virtual void u31(); virtual void u32();
	virtual void u33(); virtual void u34(); virtual void u35(); virtual void u36(); virtual void u37();
	virtual void u38(); virtual void u39(); virtual void u40(); virtual void u41(); virtual void u42();
	virtual void u43(); virtual void u44(); virtual void u45(); virtual void u46(); virtual void u47();
	virtual int32_t Width(const char *text, uint32_t length);   // 48
};
class cBaseLBX
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	uint8_t pad[0xd4];
};
class cIGZLBY
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZWin *AsIGZWin();   // 3
	virtual void u04(); virtual void u05(); virtual void u06();
	virtual void AddItem(const cRZString *text, int32_t index, int32_t flag);   // 7
	virtual void u08(); virtual void u09();
	virtual void SelectItem(int32_t index, bool notify);   // 10
	virtual void u11(); virtual void u12(); virtual void u13(); virtual void u14(); virtual void u15();
	virtual void u16(); virtual void u17(); virtual void u18(); virtual void u19(); virtual void u20();
	virtual void u21(); virtual void u22(); virtual void u23(); virtual void u24(); virtual void u25();
	virtual void u26(); virtual void u27(); virtual void u28(); virtual void u29(); virtual void u30();
	virtual void u31(); virtual void u32(); virtual void u33(); virtual void u34(); virtual void u35();
	virtual void u36(); virtual void u37();
	virtual void SetFont(cIGZFontW *font);   // 38
	virtual void SetColorIdx(int32_t index, uint32_t color);   // 39
	virtual void u40(); virtual void u41();
	virtual void SetColorC(uint32_t color);   // 42
	virtual void u43(); virtual void u44(); virtual void u45();
	virtual void SetAlpha(float value);   // 46
	virtual void u47(); virtual void u48(); virtual void u49(); virtual void u50();
	virtual void SetFlag35(bool v);   // 51
	virtual void u52(); virtual void u53(); virtual void u54();
	virtual void SetColors2(uint32_t a, uint32_t b);   // 55
	virtual void u56();
	virtual void SetBytes54(uint8_t a, uint8_t b);   // 57
	virtual void u58();
	virtual void SetBytes56(uint8_t a, uint8_t b);   // 59
};
class cLBObjX : public cBaseLBX, public cIGZLBY
{
public:
	cLBObjX(bool flag);   // 0x009CA883
	uint8_t pad2[0x168 - 0xdc];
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

inline bool CmbAlt(uint32_t m) { return ((m >> 2) & 1) != 0; }
#pragma code_seg(".text$009CED39")
bool cGZWinCombo::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	switch (key)
	{
	case 0x26:
		SetSelection(selection - 1, true);
		break;
	case 0x28:
		if (CmbAlt(modifiers))
			do_drop_down();
		else
			SetSelection(selection + 1, true);
		break;
	default:
		return SendMsg(notificationTarget, 5, key, modifiers, 0);
	}
	return true;
}

#pragma code_seg(".text$009CF097")
void cGZWinCombo::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	int32_t w = right - left;
	int32_t h = bottom - top;
	int32_t info[4];
	GetMinMaxInfo(info);
	if (w < info[0])
		w = info[0];
	if (h < info[1])
		h = info[1];
	if (w == GetW() && h == GetH())
		cGZWin::SetArea(left, top, right, bottom);
	else
	{
		layout(w, h);
		cGZWin::SetArea(left, top, left + w, top + h);
	}
}


#pragma code_seg(".text$009CF742")
void cGZWinCombo::RemoveAllStrings()
{
	stringList.erase2(stringList.begin(), stringList.end());
	stringCount = 0;
	selection = -1;
	dirty = true;
}


#pragma code_seg()
