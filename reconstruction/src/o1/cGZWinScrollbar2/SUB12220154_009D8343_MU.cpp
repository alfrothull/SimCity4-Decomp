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

template <int N> struct Idx_009D8343 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009D8343<N>) = 0; };
template <> struct Fill<0> {};

// ---- f147: tab-strip window (iface at +0, cGZWin at +4; ctor 0x9D774A)
class cIGZSizedT_009D8343 : public cIGZUnknown
{
public:
	virtual void T3() = 0; virtual void T4() = 0; virtual void T5() = 0;
	virtual void T6() = 0; virtual void T7() = 0; virtual void T8() = 0;
	virtual uint32_t GetWidth() = 0;    // slot 9
	virtual uint32_t GetHeight() = 0;   // slot 10
};
class cISelT_009D8343 : public Fill<0x94 / 4>
{
public:
	virtual int m94_009D8343(int a, int b) = 0;
	virtual void s98_009D8343() = 0; virtual void s9c_009D8343() = 0; virtual void sa0_009D8343() = 0; virtual void sa4_009D8343() = 0; virtual void sa8_009D8343() = 0;
	virtual void sac_009D8343() = 0; virtual void sb0_009D8343() = 0; virtual void sb4_009D8343() = 0; virtual void sb8_009D8343() = 0; virtual void sbc_009D8343() = 0;
	virtual int mC0_009D8343(const char *a, unsigned b) = 0;
	virtual void sc4() = 0; virtual void sc8_009D8343() = 0; virtual void scc_009D8343() = 0;
	virtual void mD0_009D8343(void *buf, cRZRect *r, const char *data, unsigned len, int a, uint32_t b, uint32_t c, int d) = 0;
};
class cObjMeasT_009D8343 : public cIGZUnknown { public: virtual void M3_009D8343() = 0; virtual void M4_009D8343() = 0; virtual const char *M5_009D8343() = 0; virtual unsigned M6_009D8343() = 0; virtual unsigned M7_009D8343() = 0; };
class cIGZSvc673960T_009D8343 : public Fill<0x24 / 4> { public: virtual cISelT_009D8343 *m24_009D8343(unsigned a, unsigned b, unsigned c, unsigned d, unsigned e) = 0; };
class cIGZNameLookupT_009D8343 : public Fill<0x14 / 4>
{
public:
	virtual cIGZSizedT_009D8343 *m14_009D8343(unsigned id) = 0;
	virtual void m18_009D8343() = 0;
	virtual cIGZSizedT_009D8343 *m1c_009D8343(unsigned id) = 0;
};

cIGZNameLookupT_009D8343 *GetNameTable_009D8343();   // 0x00913C72

struct cTabEntryP_009D8343
{
	cRZString text;     // +0
	int32_t a14;
	int32_t a18;
	int32_t a1C;
	int32_t a20;
	int32_t id;         // +0x24
};

struct cEntryListT_009D8343 { void PushBackT_009D8343(const cTabEntryP_009D8343 &e); void DtorT_009D8343(); };   // 0x9D7712 is the list dtor
struct cAccListT_009D8343 { void DtorT_009D8343(); };   // 0x96EDBC (list<cAccelItem*> base dtor)   // list<entry>::push_back, 0x009D7BFF (shared with other lists)
class cTabsP_009D8343;
class cTabsW_009D8343 : public cGZWin
{
public:
	bool InitP_009D8343();                          // 0x009D6E93
	bool PlotP_009D8343();                          // 0x009D72DD
	bool MouseDownP_009D8343(int32_t x, int32_t y, uint32_t flags);   // 0x009D6F24
	cIGZSizedT_009D8343 *objImg;                    // +0xD8
	uint32_t halfW;                        // +0xDC
	uint32_t height;                       // +0xE0
	std::list<cTabEntryP_009D8343> entries;         // +0xE4
	uint32_t gap;                          // +0xE8
	cISelT_009D8343 *objSel;                   // +0xEC
	int32_t selIndex;                      // +0xF0
	int32_t tabCount;                      // +0xF4
};

class cTabsP_009D8343 : public cIGZUnknown, public cTabsW_009D8343
{
public:
	bool QIP_009D8343(uint32_t iid, void **out);    // 0x009D6BDF
	void SetImage_009D8343(cIGZSizedT_009D8343 *obj);        // 0x009D6C36
	void DrawTab_009D8343(cTabEntryP_009D8343 *e, bool sel, bool first, bool last);   // 0x009D6F8A
	bool FitsP_009D8343(cObjMeasT_009D8343 *obj);            // 0x009D736D
	bool DistributeP_009D8343();                    // 0x009D73F8
	bool AddTabP_009D8343(cIGZString *text, int32_t id);   // 0x009D7C19
	cTabsP_009D8343 *DelDtorP_009D8343(uint32_t flags);      // 0x009D7B87
	int32_t TotalWidthP_009D8343();                 // 0x009D71E4 (integrated as cTabsF31)
};

__declspec(selectany) extern const int kMinPadP = 4;

// ---- f147: the second window of the family (cTabsB in GZWinTabs.cpp; ctor 0x9D77CA)
class cIQ10_009D8343 : public Fill<0x28 / 4> { public: virtual void m28_009D8343(cIGZSizedT_009D8343 *obj) = 0; };
class cIQ12_009D8343 : public Fill<0x30 / 4> { public: virtual void m30_009D8343() = 0; };
class cIChildQ_009D8343 : public Fill<7>
{
public:
	virtual void m1c_009D8343() = 0;
	virtual void s20_009D8343() = 0;
	virtual bool m24_009D8343(uint32_t a) = 0;
	virtual bool m28_009D8343(uint32_t a) = 0;
	virtual bool m2c_009D8343(uint32_t a) = 0;
	virtual bool m30_009D8343(uint32_t a) = 0;
};
struct cChildQ_009D8343 : public cIChildQ_009D8343 { cGZWin w; };
struct cIWSvc147_009D8343;
cIWSvc147_009D8343 *GetSvc913d22_009D8343();   // 0x00913D22
struct cPtrListT_009D8343 { void RemoveT_009D8343(cChildQ_009D8343 *const &p); void PushFrontT_009D8343(cChildQ_009D8343 *const &p); };   // 0x92F4D7, 0x9D74D9

class cQW_009D8343 : public cGZWin
{
public:
	bool InitQ_009D8343();                          // 0x009D6CF6
	bool LayoutQ_009D8343();                        // 0x009D7459
	bool OnClickQ_009D8343(int32_t x, int32_t y, uint32_t flags);   // 0x009D74F5
	std::list<cTabEntryP_009D8343> texts;           // +0xD8
	std::list<cChildQ_009D8343 *> objs;             // +0xDC
	cIGZSizedT_009D8343 *objE0;                     // +0xE0
	cIGZSizedT_009D8343 *objImg;                    // +0xE4
	uint32_t halfW;                        // +0xE8
	uint32_t height;                       // +0xEC
	bool dirty;                            // +0xF0
	int32_t count;                         // +0xF4 (named gap/count below by use)
};

class cQP_009D8343 : public cIGZUnknown, public cQW_009D8343
{
public:
	bool CallFirst9_009D8343(uint32_t a);           // 0x009D725D
	bool RemoveBy30_009D8343(uint32_t a);           // 0x009D75BB
	bool RemoveBy2C_009D8343(uint32_t a);           // 0x009D762C
	bool AddText_009D8343(cIGZString *text, int32_t id);   // 0x009D7D14
	void DtorBodyQ_009D8343();                      // 0x009D7BD5
};

// ---- f147: the scroll/slider-style window (cGZWin at +0, a second interface at +0xD8; see
// cAcc*F31 in GZWinTabs.cpp for its accessors; its draw routine is 0x9D86D9)
class cISndTargetR_009D8343 : public cIGZUnknown
{
public:
	virtual bool Forward(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;
};
template <class T> struct cRefHandR_009D8343
{
	cRefHandR_009D8343() : p(0) {}
	~cRefHandR_009D8343() { if (p) p->Release(); }
	cRefHandR_009D8343 &Assign(T *q);   // 0x005447B0
	T *p;
};
class cRW_009D8343;
class cISyncR_009D8343 : public Fill<3>
{
public:
	virtual void m0c_009D8343(unsigned a) = 0;
	virtual void s10_009D8343() = 0; virtual void m14_009D8343(unsigned ms, void *win) = 0; virtual void s18_009D8343() = 0;
	virtual void m1c_009D8343() = 0;
	virtual void s20_009D8343() = 0;
	virtual void m24_009D8343(void (__cdecl *cb)(cRW_009D8343 *), cRW_009D8343 *w) = 0;
};
class cRIcall_009D8343 : public Fill<3>
{
public:
	virtual void *m0c_009D8343() = 0;
	virtual void s10_009D8343() = 0; virtual void s14_009D8343() = 0;
	virtual bool m18_009D8343(int32_t v, bool notify) = 0;
};

class cRI_009D8343
{
public:
	virtual void ri0_009D8343() = 0;
	bool SetPos147_009D8343(int32_t v, bool notify);   // 0x009D7DE1
	int32_t pos;                  // +4
	int32_t lo;                   // +8
	int32_t hi;                   // +0xC
	int32_t a10;                  // +0x10
	int32_t a14;                  // +0x14
	int32_t a18;                  // +0x18
	cRefHandR_009D8343<cISndTargetR_009D8343> hF4;  // +0x1C
	cRefHandR_009D8343<cISndTargetR_009D8343> hF8;  // +0x20
	cRefHandR_009D8343<cISndTargetR_009D8343> hFC;  // +0x24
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

class cRW_009D8343 : public cGZWin, public cRI_009D8343
{
public:
	cIGZWin *Target_009D8343() { return notificationTarget; }
	bool QIR_009D8343(uint32_t iid, void **out);                  // 0x009D7D6A
	bool DoMessageR_009D8343(cGZMessage &m);                       // 0x009D7F1D
	bool ShutdownR_009D8343();                                     // 0x009D8062
	static void __cdecl OnTimerR_009D8343(cRW_009D8343 *w);                 // 0x009D7FDB
	void CalcSizes_009D8343();                                     // 0x009D80AD
	void Relayout();                                      // 0x009D8343
	void SetAreaR_009D8343(int32_t l, int32_t t, int32_t r, int32_t b);   // 0x009D8423
	int32_t HitPart_009D8343(int32_t x, int32_t y);                // 0x009D85BC
	bool MouseDownR_009D8343(int32_t x, int32_t y, uint32_t flags);   // 0x009D918A
	bool MouseUpR_009D8343(int32_t x, int32_t y, uint32_t flags);     // 0x009D9303
	bool MouseMoveR_009D8343(int32_t x, int32_t y, uint32_t flags);   // 0x009D934D
	bool InitR_009D8343();                                           // 0x009D9537
	void DtorBodyR_009D8343();                                       // 0x009D8004
	cRW_009D8343 *DelDtorR_009D8343(uint32_t flags);                          // 0x009D951B
};

__forceinline void Cap147_009D8343(int32_t &v, int32_t m) { if (v > m) v = m; }
__forceinline void Floor147_009D8343(int32_t &v, int32_t m) { if (v < m) v = m; }

#pragma code_seg(".text$009D8343")
void cRW_009D8343::Relayout()
{
	if (flags50 & 1)
		CalcSizes_009D8343();
	flags50 &= ~2;
	int32_t length;
	if (!vertical)
	{
		const cRZRect *a = &area;
		int32_t b2 = border * 2;
		length = a->right;
		length -= b2;
		length -= a->left;
	}
	else
		length = area.bottom - (border << 1) - area.top;
	int32_t range = hi - lo;
	if (range < 0)
		range = 0;
	int32_t minThumb = f10C * 2;
	if (length <= minThumb + 2)
	{
		thumbSize = 0;
		thumbPos = 0;
	}
	else if (range > a10 && range > 0)
	{
		int32_t span = range - a10;
		thumbSize = a10 * length / range;
		if (thumbSize < minThumb)
			thumbSize = minThumb;
		length -= thumbSize;
		thumbPos = ((pos - lo) * length + span / 2) / span;
	}
	else
	{
		thumbSize = length;
		thumbPos = 0;
	}
}


class cIImgR_009D8343 : public Fill<0x24 / 4>
{
public:
	virtual uint32_t GetWidth() = 0;    // slot 9
	virtual uint32_t GetHeight() = 0;   // slot 10
};


// ---- f147: the three message listeners embedded in the window manager (at +0x1BC, +0x1C4
// and +0x1CC; constructor 0x9DAE9F). Each holds the manager at +4.
class cMsgPtS_009D8343 : public cIGZUnknown
{
public:
	virtual void s3_009D8343() = 0; virtual void s4_009D8343() = 0; virtual void s5_009D8343() = 0; virtual void s6_009D8343() = 0;
	virtual void s7_009D8343() = 0; virtual void s8_009D8343() = 0;
	virtual uint32_t m24_009D8343() = 0;
	virtual const cRZPoint *m28_009D8343(cRZPoint *tmp) = 0;
	virtual uint32_t m2c_009D8343() = 0;
	virtual uint32_t m30_009D8343() = 0;
};
class cMsgKeyS_009D8343 : public cIGZUnknown
{
public:
	virtual void s3_009D8343() = 0; virtual void s4_009D8343() = 0; virtual void s5_009D8343() = 0; virtual void s6_009D8343() = 0;
	virtual void s7_009D8343() = 0; virtual void s8_009D8343() = 0;
	virtual uint32_t m24_009D8343() = 0;
	virtual uint32_t m28_009D8343() = 0;
	virtual uint32_t m2c_009D8343() = 0;
	virtual uint32_t m30_009D8343() = 0;
};
class cIWmMgr147_009D8343 : public Fill<0x44 / 4>
{
public:
	virtual void m44_009D8343(cGZMessage *m) = 0;
	virtual void m48_009D8343(cGZMessage *m) = 0;
};
class cListenerPt147_009D8343
{
public:
	virtual bool HandlePt_009D8343(cMsgPtS_009D8343 *m);      // 0x009DAC8A
	cIWmMgr147_009D8343 *mgr;                        // +4
};
class cListenerKey147_009D8343
{
public:
	virtual bool HandleKey_009D8343(cMsgKeyS_009D8343 *m);    // 0x009DAD22
	cIWmMgr147_009D8343 *mgr;                        // +4
};


class cObjRectS_009D8343 : public cIGZUnknown
{
public:
	virtual void s3_009D8343() = 0; virtual void s4_009D8343() = 0; virtual void s5_009D8343() = 0; virtual void s6_009D8343() = 0;
	virtual void s7_009D8343() = 0; virtual void s8_009D8343() = 0; virtual void s9_009D8343() = 0;
	virtual const cRZRect *m28_009D8343(cRZRect *tmp) = 0;
};
class cIWmX147_009D8343 : public Fill<0x6C / 4> { public: virtual cObjRectS_009D8343 *m6c_009D8343() = 0; };
class cMsgActS_009D8343 : public cIGZUnknown
{
public:
	virtual void s3_009D8343() = 0; virtual void s4_009D8343() = 0; virtual void s5_009D8343() = 0; virtual void s6_009D8343() = 0;
	virtual void s7_009D8343() = 0; virtual void s8_009D8343() = 0;
	virtual uint32_t m24_009D8343() = 0;
};
class cListenerAct147_009D8343
{
public:
	virtual bool HandleAct_009D8343(cMsgActS_009D8343 *m);    // 0x009DABAA
	cIGZWinMgr *mgr;                        // +4
};


struct cRWObj_009D8343 { cRWObj_009D8343(); char pad[0x154]; };   // constructor 0x009D9445


#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.5
