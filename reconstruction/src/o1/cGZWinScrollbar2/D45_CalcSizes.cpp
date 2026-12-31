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
	bool InitP();                          // 0x009D6E93
	bool PlotP();                          // 0x009D72DD
	bool MouseDownP(int32_t x, int32_t y, uint32_t flags);   // 0x009D6F24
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

__declspec(selectany) extern const int kMinPadP = 4;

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
	bool InitQ();                          // 0x009D6CF6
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
	bool QIR(uint32_t iid, void **out);                  // 0x009D7D6A
	bool DoMessageR(cGZMessage &m);                       // 0x009D7F1D
	bool ShutdownR();                                     // 0x009D8062
	static void __cdecl OnTimerR(cRW *w);                 // 0x009D7FDB
	void CalcSizes();                                     // 0x009D80AD
	void Relayout();                                      // 0x009D8343
	void SetAreaR(int32_t l, int32_t t, int32_t r, int32_t b);   // 0x009D8423
	int32_t HitPart(int32_t x, int32_t y);                // 0x009D85BC
	bool MouseDownR(int32_t x, int32_t y, uint32_t flags);   // 0x009D918A
	bool MouseUpR(int32_t x, int32_t y, uint32_t flags);     // 0x009D9303
	bool MouseMoveR(int32_t x, int32_t y, uint32_t flags);   // 0x009D934D
	bool InitR();                                           // 0x009D9537
	void DtorBodyR();                                       // 0x009D8004
	cRW *DelDtorR(uint32_t flags);                          // 0x009D951B
};

__forceinline void Cap147(int32_t &v, int32_t m) { if (v > m) v = m; }
__forceinline void Floor147(int32_t &v, int32_t m) { if (v < m) v = m; }

class cIImgR : public Fill<0x24 / 4>
{
public:
	virtual uint32_t GetWidth() = 0;    // slot 9
	virtual uint32_t GetHeight() = 0;   // slot 10
};

#pragma code_seg(".text$009D80AD")
void cRW::CalcSizes()
{
	flags50 &= ~1;
	f114 = 0;
	f118 = 0;
	if (!hF4.p && !hF8.p && !hFC.p)
	{
		border = 0x12;
		f10C = 4;
		if (!vertical)
		{
			f114 = 0x36;
			f118 = 0x12;
		}
		else
		{
			f114 = 0x12;
			f118 = 0x36;
		}
	}
	else if (!vertical)
	{
		if (hF4.p)
		{
			f118 = std::max(f118, (int32_t)(((cIImgR *)hF4.p)->GetHeight() >> 2));
			border = ((cIImgR *)hF4.p)->GetWidth() >> 1;
		}
		else
			border = 0;
		if (hF8.p)
		{
			f118 = std::max(f118, (int32_t)((cIImgR *)hF8.p)->GetHeight());
			f108 = ((cIImgR *)hF8.p)->GetWidth() >> 1;
			f104 = ((cIImgR *)hF8.p)->GetWidth() >> 2;
		}
		else
		{
			f108 = 0;
			f104 = 0;
		}
		if (hFC.p)
		{
			f118 = std::max(f118, (int32_t)(((cIImgR *)hFC.p)->GetHeight() >> 2));
			f110 = ((cIImgR *)hFC.p)->GetWidth() >> 1;
			f10C = ((cIImgR *)hFC.p)->GetWidth() >> 2;
		}
		else
		{
			f110 = 0;
			f10C = 0;
		}
		int32_t a2 = f10C * 2;
		int32_t b2 = f104 * 2;
		f114 = std::max(b2, a2) + border * 2;
	}
	else
	{
		if (hF4.p)
		{
			f114 = std::max(f114, (int32_t)(((cIImgR *)hF4.p)->GetWidth() >> 2));
			border = ((cIImgR *)hF4.p)->GetHeight() >> 1;
		}
		else
			border = 0;
		if (hF8.p)
		{
			f114 = std::max(f114, (int32_t)((cIImgR *)hF8.p)->GetWidth());
			f108 = ((cIImgR *)hF8.p)->GetHeight() >> 1;
			f104 = ((cIImgR *)hF8.p)->GetHeight() >> 2;
		}
		else
		{
			f108 = 0;
			f104 = 0;
		}
		if (hFC.p)
		{
			f114 = std::max(f114, (int32_t)(((cIImgR *)hFC.p)->GetWidth() >> 2));
			f110 = ((cIImgR *)hFC.p)->GetHeight() >> 1;
			f10C = ((cIImgR *)hFC.p)->GetHeight() >> 2;
		}
		else
		{
			f110 = 0;
			f10C = 0;
		}
		int32_t a2 = f10C * 2;
		int32_t b2 = f104 * 2;
		f118 = std::max(b2, a2) + border * 2;
	}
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


struct cRWObj { cRWObj(); char pad_0xad[0x154]; };   // constructor 0x009D9445


#pragma code_seg()

