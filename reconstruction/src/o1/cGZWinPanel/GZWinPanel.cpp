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
// that creates controls through the control manager (RZGetFontService(), 0x913C72)
// and adds them as children. vtables 0xAE0240 (window), 0xAE01E8 (interface).

template <class T> __forceinline void SafeReleaseP(T **pp)
{
	if (*pp)
	{
		(*pp)->Release();
		*pp = 0;
	}
}

class cIGZWinCtl : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};
class cIGZWinBMP : public cIGZWinCtl {};
class cIGZWinLineInput : public cIGZWinCtl
{
public:
	virtual bool SetFont(cIGZFont *font) = 0;   // slot 4
};
class cIGZWinLabel : public cIGZWinCtl
{
public:
	virtual void S4() = 0; virtual void S5() = 0; virtual void S6() = 0;
	virtual bool SetWinTextFlag(uint32_t flag, bool value) = 0;   // slot 7
	virtual void S8() = 0; virtual void S9() = 0; virtual void S10() = 0;
	virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0;
	virtual void S14() = 0; virtual void S15() = 0;
	virtual bool SetBackgroundOpaque(bool value) = 0;   // slot 16
	virtual void S17() = 0;
	virtual bool SetFont(cIGZFont *font) = 0;   // slot 18
	virtual void S19() = 0; virtual void S20() = 0;
	virtual bool SetAlignment(uint32_t alignment) = 0;   // slot 21
};

// the control manager (gzcom's cIGZWinCtrlMgr), under the name of the service getter
class cIGZFontService : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual cIGZFont *SystemFont(int32_t id) = 0;   // slot 5
	virtual void SetSystemFont(int32_t id, cIGZFont *font) = 0;
	virtual cIGZBuffer *SystemBMP(int32_t id) = 0;   // slot 7
	virtual void SetSystemBMP(int32_t id, cIGZBuffer *buffer) = 0;
	virtual cIGZWinBtn *CreateButton5(uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;   // 9
	virtual cIGZWinBtn *CreateButton6(uint32_t style, uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;
	virtual cIGZWinBtn *CreateToggleButton(uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;
	virtual cIGZWinBtn *CreateRadioCheck(uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;
	virtual cIGZWinLabel *CreateLabel(uint32_t id, cIGZString const &caption) = 0;   // 13
	virtual cIGZWinOptGrp *CreateOptGrp(uint32_t id, cIGZString const &caption, const cRZRect *area) = 0;
	virtual cIGZWinBMP *CreateWinBMP(uint32_t id, cIGZBuffer *buffer, bool updateSize) = 0;   // 15
	virtual cIGZWinSlider *CreateSlider(uint32_t id, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWinScrollbar *CreateScrollbar(uint32_t id, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWinSpinner *CreateSpinner(uint32_t id, int32_t type, int32_t minValue, int32_t maxValue, int32_t step, int32_t value) = 0;
	virtual cIGZWinLineInput *CreateLineInput(uint32_t id, bool editable) = 0;   // 19
	virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
	virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
	virtual void S28() = 0; virtual void S29() = 0; virtual void S30() = 0; virtual void S31() = 0;
	virtual uint32_t DefaultColor1(int32_t id) = 0;   // slot 32
};
cIGZFontService *RZGetFontService();   // 0x00913C72

// objects created here (constructors in other files)
class cIGZUnk : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cIGZWinEditLike : public cIGZUnk
{
public:
	virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8();
	virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14();
	virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20();
	virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26();
	virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32();
	virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37();
	virtual void SetFont(cIGZFont *font);   // slot 38
};
class cClass00000598 : public cGZWin, public cIGZWinEditLike
{
public:
	cClass00000598(uint32_t a);   // 0x009CA883
	uint8_t pad[0x168 - 0xDC];
};

class cIGZWinIface0B : public cIGZUnk
{
public:
	virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8();
	virtual void S9(); virtual void S10();
	virtual void SetFont(cIGZFont *font);   // slot 11
};
class cClass0000059B : public cGZWin, public cIGZWinIface0B
{
public:
	cClass0000059B(uint32_t a);   // 0x009CF772
	uint8_t pad[0x13C - 0xDC];
};

class cIGZObjA : public cIGZUnknown
{
public:
	virtual void S3(); virtual void S4(); virtual void S5();
	virtual uint32_t Get6(uint32_t a);
	virtual uint32_t Get7(uint32_t a);
};
class cIGZWinIface09 : public cIGZUnk
{
public:
	virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8();
	virtual void SetFont(cIGZFont *font);   // slot 9
	virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15();
	virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21();
	virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27();
	virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33();
	virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39();
	virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44(); virtual void S45();
	virtual void S46(); virtual void S47(); virtual void S48();
	virtual void SetX49(uint32_t value);   // slot 49
};
class cClass231A1C58 : public cGZWin, public cIGZWinIface09
{
public:
	cClass231A1C58(uint32_t a);   // 0x009C01AF
	uint8_t pad[0x290 - 0xDC];
	
};

class cClassA : public cGZWin { public: cClassA(); uint8_t pad[0x260 - 0xD8]; };   // 0x009BA988
class cClassB : public cGZWin { public: cClassB(); uint8_t pad[0x268 - 0xD8]; };   // 0x009B9DED
class cClassC : public cGZWin { public: cClassC(); uint8_t pad[0x254 - 0xD8]; };   // 0x009BA033

typedef void (*PanelCallback)(uint32_t command, uint32_t data, void *context);

// (a rectangle with a user-written copy constructor, as the by-value result)
struct cRectRet : cRZRect
{
	cRectRet() {}
	__forceinline cRectRet(const cRectRet &o)
	{
		left = o.left;
		top = o.top;
		right = o.right;
		bottom = o.bottom;
	}
};

class cIGZWinPanel : public cIGZUnknown
{
public:
	virtual bool SetBackBMP(cIGZBuffer *bmp) = 0;   // slot 3
	virtual cIGZWin *AddEdit(const cRZRect *area) = 0;
	virtual cIGZWin *AddBMP(const cRZRect *area, cIGZBuffer *buffer) = 0;
	virtual cIGZWin *AddButton(const cRZRect *area, cIGZString const &caption) = 0;
	virtual cIGZWin *AddWindow59B(const cRZRect *area, uint32_t a) = 0;
	virtual cIGZWin *AddLineInput(const cRZRect *area) = 0;
	virtual cIGZWin *AddSlider(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWin *AddScrollbar(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWin *AddSpinner(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value) = 0;
	virtual cIGZWin *AddLabel(const cRZRect *area, cIGZString const &caption, uint32_t alignment, bool transparent) = 0;
	virtual cIGZWin *AddCaptioned(const cRZRect *area, cIGZObjA *obj) = 0;
	virtual cIGZWin *AddButtonStyle4(const cRZRect *area, cIGZString const &caption) = 0;
	virtual cIGZWin *AddOptGrp(const cRZRect *area, cIGZString const &caption) = 0;
	virtual cIGZWin *AddA(const cRZRect *area) = 0;
	virtual cIGZWin *AddB(const cRZRect *area) = 0;
	virtual cIGZWin *AddC(const cRZRect *area) = 0;
	virtual cRectRet GetRect() = 0;
	virtual uint32_t GetStyle() = 0;
	virtual void SetCallback(PanelCallback callback, void *context) = 0;
};

class cGZWinPanel : public cGZWin, public cIGZWinPanel
{
public:
	cGZWinPanel(uint32_t style);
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
	virtual ~cGZWinPanel();
	virtual bool SetBackBMP(cIGZBuffer *bmp);
	virtual cIGZWin *AddEdit(const cRZRect *area);
	virtual cIGZWin *AddBMP(const cRZRect *area, cIGZBuffer *buffer);
	virtual cIGZWin *AddButton(const cRZRect *area, cIGZString const &caption);
	virtual cIGZWin *AddWindow59B(const cRZRect *area, uint32_t a);
	virtual cIGZWin *AddLineInput(const cRZRect *area);
	virtual cIGZWin *AddSlider(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction);
	virtual cIGZWin *AddScrollbar(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction);
	virtual cIGZWin *AddSpinner(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value);
	virtual cIGZWin *AddLabel(const cRZRect *area, cIGZString const &caption, uint32_t alignment, bool transparent);
	virtual cIGZWin *AddCaptioned(const cRZRect *area, cIGZObjA *obj);
	virtual cIGZWin *AddButtonStyle4(const cRZRect *area, cIGZString const &caption);
	virtual cIGZWin *AddOptGrp(const cRZRect *area, cIGZString const &caption);
	virtual cIGZWin *AddA(const cRZRect *area);
	virtual cIGZWin *AddB(const cRZRect *area);
	virtual cIGZWin *AddC(const cRZRect *area);
	virtual cRectRet GetRect();
	virtual uint32_t GetStyle();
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

extern const cRZRect gPanelRect;   // 0x00B17C34

// (a cRZString constructed by 0x578390 and destroyed inline: the string alone)
struct cStrTmp
{
	cStrTmp();
	~cStrTmp() {}
	void *vptr;
	std::string str;
	uint32_t refCount;
};

#pragma code_seg(".text$009C218F")
bool cGZWinPanel::QueryInterface(uint32_t iid, void **outPtr)
{
	bool found = (iid == 0x20FEDAA6 || iid == 1);
	if (found)
	{
		*outPtr = static_cast<cIGZWinPanel *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009C21C5")
bool cGZWinPanel::Init()
{
	if (!IsInitialized())
	{
		cIGZFontService *mgr = RZGetFontService();
		if (mgr)
		{
			if (style == 0)
			{
				if (!bmp)
				{
					bmp = mgr->SystemBMP(0xC8963ED3);
					if (bmp)
						bmp->AddRef();
					PrivateBuffer(true);
				}
				rect = gPanelRect;
			}
			if (!bmp && style != 2)
				return false;
			if (!font1)
			{
				font1 = mgr->SystemFont(0x68963C4C);
				if (font1)
					font1->AddRef();
			}
			if (!font2)
			{
				font2 = mgr->SystemFont(0x28963C70);
				if (font2)
					font2->AddRef();
			}
			return cGZWin::Init();
		}
	}
	return true;
}

#pragma code_seg(".text$009C229F")
bool cGZWinPanel::Shutdown()
{
	SetFlag(1, false);
	if (style == 0)
		PrivateBuffer(false);
	SafeReleaseP(&bmp);
	SafeReleaseP(&font1);
	SafeReleaseP(&font2);
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009C23FD")
bool cGZWinPanel::SetBackBMP(cIGZBuffer *newBmp)
{
	if (bmp)
	{
		bmp->Release();
		bmp = 0;
	}
	bmp = newBmp;
	newBmp->AddRef();
	return true;
}

#pragma code_seg(".text$009C2422")
cIGZWin *cGZWinPanel::AddEdit(const cRZRect *area)
{
	cClass00000598 *p = new cClass00000598(0);
	p->SetID((uint32_t)p);
	p->SetArea(area->left, area->top, area->right, area->bottom);
	p->SetFont(font1);
	p->SetFillColor(RZGetFontService()->DefaultColor1(0x68963F6F));
	ChildAdd(p);
	return p;
}

#pragma code_seg(".text$009C24AA")
cIGZWin *cGZWinPanel::AddBMP(const cRZRect *area, cIGZBuffer *buffer)
{
	cIGZWinBMP *bmpCtl = RZGetFontService()->CreateWinBMP(0, buffer, false);
	if (!bmpCtl)
		return 0;
	cIGZWin *w = bmpCtl->AsIGZWin();
	w->SetID((uint32_t)bmpCtl);
	w->SetArea(area->left, area->top, area->right, area->bottom);
	if (!ChildAdd(w))
	{
		winMgr->DestroyWindow(w);
		return 0;
	}
	return w;
}

#pragma code_seg(".text$009C2594")
cIGZWin *cGZWinPanel::AddWindow59B(const cRZRect *area, uint32_t a)
{
	cClass0000059B *p = new cClass0000059B(a);
	p->SetID((uint32_t)p);
	p->SetFont(font1);
	p->SetArea(area->left, area->top, area->right, area->bottom);
	p->SetFillColor(RZGetFontService()->DefaultColor1(0x68963F6F));
	ChildAdd(p);
	return p;
}

#pragma code_seg(".text$009C261E")
cIGZWin *cGZWinPanel::AddLineInput(const cRZRect *area)
{
	cIGZWinLineInput *input = RZGetFontService()->CreateLineInput(0, true);
	if (!input)
		return 0;
	cIGZWin *w = input->AsIGZWin();
	input->SetFont(font1);
	w->SetFillColor(RZGetFontService()->DefaultColor1(0x68963F6F));
	w->SetID((uint32_t)input);
	w->SetArea(area->left, area->top, area->right, area->bottom);
	if (!ChildAdd(w))
	{
		winMgr->DestroyWindow(w);
		return 0;
	}
	return w;
}

#pragma code_seg(".text$009C26B9")
cIGZWin *cGZWinPanel::AddSlider(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction)
{
	cIGZWinSlider *slider = RZGetFontService()->CreateSlider(0, direction, minValue, maxValue, value);
	if (!slider)
		return 0;
	cIGZWin *w = slider->AsIGZWin();
	w->SetArea(area->left, area->top, area->right, area->bottom);
	w->SetID((uint32_t)w);
	if (!ChildAdd(w))
	{
		winMgr->DestroyWindow(w);
		return 0;
	}
	return w;
}

#pragma code_seg(".text$009C2732")
cIGZWin *cGZWinPanel::AddScrollbar(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction)
{
	cIGZWinScrollbar *bar = RZGetFontService()->CreateScrollbar(0, direction, minValue, maxValue, value);
	if (!bar)
		return 0;
	cIGZWin *w = bar->AsIGZWin();
	w->SetArea(area->left, area->top, area->right, area->bottom);
	w->SetID((uint32_t)bar);
	if (!ChildAdd(w))
	{
		winMgr->DestroyWindow(w);
		return 0;
	}
	return w;
}

#pragma code_seg(".text$009C27AF")
cIGZWin *cGZWinPanel::AddSpinner(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value)
{
	cIGZWinSpinner *spinner = RZGetFontService()->CreateSpinner(0, 2, minValue, maxValue, 1, value);
	cIGZWin *w = spinner->AsIGZWin();
	w->SetArea(area->left, area->top, area->right, area->bottom);
	w->SetID((uint32_t)spinner);
	ChildAdd(w);
	return w;
}

#pragma code_seg(".text$009C2815")
cIGZWin *cGZWinPanel::AddLabel(const cRZRect *area, cIGZString const &caption, uint32_t alignment, bool transparent)
{
	cIGZFontService *mgr = RZGetFontService();
	if (mgr)
	{
		cIGZWinLabel *label = mgr->CreateLabel(0, caption);
		if (label)
		{
			cIGZWin *w = label->AsIGZWin();
			w->SetArea(area->left, area->top, area->right, area->bottom);
			label->SetFont(font1);
			label->SetAlignment(alignment);
			label->SetWinTextFlag(1, true);
			label->SetBackgroundOpaque(!transparent);
			w->SetFillColor(mgr->DefaultColor1(0x68963F6F));
			if (ChildAdd(w))
			{
				w->SetFlag(0x800, true);
				ChildToBack(w);
				w->SetFlag(0x800, false);
				return w;
			}
			winMgr->DestroyWindow(w);
		}
	}
	return 0;
}

#pragma code_seg(".text$009C29C0")
cIGZWin *cGZWinPanel::AddButtonStyle4(const cRZRect *area, cIGZString const &caption)
{
	cIGZFontService *mgr = RZGetFontService();
	if (mgr)
	{
		cIGZWinBtn *btn = mgr->CreateButton6(4, 0, caption, 0, 0, 0);
		if (btn)
		{
			cIGZWin *w = btn->AsIGZWin();
			w->SetArea(area->left, area->top, area->right, area->bottom);
			if (ChildAdd(w))
				return w;
			winMgr->DestroyWindow(w);
		}
	}
	return 0;
}

#pragma code_seg(".text$009C2A2D")
cIGZWin *cGZWinPanel::AddOptGrp(const cRZRect *area, cIGZString const &caption)
{
	cIGZFontService *mgr = RZGetFontService();
	if (mgr)
	{
		cIGZWinOptGrp *grp = mgr->CreateOptGrp(0, caption, area);
		if (grp)
		{
			cIGZWin *w = grp->AsIGZWin();
			w->SetArea(area->left, area->top, area->right, area->bottom);
			if (ChildAdd(w))
				return w;
			winMgr->DestroyWindow(w);
		}
	}
	return 0;
}

#pragma code_seg(".text$009C2A97")
cIGZWin *cGZWinPanel::AddA(const cRZRect *area)
{
	cClassA *p = new cClassA;
	p->SetArea(area->left, area->top, area->right, area->bottom);
	ChildAdd(p);
	return p;
}

#pragma code_seg(".text$009C2AE3")
cIGZWin *cGZWinPanel::AddB(const cRZRect *area)
{
	cClassB *p = new cClassB;
	p->SetArea(area->left, area->top, area->right, area->bottom);
	ChildAdd(p);
	return p;
}

#pragma code_seg(".text$009C2B2F")
cIGZWin *cGZWinPanel::AddC(const cRZRect *area)
{
	cClassC *p = new cClassC;
	p->SetArea(area->left, area->top, area->right, area->bottom);
	ChildAdd(p);
	return p;
}

#pragma code_seg(".text$006AAC50")
uint32_t cGZWinPanel::GetStyle()
{
	return style;
}

#pragma code_seg(".text$009C2B7B")
cGZWinPanel::~cGZWinPanel()
{
	cGZWinPanel::Shutdown();
}

#pragma code_seg(".text$009C2CEC")
cGZWinPanel::cGZWinPanel(uint32_t newStyle)
	: font1(0), font2(0), flagE4(false), bmp(0), flagEC(false), callback(0), context(0), style(newStyle)
{
}

#pragma code_seg(".text$009C2D64")
bool cGZWinPanel::GZOnCommand(uint32_t command, uint32_t data)
{
	cStrTmp unused;
	if (command != 0x287259F6)
	{
		if (callback)
			callback(command, data, context);
	}
	else
	{
		cIGZWin *win = (cIGZWin *)data;
		if (ChildExists(win))
		{
			if (win->GetID())
			{
				if (callback)
					callback(0x287259F6, data, context);
			}
			else
				winMgr->GZWinMsgPost(0xF, (uint32_t)this, 0);
		}
	}
	return false;
}
#pragma code_seg()
