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

template <int N> struct Idx_009D6F8A {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009D6F8A<N>) = 0; };
template <> struct Fill<0> {};

// ---- f147: tab-strip window (iface at +0, cGZWin at +4; ctor 0x9D774A)
class cIGZSizedT_009D6F8A : public cIGZUnknown
{
public:
	virtual void T3() = 0; virtual void T4() = 0; virtual void T5() = 0;
	virtual void T6() = 0; virtual void T7() = 0; virtual void T8() = 0;
	virtual uint32_t GetWidth() = 0;    // slot 9
	virtual uint32_t GetHeight() = 0;   // slot 10
};
class cISelT_009D6F8A : public Fill<0x94 / 4>
{
public:
	virtual int m94(int a, int b) = 0;
	virtual void s98_009D6F8A() = 0; virtual void s9c_009D6F8A() = 0; virtual void sa0_009D6F8A() = 0; virtual void sa4_009D6F8A() = 0; virtual void sa8_009D6F8A() = 0;
	virtual void sac_009D6F8A() = 0; virtual void sb0_009D6F8A() = 0; virtual void sb4_009D6F8A() = 0; virtual void sb8_009D6F8A() = 0; virtual void sbc_009D6F8A() = 0;
	virtual int mC0_009D6F8A(const char *a, unsigned b) = 0;
	virtual void sc4_009D6F8A() = 0; virtual void sc8_009D6F8A() = 0; virtual void scc_009D6F8A() = 0;
	virtual void mD0(void *buf, cRZRect *r, const char *data, unsigned len, int a, uint32_t b, uint32_t c, int d, int f) = 0;
};
class cObjMeasT_009D6F8A : public cIGZUnknown { public: virtual void M3_009D6F8A() = 0; virtual void M4_009D6F8A() = 0; virtual const char *M5_009D6F8A() = 0; virtual unsigned M6_009D6F8A() = 0; virtual unsigned M7_009D6F8A() = 0; };
class cIGZSvc673960T_009D6F8A : public Fill<0x24 / 4> { public: virtual cISelT_009D6F8A *m24_009D6F8A(unsigned a, unsigned b, unsigned c, unsigned d, unsigned e) = 0; };
class cIGZNameLookupT_009D6F8A : public Fill<0x14 / 4>
{
public:
	virtual cIGZSizedT_009D6F8A *m14_009D6F8A(unsigned id) = 0;
	virtual void m18_009D6F8A() = 0;
	virtual cIGZSizedT_009D6F8A *m1c_009D6F8A(unsigned id) = 0;
};

cIGZNameLookupT_009D6F8A *GetNameTable_009D6F8A();   // 0x00913C72

struct cTabEntryP_009D6F8A
{
	cRZString text;     // +0
	cRZRect rect;       // +0x14
	int32_t id;         // +0x24
};

struct cEntryListT_009D6F8A { void PushBackT_009D6F8A(const cTabEntryP_009D6F8A &e); void DtorT_009D6F8A(); };   // 0x9D7712 is the list dtor
struct cAccListT_009D6F8A { void DtorT_009D6F8A(); };   // 0x96EDBC (list<cAccelItem*> base dtor)   // list<entry>::push_back, 0x009D7BFF (shared with other lists)
class cTabsP_009D6F8A;
class cTabsW_009D6F8A : public cGZWin
{
public:
	bool InitP_009D6F8A();                          // 0x009D6E93
	bool PlotP_009D6F8A();                          // 0x009D72DD
	bool MouseDownP_009D6F8A(int32_t x, int32_t y, uint32_t flags);   // 0x009D6F24
	cIGZBuffer *objImg;                    // +0xD8
	uint32_t halfW;                        // +0xDC
	uint32_t height;                       // +0xE0
	std::list<cTabEntryP_009D6F8A> entries;         // +0xE4
	uint32_t gap;                          // +0xE8
	cISelT_009D6F8A *objSel;                   // +0xEC
	int32_t selIndex;                      // +0xF0
	int32_t tabCount;                      // +0xF4
};

class cTabsP_009D6F8A : public cIGZUnknown, public cTabsW_009D6F8A
{
public:
	bool QIP_009D6F8A(uint32_t iid, void **out);    // 0x009D6BDF
	void SetImage_009D6F8A(cIGZSizedT_009D6F8A *obj);        // 0x009D6C36
	void DrawTab(cTabEntryP_009D6F8A *e, bool sel, bool first, bool last);   // 0x009D6F8A
	bool FitsP_009D6F8A(cObjMeasT_009D6F8A *obj);            // 0x009D736D
	bool DistributeP_009D6F8A();                    // 0x009D73F8
	bool AddTabP_009D6F8A(cIGZString *text, int32_t id);   // 0x009D7C19
	cTabsP_009D6F8A *DelDtorP_009D6F8A(uint32_t flags);      // 0x009D7B87
	int32_t TotalWidthP_009D6F8A();                 // 0x009D71E4 (integrated as cTabsF31)
};

__declspec(selectany) extern const int kMinPadP = 4;

// ---- f147: the second window of the family (cTabsB in GZWinTabs.cpp; ctor 0x9D77CA)
class cIQ10_009D6F8A : public Fill<0x28 / 4> { public: virtual void m28_009D6F8A(cIGZSizedT_009D6F8A *obj) = 0; };
class cIQ12_009D6F8A : public Fill<0x30 / 4> { public: virtual void m30_009D6F8A() = 0; };
class cIChildQ_009D6F8A : public Fill<7>
{
public:
	virtual void m1c_009D6F8A() = 0;
	virtual void s20_009D6F8A() = 0;
	virtual bool m24_009D6F8A(uint32_t a) = 0;
	virtual bool m28_009D6F8A(uint32_t a) = 0;
	virtual bool m2c_009D6F8A(uint32_t a) = 0;
	virtual bool m30_009D6F8A(uint32_t a) = 0;
};
struct cChildQ_009D6F8A : public cIChildQ_009D6F8A { cGZWin w; };
struct cIWSvc147_009D6F8A;
cIWSvc147_009D6F8A *GetSvc913d22_009D6F8A();   // 0x00913D22
struct cPtrListT_009D6F8A { void RemoveT_009D6F8A(cChildQ_009D6F8A *const &p); void PushFrontT_009D6F8A(cChildQ_009D6F8A *const &p); };   // 0x92F4D7, 0x9D74D9

class cQW_009D6F8A : public cGZWin
{
public:
	bool InitQ_009D6F8A();                          // 0x009D6CF6
	bool LayoutQ_009D6F8A();                        // 0x009D7459
	bool OnClickQ_009D6F8A(int32_t x, int32_t y, uint32_t flags);   // 0x009D74F5
	std::list<cTabEntryP_009D6F8A> texts;           // +0xD8
	std::list<cChildQ_009D6F8A *> objs;             // +0xDC
	cIGZSizedT_009D6F8A *objE0;                     // +0xE0
	cIGZBuffer *objImg;                    // +0xE4
	uint32_t halfW;                        // +0xE8
	uint32_t height;                       // +0xEC
	bool dirty;                            // +0xF0
	int32_t count;                         // +0xF4 (named gap/count below by use)
};

class cQP_009D6F8A : public cIGZUnknown, public cQW_009D6F8A
{
public:
	bool CallFirst9_009D6F8A(uint32_t a);           // 0x009D725D
	bool RemoveBy30_009D6F8A(uint32_t a);           // 0x009D75BB
	bool RemoveBy2C_009D6F8A(uint32_t a);           // 0x009D762C
	bool AddText_009D6F8A(cIGZString *text, int32_t id);   // 0x009D7D14
	void DtorBodyQ_009D6F8A();                      // 0x009D7BD5
};

#pragma code_seg(".text$009D6F8A")
void cTabsP_009D6F8A::DrawTab(cTabEntryP_009D6F8A *e, bool sel, bool first, bool last)
{
    int32_t offL = 0;
    int32_t offR = 0;
    int32_t a = halfW >> 3;
    int32_t pad = std::max(kMinPadP, a);
    if (sel)
    {
        if (!first)
            offL = -2;
        if (!last)
            offR += 2;
    }
    const cRZRect *er = &e->rect;
    cRZRect r1_009D6F8A(0, 0, pad, height);
    cRZRect r2_009D6F8A(offL + er->left, 0, er->left + pad + offL, height);
    if (sel)
    {
        r1_009D6F8A.left = halfW;
        r1_009D6F8A.right = halfW + pad;
    }
    r2_009D6F8A.Offset(rect24.left, rect24.top);
    member6C->Blt(objImg, r1_009D6F8A, r2_009D6F8A);
    r1_009D6F8A.left += pad;
    r1_009D6F8A.right += pad;
    r2_009D6F8A.Set(er->left + pad + offL, 0, offR - pad + e->rect.right, height);
    r2_009D6F8A.Offset(rect24.left, rect24.top);
    member6C->BltTiled(objImg, r1_009D6F8A, r2_009D6F8A, 0, 0);
    int32_t w = halfW - pad * 2;
    r1_009D6F8A.left += w;
    r1_009D6F8A.right += w;
    r2_009D6F8A.Set(e->rect.right - pad + offR, 0, e->rect.right + offR, height);
    r2_009D6F8A.Offset(rect24.left, rect24.top);
    member6C->Blt(objImg, r1_009D6F8A, r2_009D6F8A);
    if (objSel)
    {
        cRZRect r3 = *er;
        r3.top += (r3.bottom - r3.top - objSel->m94(0, 0)) / 2;
        r3.Offset(rect24.left, rect24.top);
        objSel->mD0(member68, &r3, e->text.data(), e->text.size(), 1, 0x8000000, 0x8000000, 0, 0);
    }
}
#pragma code_seg()
// submitted: f1-f; model claude-fable-5-2
