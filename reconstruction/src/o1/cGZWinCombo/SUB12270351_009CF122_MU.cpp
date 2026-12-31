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
// ---- cGZWinCombo_009CF122 (Mac name; interface id 0x412CE496 at +0xD8): a combo box.
// Vtables 0xAE2970 (window, own virtuals from slot 151) and 0xAE2BE8
// (cIGZWinCombo_009CF122, 42 slots). A text edit child (id 0x53430D98) shows the
// selection; the arrow button is drawn by the combo itself.

class cIGZStrX_009CF122 : public cIGZUnknown
{
public:
	virtual void u03_009CF122() = 0; virtual void u04_009CF122() = 0; virtual void u05_009CF122() = 0; virtual void u06_009CF122() = 0;
	virtual void u07_009CF122() = 0; virtual void u08_009CF122() = 0; virtual void u09_009CF122() = 0;
	virtual bool IsEqual(const void *other, bool caseSensitive) = 0;   // slot 10
	virtual void u11_009CF122() = 0; virtual void u12_009CF122() = 0; virtual void u13_009CF122() = 0;
	virtual void CopyFrom_009CF122(void *other) = 0;   // slot 14
};

class cIGZImgX_009CF122 : public cIGZUnknown
{
public:
	virtual void u03_009CF122() = 0; virtual void u04_009CF122() = 0; virtual void u05_009CF122() = 0; virtual void u06_009CF122() = 0;
	virtual void u07_009CF122() = 0; virtual void u08_009CF122() = 0;
	virtual int32_t GetWidth() = 0;   // 9
	virtual int32_t GetHeight() = 0;   // 10
};

class cIGZDrawSvcC_009CF122 : public cIGZUnknown
{
public:
	virtual void u03_009CF122() = 0; virtual void u04_009CF122() = 0;
	virtual cIGZUnknown *GetFont(uint32_t id) = 0;   // slot 5
	virtual void u06_009CF122() = 0;
	virtual cIGZUnknown *GetImage_009CF122(uint32_t id) = 0;   // slot 7
	virtual void u08_009CF122() = 0; virtual void u09_009CF122() = 0; virtual void u10_009CF122() = 0; virtual void u11_009CF122() = 0;
	virtual void u12_009CF122() = 0; virtual void u13_009CF122() = 0; virtual void u14_009CF122() = 0; virtual void u15_009CF122() = 0;
	virtual void u16_009CF122() = 0; virtual void u17_009CF122() = 0; virtual void u18_009CF122() = 0; virtual void u19_009CF122() = 0;
	virtual void u20_009CF122() = 0; virtual void u21_009CF122() = 0; virtual void u22_009CF122() = 0; virtual void u23_009CF122() = 0;
	virtual void u24_009CF122() = 0; virtual void u25_009CF122() = 0; virtual void u26_009CF122() = 0; virtual void u27_009CF122() = 0;
	virtual void u28_009CF122() = 0; virtual void u29_009CF122() = 0; virtual void u30_009CF122() = 0; virtual void u31_009CF122() = 0;
	virtual uint32_t GetColorValue(uint32_t id) = 0;   // slot 32
};
cIGZDrawSvcC_009CF122 *RZGetDrawSvcC_009CF122();   // 0x00913C72

struct cStrAlloc_009CF122 { cStrAlloc_009CF122() {} };
struct cStrList_009CF122
{
	cStrList_009CF122(const cStrAlloc_009CF122 &alloc = cStrAlloc_009CF122());   // 0x0043AEF0 (a list of cRZString)
	~cStrList_009CF122();   // 0x0043AF20
	void *node;
};
struct cStrNode_009CF122 { cStrNode_009CF122 *next; cStrNode_009CF122 *prev; };

void __cdecl ComboDrawArrow_009CF122(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, uint32_t a, uint32_t b);   // 0x008D9900
class cGZWinTextEditX_009CF122
{
public:
	cGZWinTextEditX_009CF122(uint32_t id);   // 0x009C01AF
	uint8_t data[0x290];
};

struct cModBits_009CF122 { uint32_t shift : 1; uint32_t ctrl : 1; uint32_t alt : 1; };
class cIGZTEditX_009CF122 : public cIGZUnknown
{
public:
	virtual void u03_009CF122() = 0;
	virtual void u04_009CF122() = 0;
	virtual cIGZWin *AsIGZWin() = 0;
	virtual void u06_009CF122() = 0;
	virtual void u07_009CF122() = 0;
	virtual void u08_009CF122() = 0;
	virtual void SetFont_009CF122(cIGZUnknown *font) = 0;
	virtual void u10_009CF122() = 0;
	virtual void u11_009CF122() = 0;
	virtual bool SetFontColor_009CF122(int32_t index, uint32_t color) = 0;
	virtual void u13_009CF122() = 0;
	virtual void u14_009CF122() = 0;
	virtual void u15_009CF122() = 0;
	virtual void u16_009CF122() = 0;
	virtual void u17_009CF122() = 0;
	virtual void u18_009CF122() = 0;
	virtual void u19_009CF122() = 0;
	virtual void u20_009CF122() = 0;
	virtual void u21_009CF122() = 0;
	virtual void u22_009CF122() = 0;
	virtual void u23_009CF122() = 0;
	virtual void u24_009CF122() = 0;
	virtual void u25_009CF122() = 0;
	virtual void u26_009CF122() = 0;
	virtual void u27_009CF122() = 0;
	virtual void u28_009CF122() = 0;
	virtual void u29_009CF122() = 0;
	virtual void u30_009CF122() = 0;
	virtual void u31_009CF122() = 0;
	virtual void u32_009CF122() = 0;
	virtual void u33_009CF122() = 0;
	virtual void u34_009CF122() = 0;
	virtual void u35_009CF122() = 0;
	virtual void u36_009CF122() = 0;
	virtual void u37_009CF122() = 0;
	virtual void u38_009CF122() = 0;
	virtual void u39_009CF122() = 0;
	virtual void SetGutterA_009CF122(int32_t value) = 0;
	virtual void u41_009CF122() = 0;
	virtual void SetGutterB_009CF122(int32_t value) = 0;
	virtual void u43_009CF122() = 0;
	virtual void u44_009CF122() = 0;
	virtual void u45_009CF122() = 0;
	virtual void u46_009CF122() = 0;
	virtual void u47_009CF122() = 0;
	virtual void u48_009CF122() = 0;
	virtual void u49_009CF122() = 0;
	virtual void u50_009CF122() = 0;
	virtual void u51_009CF122() = 0;
	virtual void u52_009CF122() = 0;
	virtual void u53_009CF122() = 0;
	virtual void u54_009CF122() = 0;
	virtual void u55_009CF122() = 0;
	virtual void u56_009CF122() = 0;
	virtual void u57_009CF122() = 0;
	virtual void u58_009CF122() = 0;
	virtual void u59_009CF122() = 0;
	virtual void u60_009CF122() = 0;
	virtual void u61_009CF122() = 0;
	virtual void u62_009CF122() = 0;
	virtual void u63_009CF122() = 0;
	virtual void u64_009CF122() = 0;
	virtual void u65_009CF122() = 0;
	virtual void u66_009CF122() = 0;
	virtual void u67_009CF122() = 0;
	virtual void u68_009CF122() = 0;
	virtual void u69_009CF122() = 0;
	virtual void u70_009CF122() = 0;
	virtual void u71_009CF122() = 0;
	virtual void u72_009CF122() = 0;
	virtual void u73_009CF122() = 0;
	virtual void u74_009CF122() = 0;
	virtual void u75_009CF122() = 0;
	virtual void SetTextFlag_009CF122(uint32_t flag) = 0;
	virtual void u77_009CF122() = 0;
	virtual void ClearTextFlag_009CF122(uint32_t flag) = 0;
	virtual void u79_009CF122() = 0;
};
class cIGZWinCombo_009CF122 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual cIGZUnknown *GetLineInput_009CF122() = 0;
	virtual cIGZTEditX_009CF122 *GetTextEdit_009CF122() = 0;
	virtual void SetFlag(uint32_t flags) = 0;
	virtual void SetFlags_009CF122(uint32_t flags) = 0;
	virtual void ClearFlag_009CF122(uint32_t flags) = 0;
	virtual uint32_t IsFlagSet_009CF122(uint32_t flag) = 0;
	virtual uint32_t GetFlags_009CF122() = 0;
	virtual void SetFont_009CF122(cIGZUnknown *font) = 0;
	virtual bool SetFontColor_009CF122(int32_t index, uint32_t color) = 0;
	virtual bool GetFontColor_009CF122(int32_t index, uint32_t *color) = 0;
	virtual uint32_t GetFontColor_009CF122(int32_t index) = 0;
	virtual bool ClearFontColor_009CF122(int32_t index) = 0;
	virtual bool SetHighlightColor_009CF122(uint32_t color) = 0;
	virtual bool GetHighlightColor_009CF122(uint32_t *color) = 0;
	virtual bool SetHighlightFillAlpha_009CF122(float alpha) = 0;
	virtual bool GetHighlightFillAlpha_009CF122(float *alpha) = 0;
	virtual bool GetEditable_009CF122() = 0;
	virtual bool SetEditable_009CF122(bool editable) = 0;
	virtual bool SetDropDownOutlineColor_009CF122(uint32_t color) = 0;
	virtual bool GetDropDownOutlineColor_009CF122(uint32_t *color) = 0;
	virtual bool RemoveString_009CF122(int32_t index) = 0;
	virtual bool vfn_0x64_009CF122(cIGZString *text, int32_t *index) = 0;
	virtual void RemoveAllStrings_009CF122() = 0;
	virtual bool InsertString_009CF122(cIGZString *text, int32_t index) = 0;
	virtual bool SetSelection_009CF122(int32_t index, bool notify) = 0;
	virtual bool GetSelection_009CF122(int32_t *index, cIGZString *text) = 0;
	virtual int32_t GetSelection_009CF122() = 0;
	virtual bool GetStringFromIndex_009CF122(int32_t index, cIGZString *text) = 0;
	virtual bool GetIndexFromString_009CF122(int32_t *index, cIGZString *text) = 0;
	virtual bool SetComboDownArrow(cIGZUnknown *image, const cRZRect *rect) = 0;
	virtual bool GetComboDownArrow_009CF122(cIGZUnknown **image, cRZRect *rect) = 0;
	virtual bool SetComboDownColor_009CF122(int32_t value) = 0;
	virtual bool GetComboDownColor_009CF122(int32_t *value) = 0;
	virtual bool SetBtnGutter_009CF122(int8_t value) = 0;
	virtual bool GetBtnGutter_009CF122(int8_t *value) = 0;
	virtual bool SetTextGutters_009CF122(int8_t x, int8_t y) = 0;
	virtual bool GetTextGutters_009CF122(int8_t *x, int8_t *y) = 0;
	virtual bool GetMinMaxInfo(int32_t *info) = 0;
};

class cGZWinCombo_009CF122 : public cGZWin, public cIGZWinCombo_009CF122
{
public:
	cGZWinCombo_009CF122(bool editable);   // 0x009CF772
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
	virtual ~cGZWinCombo_009CF122();
	virtual cIGZTEditX_009CF122 *get_text_edit_009CF122();
	virtual bool create_text_edit_009CF122();
	virtual bool get_string_address_from_index_009CF122(int32_t index, void **node);
	virtual bool layout(int32_t width, int32_t height);
	virtual bool do_drop_down_009CF122();   // 0x009CF3C8
	virtual bool send_combo_changed_msg_009CF122();
	virtual cIGZWin *AsIGZWin();   // 0x0095BA6F
	virtual cIGZUnknown *GetLineInput_009CF122();   // 0x0092EC14
	virtual cIGZTEditX_009CF122 *GetTextEdit_009CF122();
	virtual void SetFlag(uint32_t flags);
	virtual void SetFlags_009CF122(uint32_t flags);
	virtual void ClearFlag_009CF122(uint32_t flags);
	virtual uint32_t IsFlagSet_009CF122(uint32_t flag);   // 0x00999055
	virtual uint32_t GetFlags_009CF122();   // 0x009D7E63
	virtual void SetFont_009CF122(cIGZUnknown *font);
	virtual bool SetFontColor_009CF122(int32_t index, uint32_t color);
	virtual bool GetFontColor_009CF122(int32_t index, uint32_t *color);
	virtual uint32_t GetFontColor_009CF122(int32_t index);
	virtual bool ClearFontColor_009CF122(int32_t index);
	virtual bool SetHighlightColor_009CF122(uint32_t color);
	virtual bool GetHighlightColor_009CF122(uint32_t *color);
	virtual bool SetHighlightFillAlpha_009CF122(float alpha);
	virtual bool GetHighlightFillAlpha_009CF122(float *alpha);
	virtual bool GetEditable_009CF122();
	virtual bool SetEditable_009CF122(bool editable);
	virtual bool SetDropDownOutlineColor_009CF122(uint32_t color);
	virtual bool GetDropDownOutlineColor_009CF122(uint32_t *color);
	virtual bool RemoveString_009CF122(int32_t index);
	virtual bool vfn_0x64_009CF122(cIGZString *text, int32_t *index);
	virtual void RemoveAllStrings_009CF122();
	virtual bool InsertString_009CF122(cIGZString *text, int32_t index);
	virtual bool SetSelection_009CF122(int32_t index, bool notify);
	virtual bool GetSelection_009CF122(int32_t *index, cIGZString *text);
	virtual int32_t GetSelection_009CF122();
	virtual bool GetStringFromIndex_009CF122(int32_t index, cIGZString *text);
	virtual bool GetIndexFromString_009CF122(int32_t *index, cIGZString *text);
	virtual bool SetComboDownArrow(cIGZUnknown *image, const cRZRect *rect);
	virtual bool GetComboDownArrow_009CF122(cIGZUnknown **image, cRZRect *rect);
	virtual bool SetComboDownColor_009CF122(int32_t value);
	virtual bool GetComboDownColor_009CF122(int32_t *value);
	virtual bool SetBtnGutter_009CF122(int8_t value);
	virtual bool GetBtnGutter_009CF122(int8_t *value);
	virtual bool SetTextGutters_009CF122(int8_t x, int8_t y);
	virtual bool GetTextGutters_009CF122(int8_t *x, int8_t *y);
	virtual bool GetMinMaxInfo(int32_t *info);

protected:
	uint32_t flags;                // +0xDC
	cStrList_009CF122 stringList;           // +0xE0 (the std::list of strings)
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

#pragma code_seg(".text$009CF122")
#pragma optimize("y", off)
bool cGZWinCombo_009CF122::SetComboDownArrow(cIGZUnknown *image, const cRZRect *rect)
{
    if (arrowImage)
    {
        arrowImage->Release();
    }
    arrowImage = image;
    if (image)
    {
        image->AddRef();
    }
    int32_t arrowHeight;
    if (arrowImage)
    {
        if (rect)
        {
            int32_t left = rect->left;
            int32_t imageWidth = rect->right - left;
            imgLeft = left;
            imgTop = rect->top;
            frameW = imageWidth / 4;
            arrowHeight = rect->bottom - rect->top;
        }
        else
        {
            frameW = ((cIGZImgX_009CF122 *)arrowImage)->GetWidth() / 4;
            imgLeft = 0;
            imgTop = 0;
            arrowHeight = ((cIGZImgX_009CF122 *)arrowImage)->GetHeight();
        }
    }
    else
    {
        imgLeft = 0;
        imgTop = 0;
        frameW = 0x10;
        arrowHeight = GetH();
    }
    frameH = arrowHeight;
    // grow the window to the arrow's frame size where it is smaller
    int32_t width = GetW();
    int32_t height = GetH();
    int32_t newWidth = width;
    int32_t newHeight = height;
    if (width < frameW)
    {
        newWidth = frameW;
    }
    if (height < frameH)
    {
        newHeight = frameH;
    }
    SetSize(newWidth, newHeight);
    return true;
}


#pragma optimize("y", on)

#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
