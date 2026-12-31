// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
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

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

// ---- f147: tab-strip window (iface at +0, cGZWin at +4; ctor 0x9D774A)
class cIGZSizedT : public cIGZUnknown
{
public:
	virtual void T3() = 0; virtual void T4() = 0; virtual void T5() = 0;
	virtual void T6() = 0; virtual void T7() = 0; virtual void T8() = 0;
	virtual uint32_t GetWidth() = 0;    // slot 9
	virtual uint32_t GetHeight() = 0;   // slot 10
};
class cISelT : public Fill<0x94 / 4>
{
public:
	virtual int m94(int a, int b) = 0;
	virtual void s98() = 0; virtual void s9c() = 0; virtual void sa0() = 0; virtual void sa4() = 0; virtual void sa8() = 0;
	virtual void sac() = 0; virtual void sb0() = 0; virtual void sb4() = 0; virtual void sb8() = 0; virtual void sbc() = 0;
	virtual int mC0(const char *a, unsigned b) = 0;
	virtual void sc4() = 0; virtual void sc8() = 0; virtual void scc() = 0;
	virtual void mD0(void *buf, cRZRect *r, const char *data, unsigned len, int a, uint32_t b, uint32_t c, int d) = 0;
};
class cObjMeasT : public cIGZUnknown { public: virtual void M3() = 0; virtual void M4() = 0; virtual const char *M5() = 0; virtual unsigned M6() = 0; virtual unsigned M7() = 0; };
class cIGZSvc673960T : public Fill<0x24 / 4> { public: virtual cISelT *m24(unsigned a, unsigned b, unsigned c, unsigned d, unsigned e) = 0; };
class cIGZNameLookupT : public Fill<0x14 / 4>
{
public:
	virtual cIGZSizedT *m14(unsigned id) = 0;
	virtual void m18() = 0;
	virtual cIGZSizedT *m1c(unsigned id) = 0;
};

cIGZNameLookupT *GetNameTable();   // 0x00913C72

struct cTabEntryP
{
	cRZString text;     // +0
	int32_t a14;
	int32_t a18;
	int32_t a1C;
	int32_t a20;
	int32_t id;         // +0x24
};

struct cEntryListT { void PushBackT(const cTabEntryP &e); void DtorT(); };   // 0x9D7712 is the list dtor
struct cAccListT { void DtorT(); };   // 0x96EDBC (list<cAccelItem*> base dtor)   // list<entry>::push_back, 0x009D7BFF (shared with other lists)
class cTabsP;
class cTabsW : public cGZWin
{
public:
	bool Init_009D6E93();                          // 0x009D6E93
	bool GZPaint_009D72DD();                          // 0x009D72DD
	bool GZOnMouseDownL_009D6F24(int32_t x, int32_t y, uint32_t flags);   // 0x009D6F24
	cIGZSizedT *objImg;                    // +0xD8
	uint32_t halfW;                        // +0xDC
	uint32_t height;                       // +0xE0
	std::list<cTabEntryP> entries;         // +0xE4
	uint32_t gap;                          // +0xE8
	cISelT *objSel;                   // +0xEC
	int32_t selIndex;                      // +0xF0
	int32_t tabCount;                      // +0xF4
};

class cTabsP : public cIGZUnknown, public cTabsW
{
public:
	bool QIP(uint32_t iid, void **out);    // 0x009D6BDF
	void SetImage(cIGZSizedT *obj);        // 0x009D6C36
	void DrawTab(cTabEntryP *e, bool sel, bool first, bool last);   // 0x009D6F8A
	bool FitsP(cObjMeasT *obj);            // 0x009D736D
	bool DistributeP();                    // 0x009D73F8
	bool AddTabP(cIGZString *text, int32_t id);   // 0x009D7C19
	cTabsP *DelDtorP(uint32_t flags);      // 0x009D7B87
	int32_t TotalWidthP();                 // 0x009D71E4 (integrated as cTabsF31)
};

#pragma code_seg(".text$009D6BDF")
bool cTabsP::QIP(uint32_t iid, void **out)
{
	if (iid != 0xA13351A3)
		return cGZWin::QueryInterface(iid, out);
	*out = this;
	((cIGZUnknown *)this)->AddRef();
	return true;
}

#pragma code_seg(".text$009D6C36")
void cTabsP::SetImage(cIGZSizedT *obj)
{
	if (obj != objImg)
	{
		if (obj)
			obj->AddRef();
		if (objImg)
			objImg->Release();
		objImg = obj;
		if (obj)
		{
			halfW = obj->GetWidth() >> 1;
			height = objImg->GetHeight();
		}
		else
		{
			halfW = 0;
			height = 0;
		}
	}
}

#pragma code_seg(".text$009D6E93")
bool cTabsW::Init_009D6E93()
{
	cGZWin::Init();
	if (!objSel)
	{
		cRZSysServPtrGame<cIGZSvc673960T, 0x00673960, 0x20673960> svc;
		objSel = ((cIGZSvc673960T *)svc)->m24(9, 0xF, 0, 0, 1);
	}
	if (!objImg)
	{
		objImg = GetNameTable()->m1c(0xE8963EDF);
		if (objImg)
		{
			objImg->AddRef();
			halfW = objImg->GetWidth() >> 1;
			height = objImg->GetHeight();
		}
	}
	return true;
}

#pragma code_seg(".text$009D72DD")
bool cTabsW::GZPaint_009D72DD()
{
	std::list<cTabEntryP>::iterator it = entries.begin();
	int32_t count = tabCount;
	int32_t i = 0;
	cTabEntryP *selected = 0;
	for (; it != entries.end(); ++it, i++)
	{
		if (i != selIndex)
			((cTabsP *)((char *)this - 4))->DrawTab(&*it, false, i == 0, i == count - 1);
		else
			selected = &*it;
	}
	if (selected)
		((cTabsP *)((char *)this - 4))->DrawTab(selected, true, selIndex == 0, selIndex == count - 1);
	return true;
}

#pragma code_seg(".text$009D6F24")
bool cTabsW::GZOnMouseDownL_009D6F24(int32_t x, int32_t y, uint32_t flags)
{
	int32_t i = 0;
	for (std::list<cTabEntryP>::iterator it = entries.begin(); it != entries.end(); ++it, i++)
	{
		if (x >= it->a14 && x <= it->a1C)
		{
			selIndex = i;
			break;
		}
	}
	WindowToWindowCoordinates(parent, x, y);
	return SendMsg(parent, 7, x, y, flags);
}

__declspec(selectany) extern const int kMinPadP = 4;

#pragma code_seg(".text$009D736D")
bool cTabsP::FitsP(cObjMeasT *obj)
{
	int32_t w = GetW();
	int32_t width = objSel->mC0(obj->M5(), obj->M7());
	if (width >= w && tabCount == 0)
		return true;
	int32_t a = halfW >> 3;
	const int32_t &pad = std::max(kMinPadP, a);
	return TotalWidthP() + width + pad * 2 + 10 <= w;
}

#pragma code_seg(".text$009D73F8")
bool cTabsP::DistributeP()
{
	uint32_t total = TotalWidthP();
	std::list<cTabEntryP>::iterator it = entries.begin();
	while (total < (uint32_t)GetW())
	{
		if (it == entries.end())
			break;
		it->a1C++;
		++it;
		for (std::list<cTabEntryP>::iterator jt = it; jt != entries.end(); ++jt)
		{
			jt->a14++;
			jt->a1C++;
		}
		total++;
		if (it == entries.end())
			it = entries.begin();
	}
	return true;
}

#pragma code_seg(".text$009D7C19")
bool cTabsP::AddTabP(cIGZString *text, int32_t id)
{
	if (objSel)
	{
		cTabEntryP e;
		int32_t tw = TotalWidthP();
		const int32_t &pad = std::max(kMinPadP, (int32_t)(halfW >> 3));
		int32_t padv = pad;
		int32_t mw = objSel->mC0(text->ToChar(), text->Strlen()) + padv * 2 + 10;
		e.a20 = height;
		e.a14 = tw;
		e.a1C = mw + tw;
		e.a18 = 0;
		if (e.a1C <= GetW())
		{
			cIGZString &s = e.text;
			s = *text;
			e.id = id;
			((cEntryListT *)&entries)->PushBackT(e);
			tabCount++;
			return true;
		}
	}
	return false;
}


// ---- f147: the second window of the family (cTabsB in GZWinTabs.cpp; ctor 0x9D77CA)
class cIQ10 : public Fill<0x28 / 4> { public: virtual void m28(cIGZSizedT *obj) = 0; };
class cIQ12 : public Fill<0x30 / 4> { public: virtual void m30() = 0; };
class cIChildQ : public Fill<7>
{
public:
	virtual void m1c() = 0;
	virtual void s20() = 0;
	virtual bool m24(uint32_t a) = 0;
	virtual bool m28(uint32_t a) = 0;
	virtual bool m2c(uint32_t a) = 0;
	virtual bool m30(uint32_t a) = 0;
};
struct cChildQ : public cIChildQ { cGZWin w; };
struct cIWSvc147;
cIWSvc147 *GetSvc913d22();   // 0x00913D22
struct cPtrListT { void RemoveT(cChildQ *const &p); void PushFrontT(cChildQ *const &p); };   // 0x92F4D7, 0x9D74D9

class cQW : public cGZWin
{
public:
	bool Init_009D6CF6();                          // 0x009D6CF6
	bool LayoutQ();                        // 0x009D7459
	bool OnClickQ(int32_t x, int32_t y, uint32_t flags);   // 0x009D74F5
	std::list<cTabEntryP> texts;           // +0xD8
	std::list<cChildQ *> objs;             // +0xDC
	cIGZSizedT *objE0;                     // +0xE0
	cIGZSizedT *objImg;                    // +0xE4
	uint32_t halfW;                        // +0xE8
	uint32_t height;                       // +0xEC
	bool dirty;                            // +0xF0
	int32_t count;                         // +0xF4 (named gap/count below by use)
};

class cQP : public cIGZUnknown, public cQW
{
public:
	bool CallFirst9(uint32_t a);           // 0x009D725D
	bool RemoveBy30(uint32_t a);           // 0x009D75BB
	bool RemoveBy2C(uint32_t a);           // 0x009D762C
	bool AddText(cIGZString *text, int32_t id);   // 0x009D7D14
	void DtorBodyQ();                      // 0x009D7BD5
};

#pragma code_seg(".text$009D6CF6")
bool cQW::Init_009D6CF6()
{
	cGZWin::Init();
	if (!objE0)
	{
		if (GetSvc913d22())
		{
			cIGZNameLookupT *nt = GetNameTable();
			if (nt)
				((cIQ10 *)((char *)this - 4))->m28(nt->m14(0x68963C4C));
		}
	}
	if (!objImg)
	{
		cIGZNameLookupT *nt = GetNameTable();
		if (nt)
		{
			objImg = nt->m1c(0xE8963EDF);
			if (objImg)
			{
				objImg->AddRef();
				halfW = objImg->GetWidth() >> 1;
				height = objImg->GetHeight();
			}
		}
	}
	if (dirty)
		((cIQ12 *)((char *)this - 4))->m30();
	return true;
}

#pragma code_seg(".text$009D725D")
bool cQP::CallFirst9(uint32_t a)
{
	if (!objs.empty())
		return objs.front()->m24(a);
	return false;
}


#pragma code_seg(".text$009D7D14")
bool cQP::AddText(cIGZString *text, int32_t id)
{
	cTabEntryP e;
	cIGZString &s = e.text;
	s = *text;
	e.id = id;
	((cEntryListT *)&texts)->PushBackT(e);
	dirty = true;
	return true;
}


// ---- f147: the scroll/slider-style window (cGZWin at +0, a second interface at +0xD8; see
// cAcc*F31 in GZWinTabs.cpp for its accessors; its draw routine is 0x9D86D9)
class cISndTargetR : public cIGZUnknown
{
public:
	virtual bool Forward(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;
};
template <class T> struct cRefHandR
{
	cRefHandR() : p(0) {}
	~cRefHandR() { if (p) p->Release(); }
	cRefHandR &Assign(T *q);   // 0x005447B0
	T *p;
};
class cRW;
class cISyncR : public Fill<3>
{
public:
	virtual void m0c(unsigned a) = 0;
	virtual void s10() = 0; virtual void m14(unsigned ms, void *win) = 0; virtual void s18() = 0;
	virtual void m1c() = 0;
	virtual void s20() = 0;
	virtual void m24(void (__cdecl *cb)(cRW *), cRW *w) = 0;
};
class cRIcall : public Fill<3>
{
public:
	virtual void *m0c() = 0;
	virtual void s10() = 0; virtual void s14() = 0;
	virtual bool m18(int32_t v, bool notify) = 0;
};

class cRI
{
public:
	virtual void ri0() = 0;
	bool SetPos147(int32_t v, bool notify);   // 0x009D7DE1
	int32_t pos;                  // +4
	int32_t lo;                   // +8
	int32_t hi;                   // +0xC
	int32_t a10;                  // +0x10
	int32_t a14;                  // +0x14
	int32_t a18;                  // +0x18
	cRefHandR<cISndTargetR> hF4;  // +0x1C
	cRefHandR<cISndTargetR> hF8;  // +0x20
	cRefHandR<cISndTargetR> hFC;  // +0x24
	int32_t border;               // +0x28 (R+0x100)
	int32_t f104;                 // +0x2C
	int32_t f108;                 // +0x30
	int32_t f10C;                 // +0x34
	int32_t f110;                 // +0x38
	int32_t f114;                 // +0x3C
	int32_t f118;                 // +0x40
	int32_t thumbPos;             // +0x44 (R+0x11C)
	int32_t thumbSize;            // +0x48
	int32_t f124;                 // +0x4C
	uint8_t flags50;              // +0x50
	uint8_t vertical;             // +0x51
	uint8_t dir;                  // +0x52 (R+0x12A)
	uint8_t kind;                 // +0x53
};

class cRW : public cGZWin, public cRI
{
public:
	cIGZWin *Target() { return notificationTarget; }
	bool QueryInterface_009D7D6A(uint32_t iid, void **out);                  // 0x009D7D6A
	bool DoMessage_009D7F1D(cGZMessage &m);                       // 0x009D7F1D
	bool Shutdown_009D8062();                                     // 0x009D8062
	static void __cdecl OnTimerR(cRW *w);                 // 0x009D7FDB
	void CalcSizes();                                     // 0x009D80AD
	void Relayout();                                      // 0x009D8343
	void SetArea_009D8423(int32_t l, int32_t t, int32_t r, int32_t b);   // 0x009D8423
	int32_t HitPart(int32_t x, int32_t y);                // 0x009D85BC
	bool GZOnMouseDownL_009D918A(int32_t x, int32_t y, uint32_t flags);   // 0x009D918A
	bool GZOnMouseUpL_009D9303(int32_t x, int32_t y, uint32_t flags);     // 0x009D9303
	bool MouseMoveR(int32_t x, int32_t y, uint32_t flags);   // 0x009D934D
	bool Init_009D9537();                                           // 0x009D9537
	void DtorBodyR();                                       // 0x009D8004
	cRW *DelDtorR(uint32_t flags);                          // 0x009D951B
};

#pragma code_seg(".text$009D7D6A")
bool cRW::QueryInterface_009D7D6A(uint32_t iid, void **out)
{
	if (iid != 0x4B42DA53)
		return cGZWin::QueryInterface(iid, out);
	*out = static_cast<cRI *>(this);
	((cGZWin *)this)->AddRef();
	return true;
}

__forceinline void Cap147(int32_t &v, int32_t m) { if (v > m) v = m; }
__forceinline void Floor147(int32_t &v, int32_t m) { if (v < m) v = m; }


#pragma code_seg(".text$009D7F1D")
bool cRW::DoMessage_009D7F1D(cGZMessage &m)
{
	int32_t span = a10 - a14;
	bool one = true;
	if (span < 1)
		span = 1;
	if (m.type == 0x8B443261)
	{
		int32_t step;
		switch (kind)
		{
		case 1:
			if (dir == 1)
				((cRIcall *)(cRI *)this)->m18(pos - a18, true);
			break;
		case 2:
			if (dir == 2)
				((cRIcall *)(cRI *)this)->m18(pos - span, true);
			break;
		case 3:
			if (dir == 3)
				((cRIcall *)(cRI *)this)->m18(pos + span, true);
			break;
		case 4:
			if (dir == 4)
				((cRIcall *)(cRI *)this)->m18(a18 + pos, true);
			break;
		}
		return one;
	}
	return cGZWin::DoMessage(m);
}

#pragma code_seg(".text$009D7FDB")
void __cdecl cRW::OnTimerR(cRW *w)
{
	((cISyncR *)((char *)w + 0x12C))->m0c(0x46);
	w->PostMsg(w, 0x8B443261, 0, 0, 0);
}

#pragma code_seg(".text$009D8062")
bool cRW::Shutdown_009D8062()
{
	cISyncR *s = (cISyncR *)((char *)this + 0x12C);
	s->m1c();
	s->m24(0, this);
	hF4.Assign(0);
	hF8.Assign(0);
	hFC.Assign(0);
	return cGZWin::Shutdown();
}


#pragma code_seg(".text$009D8423")
void cRW::SetArea_009D8423(int32_t l, int32_t t, int32_t r, int32_t b)
{
	if (flags50 & 1)
		CalcSizes();
	if (!vertical)
	{
		if (f118)
			cGZWin::SetArea(l, t, r, t + f118);
		else
			cGZWin::SetArea(l, t, r, b);
	}
	else
	{
		if (f114)
			cGZWin::SetArea(l, t, l + f114, b);
		else
			cGZWin::SetArea(l, t, r, b);
	}
	flags50 |= 2;
}


class cIImgR : public Fill<0x24 / 4>
{
public:
	virtual uint32_t GetWidth() = 0;    // slot 9
	virtual uint32_t GetHeight() = 0;   // slot 10
};


#pragma code_seg(".text$009D918A")
bool cRW::GZOnMouseDownL_009D918A(int32_t x, int32_t y, uint32_t flags)
{
	int32_t part = HitPart(x, y);
	int32_t step = a10 - a14;
	if (step < 1)
		step = 1;
	if (CaptureMouse())
	{
		switch (part)
		{
		case 1:
			((cRIcall *)(cRI *)this)->m18(pos - a18, true);
			((cISyncR *)((char *)this + 0x12C))->m14(0x12C, ((cRIcall *)(cRI *)this)->m0c());
			break;
		case 2:
			((cRIcall *)(cRI *)this)->m18(pos - step, true);
			((cISyncR *)((char *)this + 0x12C))->m14(0x12C, ((cRIcall *)(cRI *)this)->m0c());
			break;
		case 3:
			((cRIcall *)(cRI *)this)->m18(pos + step, true);
			((cISyncR *)((char *)this + 0x12C))->m14(0x12C, ((cRIcall *)(cRI *)this)->m0c());
			break;
		case 4:
			((cRIcall *)(cRI *)this)->m18(a18 + pos, true);
			((cISyncR *)((char *)this + 0x12C))->m14(0x12C, ((cRIcall *)(cRI *)this)->m0c());
			break;
		case 5:
			if (!vertical)
				f124 = x - thumbPos;
			else
				f124 = y - thumbPos;
			break;
		}
		kind = (uint8_t)part;
		InvalidateSelfAndParents();
	}
	return false;
}

#pragma code_seg(".text$009D9303")
bool cRW::GZOnMouseUpL_009D9303(int32_t x, int32_t y, uint32_t flags)
{
	if (IsMouseCaptured())
	{
		ReleaseMouse();
		kind = 0;
		dir = (uint8_t)HitPart(x, y);
		InvalidateSelfAndParents();
		((cISyncR *)((char *)this + 0x12C))->m1c();
	}
	return false;
}


#pragma code_seg(".text$009D9537")
bool cRW::Init_009D9537()
{
	if (!IsInitialized())
	{
		((cISyncR *)((char *)this + 0x12C))->m24(OnTimerR, this);
		cIGZNameLookupT *nt = GetNameTable();
		if (!hF4.p && !hF8.p)
		{
			hF4.Assign((cISndTargetR *)nt->m1c(vertical == 1 ? 0x0BD7935F : 0x4BD79360));
			hF8.Assign((cISndTargetR *)nt->m1c(vertical == 1 ? 0xCBD79361 : 0x8BD79361));
			hFC.Assign((cISndTargetR *)nt->m1c(vertical == 1 ? 0x4BD79362 : 0x0BD79363));
		}
		CalcSizes();
	}
	return cGZWin::Init();
}


// ---- f147: the three message listeners embedded in the window manager (at +0x1BC, +0x1C4
// and +0x1CC; constructor 0x9DAE9F). Each holds the manager at +4.
class cMsgPtS : public cIGZUnknown
{
public:
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0;
	virtual void s7() = 0; virtual void s8() = 0;
	virtual uint32_t m24() = 0;
	virtual const cRZPoint *m28(cRZPoint *tmp) = 0;
	virtual uint32_t m2c() = 0;
	virtual uint32_t m30() = 0;
};
class cMsgKeyS : public cIGZUnknown
{
public:
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0;
	virtual void s7() = 0; virtual void s8() = 0;
	virtual uint32_t m24() = 0;
	virtual uint32_t m28() = 0;
	virtual uint32_t m2c() = 0;
	virtual uint32_t m30() = 0;
};
class cIWmMgr147 : public Fill<0x44 / 4>
{
public:
	virtual void m44(cGZMessage *m) = 0;
	virtual void m48(cGZMessage *m) = 0;
};
class cListenerPt147
{
public:
	virtual bool HandlePt(cMsgPtS *m);      // 0x009DAC8A
	cIWmMgr147 *mgr;                        // +4
};
class cListenerKey147
{
public:
	virtual bool HandleKey(cMsgKeyS *m);    // 0x009DAD22
	cIWmMgr147 *mgr;                        // +4
};

#pragma code_seg(".text$009DAC8A")
bool cListenerPt147::HandlePt(cMsgPtS *m)
{
	if (m->QueryInterface(0x1A0C615F, (void **)&m))
	{
		cGZMessage rec = { 0, 0, 0, 0 };
		cRZPoint p;
		rec.type = m->m24();
		rec.data1 = m->m28(&p)->x;
		rec.data2 = m->m28(&p)->y;
		rec.data3 = ((uint16_t)m->m30() << 16) | (uint16_t)m->m2c();
		mgr->m44(&rec);
		m->Release();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009DAD22")
bool cListenerKey147::HandleKey(cMsgKeyS *m)
{
	if (m->QueryInterface(0x1A104742, (void **)&m))
	{
		cGZMessage rec = { 0, 0, 0, 0 };
		rec.type = m->m24();
		rec.data1 = m->m28();
		rec.data2 = m->m2c();
		rec.data3 = m->m30();
		mgr->m48(&rec);
		m->Release();
		return true;
	}
	return false;
}

class cObjRectS : public cIGZUnknown
{
public:
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0;
	virtual void s7() = 0; virtual void s8() = 0; virtual void s9() = 0;
	virtual const cRZRect *m28(cRZRect *tmp) = 0;
};
class cIWmX147 : public Fill<0x6C / 4> { public: virtual cObjRectS *m6c() = 0; };
class cMsgActS : public cIGZUnknown
{
public:
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0;
	virtual void s7() = 0; virtual void s8() = 0;
	virtual uint32_t m24() = 0;
};
class cListenerAct147
{
public:
	virtual bool HandleAct(cMsgActS *m);    // 0x009DABAA
	cIGZWinMgr *mgr;                        // +4
};

#pragma code_seg(".text$009DABAA")
bool cListenerAct147::HandleAct(cMsgActS *m)
{
	cGZMessage rec;
	cRZRect t1, t2;
	if (m->QueryInterface(0xDA1062FA, (void **)&m))
	{
		uint32_t t = m->m24();
		switch (t)
		{
		case 0:
		case 5:
		case 7:
			{
				cObjRectS *o = ((cIWmX147 *)mgr)->m6c();
				if (o)
				{
					cIGZWin *w = mgr->GetMainWindow();
					cRZRect t1, t2;
					const cRZRect *a = o->m28(&t1);
					const cRZRect *b = o->m28(&t2);
					w->SetArea(0, 0, b->right - b->left, a->bottom - a->top);
				}
			}
			break;
		case 4:
			mgr->Plot();
			break;
		case 3:
			mgr->GZSetCapture(0);
		case 2:
			{
				rec.type = 0x4348B111;
				rec.data1 = (t == 2);
				rec.data2 = 0;
				rec.data3 = 0;
				mgr->PostMessageToTarget(0, rec);
			}
			break;
		}
		m->Release();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D7B87")
cTabsP *cTabsP::DelDtorP(uint32_t flags)
{
	((cEntryListT *)&entries)->DtorT();
	cGZWin *g = this;
	g->cGZWin::~cGZWin();
	if (flags & 1)
		operator delete(this);
	return this;
}

#pragma code_seg(".text$009D7BD5")
void cQP::DtorBodyQ()
{
	((cAccListT *)&objs)->DtorT();
	((cEntryListT *)&texts)->DtorT();
	cGZWin *g = this;
	g->cGZWin::~cGZWin();
}

#pragma code_seg(".text$009D951B")
cRW *cRW::DelDtorR(uint32_t flags)
{
	DtorBodyR();
	if (flags & 1)
		operator delete(this);
	return this;
}

struct cRWObj { cRWObj(); char pad[0x154]; };   // constructor 0x009D9445

#pragma code_seg(".text$009D960B")
cIGZUnknown *CreateClass4B42DA5D()
{
	return (cIGZUnknown *)new cRWObj;
}

#pragma code_seg()
