// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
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
// that creates controls through the control manager (RZGetFontService_0079BC10(), 0x913C72)
// and adds them as children. vtables 0xAE0240 (window), 0xAE01E8 (interface).

template <class T> __forceinline void SafeReleaseP_0079BC10(T **pp)
{
	if (*pp)
	{
		(*pp)->Release();
		*pp = 0;
	}
}

class cIGZWinCtl_0079BC10 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};
class cIGZWinBMP_0079BC10 : public cIGZWinCtl_0079BC10 {};
class cIGZWinLineInput_0079BC10 : public cIGZWinCtl_0079BC10
{
public:
	virtual bool SetFont_0079BC10(cIGZFont *font) = 0;   // slot 4
};
class cIGZWinLabel_0079BC10 : public cIGZWinCtl_0079BC10
{
public:
	virtual void S4() = 0; virtual void S5_0079BC10() = 0; virtual void S6_0079BC10() = 0;
	virtual bool SetWinTextFlag_0079BC10(uint32_t flag, bool value) = 0;   // slot 7
	virtual void S8() = 0; virtual void S9_0079BC10() = 0; virtual void S10_0079BC10() = 0;
	virtual void S11_0079BC10() = 0; virtual void S12() = 0; virtual void S13_0079BC10() = 0;
	virtual void S14_0079BC10() = 0; virtual void S15_0079BC10() = 0;
	virtual bool SetBackgroundOpaque_0079BC10(bool value) = 0;   // slot 16
	virtual void S17_0079BC10() = 0;
	virtual bool SetFont_0079BC10(cIGZFont *font) = 0;   // slot 18
	virtual void S19() = 0; virtual void S20() = 0;
	virtual bool SetAlignment_0079BC10(uint32_t alignment) = 0;   // slot 21
};

// the control manager (gzcom's cIGZWinCtrlMgr), under the name of the service getter
class cIGZFontService_0079BC10 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual cIGZFont *SystemFont_0079BC10(int32_t id) = 0;   // slot 5
	virtual void SetSystemFont_0079BC10(int32_t id, cIGZFont *font) = 0;
	virtual cIGZBuffer *SystemBMP_0079BC10(int32_t id) = 0;   // slot 7
	virtual void SetSystemBMP_0079BC10(int32_t id, cIGZBuffer *buffer) = 0;
	virtual cIGZWinBtn *CreateButton5_0079BC10(uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;   // 9
	virtual cIGZWinBtn *CreateButton6_0079BC10(uint32_t style, uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;
	virtual cIGZWinBtn *CreateToggleButton_0079BC10(uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;
	virtual cIGZWinBtn *CreateRadioCheck_0079BC10(uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;
	virtual cIGZWinLabel_0079BC10 *CreateLabel_0079BC10(uint32_t id, cIGZString const &caption) = 0;   // 13
	virtual cIGZWinOptGrp *CreateOptGrp_0079BC10(uint32_t id, cIGZString const &caption, const cRZRect *area) = 0;
	virtual cIGZWinBMP_0079BC10 *CreateWinBMP_0079BC10(uint32_t id, cIGZBuffer *buffer, bool updateSize) = 0;   // 15
	virtual cIGZWinSlider *CreateSlider_0079BC10(uint32_t id, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWinScrollbar *CreateScrollbar_0079BC10(uint32_t id, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWinSpinner *CreateSpinner_0079BC10(uint32_t id, int32_t type, int32_t minValue, int32_t maxValue, int32_t step, int32_t value) = 0;
	virtual cIGZWinLineInput_0079BC10 *CreateLineInput_0079BC10(uint32_t id, bool editable) = 0;   // 19
	virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
	virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
	virtual void S28() = 0; virtual void S29() = 0; virtual void S30_0079BC10() = 0; virtual void S31_0079BC10() = 0;
	virtual uint32_t DefaultColor1_0079BC10(int32_t id) = 0;   // slot 32
};
cIGZFontService_0079BC10 *RZGetFontService_0079BC10();   // 0x00913C72

// objects created here (constructors in other files)
class cIGZUnk_0079BC10 : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cIGZWinEditLike_0079BC10 : public cIGZUnk_0079BC10
{
public:
	virtual void S3(); virtual void S4(); virtual void S5_0079BC10(); virtual void S6_0079BC10(); virtual void S7_0079BC10(); virtual void S8();
	virtual void S9_0079BC10(); virtual void S10_0079BC10(); virtual void S11_0079BC10(); virtual void S12(); virtual void S13_0079BC10(); virtual void S14_0079BC10();
	virtual void S15_0079BC10(); virtual void S16(); virtual void S17_0079BC10(); virtual void S18(); virtual void S19(); virtual void S20();
	virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26();
	virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30_0079BC10(); virtual void S31_0079BC10(); virtual void S32();
	virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37_0079BC10();
	virtual void SetFont_0079BC10(cIGZFont *font);   // slot 38
};
class cClass00000598_0079BC10 : public cGZWin, public cIGZWinEditLike_0079BC10
{
public:
	cClass00000598_0079BC10(uint32_t a);   // 0x009CA883
	uint8_t pad[0x168 - 0xDC];
};

class cIGZWinIface0B_0079BC10 : public cIGZUnk_0079BC10
{
public:
	virtual void S3(); virtual void S4(); virtual void S5_0079BC10(); virtual void S6_0079BC10(); virtual void S7_0079BC10(); virtual void S8();
	virtual void S9_0079BC10(); virtual void S10_0079BC10();
	virtual void SetFont_0079BC10(cIGZFont *font);   // slot 11
};
class cClass0000059B_0079BC10 : public cGZWin, public cIGZWinIface0B_0079BC10
{
public:
	cClass0000059B_0079BC10(uint32_t a);   // 0x009CF772
	uint8_t pad[0x13C - 0xDC];
};

class cIGZObjA_0079BC10 : public cIGZUnknown
{
public:
	virtual void S3(); virtual void S4(); virtual void S5_0079BC10();
	virtual uint32_t Get6_0079BC10(uint32_t a);
	virtual uint32_t Get7_0079BC10(uint32_t a);
};
class cIGZWinIface09_0079BC10 : public cIGZUnk_0079BC10
{
public:
	virtual void S3(); virtual void S4(); virtual void S5_0079BC10(); virtual void S6_0079BC10(); virtual void S7_0079BC10(); virtual void S8();
	virtual void SetFont_0079BC10(cIGZFont *font);   // slot 9
	virtual void S10_0079BC10(); virtual void S11_0079BC10(); virtual void S12(); virtual void S13_0079BC10(); virtual void S14_0079BC10(); virtual void S15_0079BC10();
	virtual void S16(); virtual void S17_0079BC10(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21();
	virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27();
	virtual void S28(); virtual void S29(); virtual void S30_0079BC10(); virtual void S31_0079BC10(); virtual void S32(); virtual void S33();
	virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37_0079BC10(); virtual void S38(); virtual void S39_0079BC10();
	virtual void S40(); virtual void S41_0079BC10(); virtual void S42(); virtual void S43_0079BC10(); virtual void S44_0079BC10(); virtual void S45_0079BC10();
	virtual void S46_0079BC10(); virtual void S47(); virtual void S48();
	virtual void SetX49_0079BC10(uint32_t value);   // slot 49
};
class cClass231A1C58_0079BC10 : public cGZWin, public cIGZWinIface09_0079BC10
{
public:
	cClass231A1C58_0079BC10(uint32_t a);   // 0x009C01AF
	uint8_t pad[0x290 - 0xDC];
	
};

class cClassA_0079BC10 : public cGZWin { public: cClassA_0079BC10(); uint8_t pad[0x260 - 0xD8]; };   // 0x009BA988
class cClassB_0079BC10 : public cGZWin { public: cClassB_0079BC10(); uint8_t pad[0x268 - 0xD8]; };   // 0x009B9DED
class cClassC_0079BC10 : public cGZWin { public: cClassC_0079BC10(); uint8_t pad[0x254 - 0xD8]; };   // 0x009BA033

typedef void (*PanelCallback)(uint32_t command, uint32_t data, void *context);

// (a rectangle with a user-written copy constructor, as the by-value result)
struct cRectRet_0079BC10 : cRZRect
{
	cRectRet_0079BC10() {}
	__forceinline cRectRet_0079BC10(const cRectRet_0079BC10 &o)
	{
		left = o.left;
		top = o.top;
		right = o.right;
		bottom = o.bottom;
	}
};

class cIGZWinPanel_0079BC10 : public cIGZUnknown
{
public:
	virtual bool SetBackBMP_0079BC10(cIGZBuffer *bmp) = 0;   // slot 3
	virtual cIGZWin *AddEdit_0079BC10(const cRZRect *area) = 0;
	virtual cIGZWin *AddBMP_0079BC10(const cRZRect *area, cIGZBuffer *buffer) = 0;
	virtual cIGZWin *AddButton_0079BC10(const cRZRect *area, cIGZString const &caption) = 0;
	virtual cIGZWin *AddWindow59B_0079BC10(const cRZRect *area, uint32_t a) = 0;
	virtual cIGZWin *AddLineInput_0079BC10(const cRZRect *area) = 0;
	virtual cIGZWin *AddSlider_0079BC10(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWin *AddScrollbar_0079BC10(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWin *AddSpinner_0079BC10(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value) = 0;
	virtual cIGZWin *AddLabel_0079BC10(const cRZRect *area, cIGZString const &caption, uint32_t alignment, bool transparent) = 0;
	virtual cIGZWin *AddCaptioned_0079BC10(const cRZRect *area, cIGZObjA_0079BC10 *obj) = 0;
	virtual cIGZWin *AddButtonStyle4_0079BC10(const cRZRect *area, cIGZString const &caption) = 0;
	virtual cIGZWin *AddOptGrp_0079BC10(const cRZRect *area, cIGZString const &caption) = 0;
	virtual cIGZWin *AddA_0079BC10(const cRZRect *area) = 0;
	virtual cIGZWin *AddB_0079BC10(const cRZRect *area) = 0;
	virtual cIGZWin *AddC_0079BC10(const cRZRect *area) = 0;
	virtual cRectRet_0079BC10 GetRect_0079BC10() = 0;
	virtual uint32_t GetStyle_0079BC10() = 0;
	virtual void SetCallback(PanelCallback callback, void *context) = 0;
};

class cGZWinPanel_0079BC10 : public cGZWin, public cIGZWinPanel_0079BC10
{
public:
	cGZWinPanel_0079BC10(uint32_t style);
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
	virtual ~cGZWinPanel_0079BC10();
	virtual bool SetBackBMP_0079BC10(cIGZBuffer *bmp);
	virtual cIGZWin *AddEdit_0079BC10(const cRZRect *area);
	virtual cIGZWin *AddBMP_0079BC10(const cRZRect *area, cIGZBuffer *buffer);
	virtual cIGZWin *AddButton_0079BC10(const cRZRect *area, cIGZString const &caption);
	virtual cIGZWin *AddWindow59B_0079BC10(const cRZRect *area, uint32_t a);
	virtual cIGZWin *AddLineInput_0079BC10(const cRZRect *area);
	virtual cIGZWin *AddSlider_0079BC10(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction);
	virtual cIGZWin *AddScrollbar_0079BC10(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction);
	virtual cIGZWin *AddSpinner_0079BC10(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value);
	virtual cIGZWin *AddLabel_0079BC10(const cRZRect *area, cIGZString const &caption, uint32_t alignment, bool transparent);
	virtual cIGZWin *AddCaptioned_0079BC10(const cRZRect *area, cIGZObjA_0079BC10 *obj);
	virtual cIGZWin *AddButtonStyle4_0079BC10(const cRZRect *area, cIGZString const &caption);
	virtual cIGZWin *AddOptGrp_0079BC10(const cRZRect *area, cIGZString const &caption);
	virtual cIGZWin *AddA_0079BC10(const cRZRect *area);
	virtual cIGZWin *AddB_0079BC10(const cRZRect *area);
	virtual cIGZWin *AddC_0079BC10(const cRZRect *area);
	virtual cRectRet_0079BC10 GetRect_0079BC10();
	virtual uint32_t GetStyle_0079BC10();
	virtual void SetCallback(PanelCallback callback, void *context);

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

extern const cRZRect gPanelRect_0079BC10;   // 0x00B17C34

// (a cRZString constructed by 0x578390 and destroyed inline: the string alone)
struct cStrTmp_0079BC10
{
	cStrTmp_0079BC10();
	~cStrTmp_0079BC10() {}
	void *vptr;
	std::string str;
	uint32_t refCount;
};

#pragma code_seg(".text$0079BC10")
void cGZWinPanel_0079BC10::SetCallback(PanelCallback newCallback, void *newContext)
{
	callback = newCallback;
	context = newContext;
}

#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
