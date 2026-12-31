// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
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
#include "cIGZWinSlider.h"
#include "cIGZFont.h"
#include "cIGZWinBtn.h"
#include "cIGZWinOptGrp.h"
#include "cIGZWinScrollbar.h"
#include "cIGZWinSpinner.h"

// ---- a panel window (name inferred): a cGZWin (+0) with an interface at +0xD8
// that creates controls through the control manager (RZGetFontService_009C2900(), 0x913C72)
// and adds them as children. vtables 0xAE0240 (window), 0xAE01E8 (interface).

template <class T> __forceinline void SafeReleaseP_009C2900(T **pp)
{
	if (*pp)
	{
		(*pp)->Release();
		*pp = 0;
	}
}

class cIGZWinCtl_009C2900 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};
class cIGZWinBMP_009C2900 : public cIGZWinCtl_009C2900 {};
class cIGZWinLineInput_009C2900 : public cIGZWinCtl_009C2900
{
public:
	virtual bool SetFont(cIGZFont *font) = 0;   // slot 4
};
class cIGZWinLabel_009C2900 : public cIGZWinCtl_009C2900
{
public:
	virtual void S4() = 0; virtual void S5_009C2900() = 0; virtual void S6_009C2900() = 0;
	virtual bool SetWinTextFlag_009C2900(uint32_t flag, bool value) = 0;   // slot 7
	virtual void S8() = 0; virtual void S9_009C2900() = 0; virtual void S10_009C2900() = 0;
	virtual void S11_009C2900() = 0; virtual void S12() = 0; virtual void S13_009C2900() = 0;
	virtual void S14_009C2900() = 0; virtual void S15_009C2900() = 0;
	virtual bool SetBackgroundOpaque_009C2900(bool value) = 0;   // slot 16
	virtual void S17_009C2900() = 0;
	virtual bool SetFont(cIGZFont *font) = 0;   // slot 18
	virtual void S19() = 0; virtual void S20() = 0;
	virtual bool SetAlignment_009C2900(uint32_t alignment) = 0;   // slot 21
};

// the control manager (gzcom's cIGZWinCtrlMgr), under the name of the service getter
class cIGZFontService_009C2900 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual cIGZFont *SystemFont_009C2900(int32_t id) = 0;   // slot 5
	virtual void SetSystemFont_009C2900(int32_t id, cIGZFont *font) = 0;
	virtual cIGZBuffer *SystemBMP_009C2900(int32_t id) = 0;   // slot 7
	virtual void SetSystemBMP_009C2900(int32_t id, cIGZBuffer *buffer) = 0;
	virtual cIGZWinBtn *CreateButton5_009C2900(uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;   // 9
	virtual cIGZWinBtn *CreateButton6_009C2900(uint32_t style, uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;
	virtual cIGZWinBtn *CreateToggleButton_009C2900(uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;
	virtual cIGZWinBtn *CreateRadioCheck_009C2900(uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;
	virtual cIGZWinLabel_009C2900 *CreateLabel_009C2900(uint32_t id, cIGZString const &caption) = 0;   // 13
	virtual cIGZWinOptGrp *CreateOptGrp_009C2900(uint32_t id, cIGZString const &caption, const cRZRect *area) = 0;
	virtual cIGZWinBMP_009C2900 *CreateWinBMP_009C2900(uint32_t id, cIGZBuffer *buffer, bool updateSize) = 0;   // 15
	virtual cIGZWinSlider *CreateSlider_009C2900(uint32_t id, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWinScrollbar *CreateScrollbar_009C2900(uint32_t id, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWinSpinner *CreateSpinner_009C2900(uint32_t id, int32_t type, int32_t minValue, int32_t maxValue, int32_t step, int32_t value) = 0;
	virtual cIGZWinLineInput_009C2900 *CreateLineInput_009C2900(uint32_t id, bool editable) = 0;   // 19
	virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
	virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
	virtual void S28() = 0; virtual void S29() = 0; virtual void S30_009C2900() = 0; virtual void S31_009C2900() = 0;
	virtual uint32_t DefaultColor1(int32_t id) = 0;   // slot 32
};
cIGZFontService_009C2900 *RZGetFontService_009C2900();   // 0x00913C72

// objects created here (constructors in other files)
class cIGZUnk_009C2900 : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cIGZWinEditLike_009C2900 : public cIGZUnk_009C2900
{
public:
	virtual void S3(); virtual void S4(); virtual void S5_009C2900(); virtual void S6_009C2900(); virtual void S7_009C2900(); virtual void S8();
	virtual void S9_009C2900(); virtual void S10_009C2900(); virtual void S11_009C2900(); virtual void S12(); virtual void S13_009C2900(); virtual void S14_009C2900();
	virtual void S15_009C2900(); virtual void S16(); virtual void S17_009C2900(); virtual void S18(); virtual void S19(); virtual void S20();
	virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26();
	virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30_009C2900(); virtual void S31_009C2900(); virtual void S32();
	virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37_009C2900();
	virtual void SetFont(cIGZFont *font);   // slot 38
};
class cClass00000598_009C2900 : public cGZWin, public cIGZWinEditLike_009C2900
{
public:
	cClass00000598_009C2900(uint32_t a);   // 0x009CA883
	uint8_t pad[0x168 - 0xDC];
};

class cIGZWinIface0B_009C2900 : public cIGZUnk_009C2900
{
public:
	virtual void S3(); virtual void S4(); virtual void S5_009C2900(); virtual void S6_009C2900(); virtual void S7_009C2900(); virtual void S8();
	virtual void S9_009C2900(); virtual void S10_009C2900();
	virtual void SetFont(cIGZFont *font);   // slot 11
};
class cClass0000059B_009C2900 : public cGZWin, public cIGZWinIface0B_009C2900
{
public:
	cClass0000059B_009C2900(uint32_t a);   // 0x009CF772
	uint8_t pad[0x13C - 0xDC];
};

class cIGZWinIface09_009C2900 : public cIGZUnk_009C2900
{
public:
	virtual void S3(); virtual void S4(); virtual void S5_009C2900(); virtual void S6_009C2900(); virtual void S7_009C2900(); virtual void S8();
	virtual void SetFont(cIGZFont *font);   // slot 9
	virtual void S10_009C2900(); virtual void S11_009C2900(); virtual void S12(); virtual void S13_009C2900(); virtual void S14_009C2900(); virtual void S15_009C2900();
	virtual void S16(); virtual void S17_009C2900(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21();
	virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27();
	virtual void S28(); virtual void S29(); virtual void S30_009C2900(); virtual void S31_009C2900(); virtual void S32(); virtual void S33();
	virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37_009C2900(); virtual void S38(); virtual void S39_009C2900();
	virtual void S40(); virtual void S41_009C2900(); virtual void S42(); virtual void S43_009C2900(); virtual void S44_009C2900(); virtual void S45_009C2900();
	virtual void S46_009C2900(); virtual void S47(); virtual void S48();
	virtual bool SetText(const char *text, uint32_t length, bool notify);   // slot 49
};
class cClass231A1C58_009C2900 : public cGZWin, public cIGZWinIface09_009C2900
{
public:
	cClass231A1C58_009C2900(uint32_t a);   // 0x009C01AF
	uint8_t pad[0x290 - 0xDC];
	
};

class cClassA_009C2900 : public cGZWin { public: cClassA_009C2900(); uint8_t pad[0x260 - 0xD8]; };   // 0x009BA988
class cClassB_009C2900 : public cGZWin { public: cClassB_009C2900(); uint8_t pad[0x268 - 0xD8]; };   // 0x009B9DED
class cClassC_009C2900 : public cGZWin { public: cClassC_009C2900(); uint8_t pad[0x254 - 0xD8]; };   // 0x009BA033

typedef void (*PanelCallback)(uint32_t command, uint32_t data, void *context);

// (a rectangle with a user-written copy constructor, as the by-value result)
struct cRectRet_009C2900 : cRZRect
{
	cRectRet_009C2900() {}
	__forceinline cRectRet_009C2900(const cRectRet_009C2900 &o)
	{
		left = o.left;
		top = o.top;
		right = o.right;
		bottom = o.bottom;
	}
};

class cIGZWinPanel_009C2900 : public cIGZUnknown
{
public:
	virtual bool SetBackBMP_009C2900(cIGZBuffer *bmp) = 0;   // slot 3
	virtual cIGZWin *AddEdit_009C2900(const cRZRect *area) = 0;
	virtual cIGZWin *AddBMP_009C2900(const cRZRect *area, cIGZBuffer *buffer) = 0;
	virtual cIGZWin *AddButton_009C2900(const cRZRect *area, cIGZString const &caption) = 0;
	virtual cIGZWin *AddWindow59B_009C2900(const cRZRect *area, uint32_t a) = 0;
	virtual cIGZWin *AddLineInput_009C2900(const cRZRect *area) = 0;
	virtual cIGZWin *AddSlider_009C2900(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWin *AddScrollbar_009C2900(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWin *AddSpinner_009C2900(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value) = 0;
	virtual cIGZWin *AddLabel_009C2900(const cRZRect *area, cIGZString const &caption, uint32_t alignment, bool transparent) = 0;
	virtual cIGZWin *AddCaptioned(const cRZRect *area, const cIGZString &caption) = 0;
	virtual cIGZWin *AddButtonStyle4_009C2900(const cRZRect *area, cIGZString const &caption) = 0;
	virtual cIGZWin *AddOptGrp_009C2900(const cRZRect *area, cIGZString const &caption) = 0;
	virtual cIGZWin *AddA_009C2900(const cRZRect *area) = 0;
	virtual cIGZWin *AddB_009C2900(const cRZRect *area) = 0;
	virtual cIGZWin *AddC_009C2900(const cRZRect *area) = 0;
	virtual cRectRet_009C2900 GetRect_009C2900() = 0;
	virtual uint32_t GetStyle_009C2900() = 0;
	virtual void SetCallback_009C2900(PanelCallback callback, void *context) = 0;
};

class cGZWinPanel_009C2900 : public cGZWin, public cIGZWinPanel_009C2900
{
public:
	cGZWinPanel_009C2900(uint32_t style);
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool GZPaint();
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnCommand(uint32_t command, uint32_t data);
	virtual ~cGZWinPanel_009C2900();
	virtual bool SetBackBMP_009C2900(cIGZBuffer *bmp);
	virtual cIGZWin *AddEdit_009C2900(const cRZRect *area);
	virtual cIGZWin *AddBMP_009C2900(const cRZRect *area, cIGZBuffer *buffer);
	virtual cIGZWin *AddButton_009C2900(const cRZRect *area, cIGZString const &caption);
	virtual cIGZWin *AddWindow59B_009C2900(const cRZRect *area, uint32_t a);
	virtual cIGZWin *AddLineInput_009C2900(const cRZRect *area);
	virtual cIGZWin *AddSlider_009C2900(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction);
	virtual cIGZWin *AddScrollbar_009C2900(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction);
	virtual cIGZWin *AddSpinner_009C2900(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value);
	virtual cIGZWin *AddLabel_009C2900(const cRZRect *area, cIGZString const &caption, uint32_t alignment, bool transparent);
	virtual cIGZWin *AddCaptioned(const cRZRect *area, const cIGZString &caption);
	virtual cIGZWin *AddButtonStyle4_009C2900(const cRZRect *area, cIGZString const &caption);
	virtual cIGZWin *AddOptGrp_009C2900(const cRZRect *area, cIGZString const &caption);
	virtual cIGZWin *AddA_009C2900(const cRZRect *area);
	virtual cIGZWin *AddB_009C2900(const cRZRect *area);
	virtual cIGZWin *AddC_009C2900(const cRZRect *area);
	virtual cRectRet_009C2900 GetRect_009C2900();
	virtual uint32_t GetStyle_009C2900();
	virtual void SetCallback_009C2900(PanelCallback callback, void *context);

protected:
	cIGZFont *font1;       // +0xDC
	cIGZFont *font2;       // +0xE0
	bool flagE4;
	cIGZBuffer *bmp;       // +0xE8
	bool flagEC;
	cRZRect rect;          // +0xF0
	PanelCallback callback;   // +0x100
	void *context;         // +0x104
	uint32_t style;        // +0x108
};

extern const cRZRect gPanelRect_009C2900;   // 0x00B17C34

// (a cRZString constructed by 0x578390 and destroyed inline: the string alone)
struct cStrTmp_009C2900
{
	cStrTmp_009C2900();
	~cStrTmp_009C2900() {}
	void *vptr;
	std::string str;
	uint32_t refCount;
};

#pragma code_seg(".text$009C2900")
cIGZWin *cGZWinPanel_009C2900::AddCaptioned(const cRZRect *area, const cIGZString &caption)
{
	cIGZFontService_009C2900 *mgr = RZGetFontService_009C2900();
	cClass231A1C58_009C2900 *p = new cClass231A1C58_009C2900(0x11FF);
	p->SetArea(area->left, area->top, area->right, area->bottom);
	p->SetCaption(caption);
	p->SetFont(font1);
	if (mgr)
		p->SetFillColor(mgr->DefaultColor1(0x68963F6F));
	p->SetText(caption.Data(), caption.Strlen(), false);
	ChildAdd(p);
	return p;
}


#pragma code_seg()
// submitted: e4-a; model claude-fable-5-2
// improves: 009C2900
// submitted: noratheexplora
