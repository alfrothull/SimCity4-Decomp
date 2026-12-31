// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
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
#include "cIGZWinCombo.h"
#include "cIGZWinTextEdit.h"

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
// ---- cGZWinCombo_009CF241 (Mac name; interface id 0x412CE496 at +0xD8): a combo box.
// Vtables 0xAE2970 (window, own virtuals from slot 151) and 0xAE2BE8
// (cIGZWinCombo, 42 slots). A text edit child (id 0x53430D98) shows the
// selection; the arrow button is drawn by the combo itself.

class cIGZStrX_009CF241 : public cIGZUnknown
{
public:
	virtual void u03_009CF241() = 0; virtual void u04_009CF241() = 0; virtual void u05_009CF241() = 0; virtual void u06_009CF241() = 0;
	virtual void u07_009CF241() = 0; virtual void u08_009CF241() = 0; virtual void u09_009CF241() = 0;
	virtual bool IsEqual(const void *other, bool caseSensitive) = 0;   // slot 10
	virtual void u11_009CF241() = 0; virtual void u12_009CF241() = 0; virtual void u13_009CF241() = 0;
	virtual void CopyFrom_009CF241(void *other) = 0;   // slot 14
};

class cIGZDrawSvcC_009CF241 : public cIGZUnknown
{
public:
	virtual void u03_009CF241() = 0; virtual void u04_009CF241() = 0;
	virtual cIGZUnknown *GetFont(uint32_t id) = 0;   // slot 5
	virtual void u06_009CF241() = 0;
	virtual cIGZUnknown *GetImage_009CF241(uint32_t id) = 0;   // slot 7
	virtual void u08_009CF241() = 0; virtual void u09_009CF241() = 0; virtual void u10_009CF241() = 0; virtual void u11_009CF241() = 0;
	virtual void u12_009CF241() = 0; virtual void u13_009CF241() = 0; virtual void u14_009CF241() = 0; virtual void u15_009CF241() = 0;
	virtual void u16_009CF241() = 0; virtual void u17_009CF241() = 0; virtual void u18_009CF241() = 0; virtual void u19_009CF241() = 0;
	virtual void u20_009CF241() = 0; virtual void u21_009CF241() = 0; virtual void u22_009CF241() = 0; virtual void u23_009CF241() = 0;
	virtual void u24_009CF241() = 0; virtual void u25_009CF241() = 0; virtual void u26_009CF241() = 0; virtual void u27_009CF241() = 0;
	virtual void u28_009CF241() = 0; virtual void u29_009CF241() = 0; virtual void u30_009CF241() = 0; virtual void u31_009CF241() = 0;
	virtual uint32_t GetColorValue(uint32_t id) = 0;   // slot 32
};
cIGZDrawSvcC_009CF241 *RZGetDrawSvcC_009CF241();   // 0x00913C72

struct cStrAlloc_009CF241 { cStrAlloc_009CF241() {} };
struct cStrNode_009CF241;
struct cStrIter_009CF241
{
	cStrIter_009CF241() {}
	cStrIter_009CF241(cStrNode_009CF241 *n) : node(n) {}
	cStrIter_009CF241(const cStrIter_009CF241 &o) : node(o.node) {}
	cStrNode_009CF241 *node;
};
struct cStrList_009CF241
{
	cStrList_009CF241(const cStrAlloc_009CF241 &alloc = cStrAlloc_009CF241());   // 0x0043AEF0 (a list of cRZString)
	~cStrList_009CF241();   // 0x0043AF20
	void pop_front();   // 0x004974C0
	cStrIter_009CF241 erase(cStrIter_009CF241 it);   // 0x00456AB0
	void erase_range_009CF241(cStrIter_009CF241 first, cStrIter_009CF241 &last);   // 0x007B6F80
	cStrIter_009CF241 erase2_009CF241(cStrIter_009CF241 first, cStrIter_009CF241 last);   // 0x007B6F80
	cStrIter_009CF241 begin();
	cStrIter_009CF241 end();
	void push_front(const cRZString &s);   // 0x0091B32D
	cStrIter_009CF241 insert(cStrIter_009CF241 pos, const cRZString &s);   // 0x00457250
	void push_back(const cRZString &s);   // 0x004580E0
	void *node;
};
struct cStrNode_009CF241 { cStrNode_009CF241 *next; cStrNode_009CF241 *prev; };
inline cStrIter_009CF241 cStrList_009CF241::begin() { return cStrIter_009CF241(((cStrNode_009CF241 *)node)->next); }
inline cStrIter_009CF241 cStrList_009CF241::end() { return cStrIter_009CF241((cStrNode_009CF241 *)node); }

void __cdecl ComboDrawArrow_009CF241(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, uint32_t a, uint32_t b);   // 0x008D9900
class cBaseTEX_009CF241
{
public:
	virtual void Unused0_009CF241();
	uint8_t pad[0xd4];
};
class cTEObjX_009CF241 : public cBaseTEX_009CF241, public cIGZWinTextEdit
{
public:
	cTEObjX_009CF241(uint32_t id);   // 0x009C01AF
	uint8_t pad2[0x290 - 0xdc];
};
class cIGZCOMX_009CF241
{
public:
	virtual bool u0_009CF241(); virtual bool u1_009CF241(); virtual bool u2_009CF241();
	virtual bool GetClassObject(uint32_t clsid, uint32_t iid, void **outPtr);
};
cIGZCOMX_009CF241 *GZCOMX_009CF241();   // 0x0090DDF1

class cIGZFontW_009CF241
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void u03_009CF241(); virtual void u04_009CF241(); virtual void u05_009CF241(); virtual void u06_009CF241(); virtual void u07_009CF241();
	virtual void u08_009CF241(); virtual void u09_009CF241(); virtual void u10_009CF241(); virtual void u11_009CF241(); virtual void u12_009CF241();
	virtual void u13_009CF241(); virtual void u14_009CF241(); virtual void u15_009CF241(); virtual void u16_009CF241(); virtual void u17_009CF241();
	virtual void u18_009CF241(); virtual void u19_009CF241(); virtual void u20_009CF241(); virtual void u21_009CF241(); virtual void u22_009CF241();
	virtual void u23_009CF241(); virtual void u24_009CF241(); virtual void u25_009CF241(); virtual void u26_009CF241(); virtual void u27_009CF241();
	virtual void u28_009CF241(); virtual void u29_009CF241(); virtual void u30_009CF241(); virtual void u31_009CF241(); virtual void u32_009CF241();
	virtual void u33_009CF241(); virtual void u34_009CF241(); virtual void u35_009CF241(); virtual void u36_009CF241(); virtual void u37_009CF241();
	virtual void u38_009CF241(); virtual void u39_009CF241(); virtual void u40_009CF241(); virtual void u41_009CF241(); virtual void u42_009CF241();
	virtual void u43_009CF241(); virtual void u44_009CF241(); virtual void u45_009CF241(); virtual void u46_009CF241(); virtual void u47_009CF241();
	virtual int32_t Width(const char *text, uint32_t length);   // 48
};
class cBaseLBX_009CF241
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
class cIGZLBY_009CF241
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZWin *AsIGZWin();   // 3
	virtual void u04_009CF241(); virtual void u05_009CF241(); virtual void u06_009CF241();
	virtual void AddItem(const cRZString *text, int32_t index, int32_t flag);   // 7
	virtual void u08_009CF241(); virtual void u09_009CF241();
	virtual void SelectItem(int32_t index, bool notify);   // 10
	virtual void u11_009CF241(); virtual void u12_009CF241(); virtual void u13_009CF241(); virtual void u14_009CF241(); virtual void u15_009CF241();
	virtual void u16_009CF241(); virtual void u17_009CF241(); virtual void u18_009CF241(); virtual void u19_009CF241(); virtual void u20_009CF241();
	virtual void u21_009CF241(); virtual void u22_009CF241(); virtual void u23_009CF241(); virtual void u24_009CF241(); virtual void u25_009CF241();
	virtual void u26_009CF241(); virtual void u27_009CF241(); virtual void u28_009CF241(); virtual void u29_009CF241(); virtual void u30_009CF241();
	virtual void u31_009CF241(); virtual void u32_009CF241(); virtual void u33_009CF241(); virtual void u34_009CF241(); virtual void u35_009CF241();
	virtual void u36_009CF241(); virtual void u37_009CF241();
	virtual void SetFont_009CF241(cIGZFontW_009CF241 *font);   // 38
	virtual void SetColorIdx(int32_t index, uint32_t color);   // 39
	virtual void u40_009CF241(); virtual void u41_009CF241();
	virtual void SetColorC(uint32_t color);   // 42
	virtual void u43_009CF241(); virtual void u44_009CF241(); virtual void u45_009CF241();
	virtual void SetAlpha(float value);   // 46
	virtual void u47_009CF241(); virtual void u48_009CF241(); virtual void u49_009CF241(); virtual void u50_009CF241();
	virtual void SetFlag35(bool v);   // 51
	virtual void u52_009CF241(); virtual void u53_009CF241(); virtual void u54_009CF241();
	virtual void SetColors2(uint32_t a, uint32_t b);   // 55
	virtual void u56_009CF241();
	virtual void SetBytes54(uint8_t a, uint8_t b);   // 57
	virtual void u58_009CF241();
	virtual void SetBytes56(uint8_t a, uint8_t b);   // 59
};
class cLBObjX_009CF241 : public cBaseLBX_009CF241, public cIGZLBY_009CF241
{
public:
	cLBObjX_009CF241(bool flag);   // 0x009CA883
	uint8_t pad2[0x168 - 0xdc];
};

class cGZWinCombo_009CF241 : public cGZWin, public cIGZWinCombo
{
public:
	cGZWinCombo_009CF241(bool editable);   // 0x009CF772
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
	virtual ~cGZWinCombo_009CF241();
	virtual cIGZWinTextEdit *GetTextEdit_009CF241();
	virtual bool create_text_edit_009CF241();
	virtual bool get_string_address_from_index_009CF241(int32_t index, void **node);
	virtual bool layout(int32_t width, int32_t height);
	virtual bool do_drop_down();   // 0x009CF3C8
	virtual bool send_combo_changed_msg_009CF241();
	virtual cIGZWin *AsIGZWin();   // 0x0095BA6F
	virtual cIGZUnknown *GetLineInput_009CF241();   // 0x0092EC14
	virtual cIGZWinTextEdit *GetTextEditAuto_009CF241();
	virtual void SetFlagBits_009CF241(uint32_t flags);
	virtual void SetFlags_009CF241(uint32_t flags);
	virtual void ClearFlag_009CF241(uint32_t flags);
	virtual uint32_t IsFlagSet_009CF241(uint32_t flag);   // 0x00999055
	virtual uint32_t GetFlags_009CF241();   // 0x009D7E63
	virtual void SetFont_009CF241(cIGZUnknown *font);
	virtual bool SetFontColor_009CF241(int32_t index, uint32_t color);
	virtual bool GetFontColor_009CF241(int32_t index, uint32_t *color);
	virtual uint32_t GetFontColorRaw_009CF241(int32_t index);
	virtual bool ClearFontColor_009CF241(int32_t index);
	virtual bool SetHighlightColor_009CF241(uint32_t color);
	virtual bool GetHighlightColor_009CF241(uint32_t *color);
	virtual bool SetHighlightFillAlpha_009CF241(float alpha);
	virtual bool GetHighlightFillAlpha_009CF241(float *alpha);
	virtual bool GetEditable_009CF241();
	virtual bool SetEditable_009CF241(bool editable);
	virtual bool SetDropDownOutlineColor_009CF241(uint32_t color);
	virtual bool GetDropDownOutlineColor_009CF241(uint32_t *color);
	virtual bool RemoveString_009CF241(int32_t index);
	virtual bool FindString_009CF241(cIGZString *text, int32_t *index);
	virtual void RemoveAllStrings_009CF241();
	virtual bool InsertString_009CF241(cIGZString *text, int32_t index);
	virtual bool SetSelection_009CF241(int32_t index, bool notify);
	virtual bool GetSelectionText_009CF241(int32_t *index, cIGZString *text);
	virtual int32_t GetSelection_009CF241();
	virtual bool GetStringFromIndex_009CF241(int32_t index, cIGZString *text);
	virtual bool GetIndexFromString_009CF241(int32_t *index, cIGZString *text);
	virtual bool SetComboDownArrow_009CF241(cIGZUnknown *image, const cRZRect *rect);
	virtual bool GetComboDownArrow_009CF241(cIGZUnknown **image, cRZRect *rect);
	virtual bool SetFieldA_009CF241(int32_t value);
	virtual bool GetFieldA_009CF241(int32_t *value);
	virtual bool SetBtnGutter_009CF241(int8_t value);
	virtual bool GetBtnGutter_009CF241(int8_t *value);
	virtual bool SetTextGutters_009CF241(int8_t x, int8_t y);
	virtual bool GetTextGutters_009CF241(int8_t *x, int8_t *y);
	virtual bool GetMinMaxInfo(int32_t *info);

protected:
	uint32_t flags;                // +0xDC
	cStrList_009CF241 stringList;           // +0xE0 (the std::list of strings)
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
	cIGZBuffer *arrowImage;       // +0x110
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

// (header shared with f163_combo.cpp)
inline bool CmbAlt_009CF241(uint32_t m) { return ((m >> 2) & 1) != 0; }

// NEAR MISSES (f163): GZPaint 9CF241 (src rect scheduling only), InsertString_009CF241 9CF975 (esi/edi swap only), RemoveString_009CF241 9CF6EC (tail block placed after loop instead of after pop_front)
void __cdecl ComboDrawArrowB_009CF241(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, bool a, uint32_t b);   // 0x008D9900
struct cCmbRect_009CF241 : public cRZRect
{
	void SetPosSize(int32_t x, int32_t y, int32_t w, int32_t h)
	{
		left = x;
		right = x + w;
		top = y;
		bottom = y + h;
	}
};
#pragma code_seg(".text$009CF241")
bool cGZWinCombo_009CF241::GZPaint()
{
	cIGZBuffer *img = arrowImage;
	cCmbRect_009CF241 dst;
	int32_t dx = arrowX + rect24.left;
	int32_t dy = arrowY + rect24.top;
	dst.SetPosSize(dx, dy, frameW, frameH);
	if (img)
	{
		cRZRect src(frameX, imgTop, frameX + frameW, imgTop + frameH);
		member6C->Blt(img, src, dst);
	}
	else
		ComboDrawArrowB_009CF241(member6C, &dst, arrowColor, !locked, 1);
	return true;
}


#pragma code_seg()
// submitted: noratheexplora
