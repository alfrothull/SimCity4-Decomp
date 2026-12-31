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

template <int N> struct Idx_009D74F5 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009D74F5<N>) = 0; };
template <> struct Fill<0> {};

// ---- f147: tab-strip window (iface at +0, cGZWin at +4; ctor 0x9D774A)
class cIGZSizedT_009D74F5 : public cIGZUnknown
{
public:
	virtual void T3() = 0; virtual void T4() = 0; virtual void T5() = 0;
	virtual void T6() = 0; virtual void T7() = 0; virtual void T8() = 0;
	virtual uint32_t GetWidth() = 0;    // slot 9
	virtual uint32_t GetHeight() = 0;   // slot 10
};
class cISelT_009D74F5 : public Fill<0x94 / 4>
{
public:
	virtual int m94_009D74F5(int a, int b) = 0;
	virtual void s98_009D74F5() = 0; virtual void s9c_009D74F5() = 0; virtual void sa0_009D74F5() = 0; virtual void sa4_009D74F5() = 0; virtual void sa8_009D74F5() = 0;
	virtual void sac_009D74F5() = 0; virtual void sb0_009D74F5() = 0; virtual void sb4_009D74F5() = 0; virtual void sb8_009D74F5() = 0; virtual void sbc_009D74F5() = 0;
	virtual int mC0_009D74F5(const char *a, unsigned b) = 0;
	virtual void sc4() = 0; virtual void sc8_009D74F5() = 0; virtual void scc_009D74F5() = 0;
	virtual void mD0_009D74F5(void *buf, cRZRect *r, const char *data, unsigned len, int a, uint32_t b, uint32_t c, int d) = 0;
};
class cObjMeasT_009D74F5 : public cIGZUnknown { public: virtual void M3_009D74F5() = 0; virtual void M4_009D74F5() = 0; virtual const char *M5_009D74F5() = 0; virtual unsigned M6_009D74F5() = 0; virtual unsigned M7_009D74F5() = 0; };
class cIGZSvc673960T_009D74F5 : public Fill<0x24 / 4> { public: virtual cISelT_009D74F5 *m24_009D74F5(unsigned a, unsigned b, unsigned c, unsigned d, unsigned e) = 0; };
class cIGZNameLookupT_009D74F5 : public Fill<0x14 / 4>
{
public:
	virtual cIGZSizedT_009D74F5 *m14_009D74F5(unsigned id) = 0;
	virtual void m18_009D74F5() = 0;
	virtual cIGZSizedT_009D74F5 *m1c(unsigned id) = 0;
};

cIGZNameLookupT_009D74F5 *GetNameTable_009D74F5();   // 0x00913C72

struct cTabEntryP_009D74F5
{
	cRZString text;     // +0
	int32_t a14;
	int32_t a18;
	int32_t a1C;
	int32_t a20;
	int32_t id;         // +0x24
};

struct cEntryListT_009D74F5 { void PushBackT_009D74F5(const cTabEntryP_009D74F5 &e); void DtorT_009D74F5(); };   // 0x9D7712 is the list dtor
struct cAccListT_009D74F5 { void DtorT_009D74F5(); };   // 0x96EDBC (list<cAccelItem*> base dtor)   // list<entry>::push_back, 0x009D7BFF (shared with other lists)
class cTabsP_009D74F5;
class cTabsW_009D74F5 : public cGZWin
{
public:
	bool InitP_009D74F5();                          // 0x009D6E93
	bool PlotP_009D74F5();                          // 0x009D72DD
	bool MouseDownP_009D74F5(int32_t x, int32_t y, uint32_t flags);   // 0x009D6F24
	cIGZSizedT_009D74F5 *objImg;                    // +0xD8
	uint32_t halfW;                        // +0xDC
	uint32_t height;                       // +0xE0
	std::list<cTabEntryP_009D74F5> entries;         // +0xE4
	uint32_t gap;                          // +0xE8
	cISelT_009D74F5 *objSel;                   // +0xEC
	int32_t selIndex;                      // +0xF0
	int32_t tabCount;                      // +0xF4
};

class cTabsP_009D74F5 : public cIGZUnknown, public cTabsW_009D74F5
{
public:
	bool QIP_009D74F5(uint32_t iid, void **out);    // 0x009D6BDF
	void SetImage_009D74F5(cIGZSizedT_009D74F5 *obj);        // 0x009D6C36
	void DrawTab_009D74F5(cTabEntryP_009D74F5 *e, bool sel, bool first, bool last);   // 0x009D6F8A
	bool FitsP_009D74F5(cObjMeasT_009D74F5 *obj);            // 0x009D736D
	bool DistributeP_009D74F5();                    // 0x009D73F8
	bool AddTabP_009D74F5(cIGZString *text, int32_t id);   // 0x009D7C19
	cTabsP_009D74F5 *DelDtorP_009D74F5(uint32_t flags);      // 0x009D7B87
	int32_t TotalWidthP_009D74F5();                 // 0x009D71E4 (integrated as cTabsF31)
};

__declspec(selectany) extern const int kMinPadP = 4;

// ---- f147: the second window of the family (cTabsB in GZWinTabs.cpp; ctor 0x9D77CA)
class cIQ10_009D74F5 : public Fill<0x28 / 4> { public: virtual void m28_009D74F5(cIGZSizedT_009D74F5 *obj) = 0; };
class cIQ12_009D74F5 : public Fill<0x30 / 4> { public: virtual void m30_009D74F5() = 0; };
class cIChildQ_009D74F5 : public Fill<7>
{
public:
	virtual void m1c() = 0;
	virtual void s20_009D74F5() = 0;
	virtual bool m24_009D74F5(uint32_t a) = 0;
	virtual bool m28_009D74F5(uint32_t a) = 0;
	virtual bool m2c_009D74F5(uint32_t a) = 0;
	virtual bool m30_009D74F5(uint32_t a) = 0;
};
struct cChildQ_009D74F5 : public cIChildQ_009D74F5 { cGZWin w; };
struct cIWSvc147_009D74F5;
cIWSvc147_009D74F5 *GetSvc913d22_009D74F5();   // 0x00913D22
struct cPtrListT_009D74F5 { void RemoveT(cChildQ_009D74F5 *const &p); void PushFrontT(cChildQ_009D74F5 *const &p); };   // 0x92F4D7, 0x9D74D9

class cQW_009D74F5 : public cGZWin
{
public:
	bool InitQ_009D74F5();                          // 0x009D6CF6
	bool LayoutQ_009D74F5();                        // 0x009D7459
	bool GZOnMouseDownL_009D74F5(int32_t x, int32_t y, uint32_t flags);   // 0x009D74F5
	std::list<cTabEntryP_009D74F5> texts;           // +0xD8
	std::list<cChildQ_009D74F5 *> objs;             // +0xDC
	cIGZSizedT_009D74F5 *objE0;                     // +0xE0
	cIGZSizedT_009D74F5 *objImg;                    // +0xE4
	uint32_t halfW;                        // +0xE8
	uint32_t height;                       // +0xEC
	bool dirty;                            // +0xF0
	int32_t count;                         // +0xF4 (named gap/count below by use)
};

class cQP_009D74F5 : public cIGZUnknown, public cQW_009D74F5
{
public:
	bool CallFirst9_009D74F5(uint32_t a);           // 0x009D725D
	bool RemoveBy30_009D74F5(uint32_t a);           // 0x009D75BB
	bool RemoveBy2C_009D74F5(uint32_t a);           // 0x009D762C
	bool AddText_009D74F5(cIGZString *text, int32_t id);   // 0x009D7D14
	void DtorBodyQ_009D74F5();                      // 0x009D7BD5
};

#pragma code_seg(".text$009D74F5")
bool cQW_009D74F5::GZOnMouseDownL_009D74F5(int32_t x, int32_t y, uint32_t flags)
{
	int32_t n = 0;
	if (y < (int32_t)(height - 4) * count + 4)
	{
		int32_t sel = count - (uint32_t)y / (height - 4) - 1;
		if (sel < 0)
			sel = 0;
		std::list<cChildQ_009D74F5 *>::iterator it = objs.begin();
		for (; it != objs.end(); ++it, n++)
		{
			if (n != sel)
				(*it)->m1c();
		}
		it = objs.begin();
		for (int32_t k = sel; k > 0; k--)
			++it;
		{
			cChildQ_009D74F5 *p = *it;
			((cPtrListT_009D74F5 *)&objs)->RemoveT(p);
			((cPtrListT_009D74F5 *)&objs)->PushFrontT(p);
		}
		SendMsg(notificationTarget, 3, 0xE87111BE, GetID(), 0);
		InvalidateSelfAndParents();
	}
	return false;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
