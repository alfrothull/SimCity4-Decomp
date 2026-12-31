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

// ---- f152: the two tab-strip window classes (iface at +0, cGZWin at +4).
// Class names are inferred. Out-of-line members of std::list<entry> are
// bound by address.
struct cTabEntry152_009D7858 { cRZString text; int32_t a14, a18, a1C, a20, id; };
typedef std::list<cTabEntry152_009D7858> cTabList152_009D7858;   // base constructor 0x009D72C2, destructor 0x009D7712

// iface of the first class (vtable 0xAE3A84, 13 slots)
class cIGZTabsA152_009D7858 : public cIGZUnknown
{
public:
	virtual void T3() = 0;
	virtual bool AddTab(const cTabEntry152_009D7858 *entry, int32_t id) = 0;   // +0x10
	virtual void Layout() = 0;                                         // +0x14
	virtual void SetFont(void *font) = 0;                              // +0x18
	virtual void T7() = 0; virtual void T8() = 0;
	virtual void T9_009D7858() = 0; virtual void T10_009D7858() = 0; virtual void T11_009D7858() = 0;
	virtual void T12_009D7858() = 0;
};

class cTabStrip152_009D7858 : public cIGZTabsA152_009D7858, public cGZWin
{
public:
	cTabStrip152_009D7858();
	void SetImage(void *image);   // 0x009D6C36
	virtual void T3();
	virtual bool AddTab(const cTabEntry152_009D7858 *entry, int32_t id);
	virtual void Layout();
	virtual void SetFont(void *font);
	virtual void T7(); virtual void T8();
	virtual void T9_009D7858(); virtual void T10_009D7858(); virtual void T11_009D7858();
	virtual void T12_009D7858();
// vtable 00AE3B28: 151 slots
	virtual bool QueryInterface(uint32_t iid, void **outPtr);  // [0] 009D6BDF thunk -4 cTabsP::QIP
	virtual uint32_t AddRef();  // [1] 009D6090 thunk -4 cGZWinBtn::AddRef; cGZTicker::AddRef; cGZWinB::AddRef
	virtual uint32_t Release();  // [2] 009D6098 thunk -4 cGZWinBtn::Release; cGZTicker::Release; cGZWinB::Release
	virtual bool Init();  // [4] 009D6E93 cTabsW::InitP
	virtual bool Shutdown();  // [5] 009D6C01 cTabsC::Shutdown
	virtual bool GZPaint();  // [88] 009D72DD cTabsW::PlotP
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);  // [134] 009D6F24 cTabsW::MouseDownP
	virtual ~cTabStrip152_009D7858();  // [148] 009D7B87 thunk -4 cTabsP::DelDtorP

protected:
	cIGZUnknown *objImg;     // +0xDC
	uint32_t halfW;          // +0xE0
	uint32_t height;         // +0xE4
	cTabList152_009D7858 entries;     // +0xE8
	int32_t gap;             // +0xEC
	void *objSel;            // +0xF0
	int32_t selIndex;        // +0xF4
	int32_t tabCount;        // +0xF8
};

inline cTabStrip152_009D7858::~cTabStrip152_009D7858() {}

// ---- second class: lists at +0xDC (entries) and +0xE0 (pointers)
class cTabStrip152_009D7858;
// (elements are interface pointers: push_back gets a converted temporary)
typedef std::list<cIGZTabsA152_009D7858 *> cPtrList152_009D7858;   // clear 0x009A841F, push_back 0x008F6E80

class cIGZFontMeasure_009D7858 : public cIGZUnknown   // TODO(layout): only the slot used here
{
public:
	virtual void vfn_0x0c_009D7858(); virtual void vfn_0x10_009D7858(); virtual void vfn_0x14_009D7858(); virtual void vfn_0x18_009D7858();
	virtual void vfn_0x1c_009D7858(); virtual void vfn_0x20_009D7858(); virtual void vfn_0x24_009D7858(); virtual void vfn_0x28_009D7858();
	virtual void vfn_0x2c_009D7858(); virtual void vfn_0x30_009D7858(); virtual void vfn_0x34_009D7858(); virtual void vfn_0x38_009D7858();
	virtual void vfn_0x3c_009D7858(); virtual void vfn_0x40_009D7858(); virtual void vfn_0x44_009D7858(); virtual void vfn_0x48_009D7858();
	virtual void vfn_0x4c_009D7858(); virtual void vfn_0x50_009D7858(); virtual void vfn_0x54_009D7858(); virtual void vfn_0x58_009D7858();
	virtual void vfn_0x5c_009D7858(); virtual void vfn_0x60_009D7858(); virtual void vfn_0x64_009D7858(); virtual void vfn_0x68_009D7858();
	virtual void vfn_0x6c_009D7858(); virtual void vfn_0x70_009D7858(); virtual void vfn_0x74_009D7858(); virtual void vfn_0x78_009D7858();
	virtual void vfn_0x7c_009D7858(); virtual void vfn_0x80_009D7858(); virtual void vfn_0x84_009D7858(); virtual void vfn_0x88_009D7858();
	virtual void vfn_0x8c_009D7858(); virtual void vfn_0x90_009D7858(); virtual void vfn_0x94_009D7858(); virtual void vfn_0x98_009D7858();
	virtual void vfn_0x9c_009D7858(); virtual void vfn_0xa0_009D7858(); virtual void vfn_0xa4_009D7858(); virtual void vfn_0xa8_009D7858();
	virtual void vfn_0xac_009D7858(); virtual void vfn_0xb0_009D7858(); virtual void vfn_0xb4_009D7858(); virtual void vfn_0xb8_009D7858();
	virtual void vfn_0xbc_009D7858();
	virtual int32_t GetTextWidth(const char *text, uint32_t length);   // +0xC0
};

class cIGZTabsB152_009D7858 : public cIGZUnknown
{
public:
	virtual void T3() = 0; virtual void T4() = 0; virtual void T5() = 0;
	virtual void T6() = 0; virtual void T7() = 0; virtual void T8() = 0;
	virtual void T9_009D7858() = 0; virtual void T10_009D7858() = 0; virtual void T11_009D7858() = 0;
	virtual bool RecalcTabs() = 0; virtual void T13_009D7858() = 0; virtual void T14_009D7858() = 0;
};

class cTabWin2_152_009D7858 : public cIGZTabsB152_009D7858, public cGZWin
{
public:
	cTabWin2_152_009D7858();
	virtual void T3(); virtual void T4(); virtual void T5();
	virtual void T6(); virtual void T7(); virtual void T8();
	virtual void T9_009D7858(); virtual void T10_009D7858(); virtual void T11_009D7858();
	virtual bool RecalcTabs(); virtual void T13_009D7858(); virtual void T14_009D7858();
// vtable 00AE3D88: 151 slots
	virtual bool QueryInterface(uint32_t iid, void **outPtr);  // [0] 009D6CD4 thunk -4 cGZWinI::QueryInterface
	virtual uint32_t AddRef();  // [1] 009D6090 thunk -4 cGZWinBtn::AddRef; cGZTicker::AddRef; cGZWinB::AddRef
	virtual uint32_t Release();  // [2] 009D6098 thunk -4 cGZWinBtn::Release; cGZTicker::Release; cGZWinB::Release
	virtual bool Init();  // [4] 009D6CF6 cQW::InitQ
	virtual bool Shutdown();  // [5] 009D6D9C cGZWinI::Shutdown
	virtual bool GZPaint();  // [88] 009D7459
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);  // [134] 009D74F5
protected:
	cTabList152_009D7858 texts;       // +0xDC
	cPtrList152_009D7858 objs;        // +0xE0
	cIGZFontMeasure_009D7858 *font;   // +0xE4
	void *objE8;             // +0xE8
	uint32_t uEC;            // +0xEC
	uint32_t uF0;            // +0xF0
	bool dirty;              // +0xF4
	uint32_t uF8;            // +0xF8
};

#pragma code_seg()

extern "C" double __cdecl ceil(double x);
static const int32_t kMinTabGap = 4;   // 0x00AE3A80
#pragma code_seg(".text$009D7858")
// Rebuilds the tab strips: one strip per row of tabs, more when a tab does not fit.
bool cTabWin2_152_009D7858::RecalcTabs()
{
	if (dirty)
	{
		if (!IsInitialized())
			return false;
		for (cPtrList152_009D7858::iterator it = objs.begin(); it != objs.end(); ++it)
		{
			cTabStrip152_009D7858 *strip = static_cast<cTabStrip152_009D7858 *>(*it);
			strip->Shutdown();
			ChildDelete(strip);
		}
		objs.clear();
		uF8 = 0;
		int32_t total = 0;
		int32_t widest = 0;
		for (cTabList152_009D7858::iterator tab = texts.begin(); tab != texts.end(); ++tab)
		{
			const char *text = tab->text.data();   // (read before the end pointer and reused for the length)
			int32_t width = font->GetTextWidth(text, tab->text.size());
			width += std::max(kMinTabGap, (int32_t)(uEC >> 3)) * 2 + 10;
			if (widest < width)
				widest = width;
			total += width;
		}
		if (total < 0)
			return false;
		if (widest > GetW())
			return false;
		int32_t rows = (int32_t)ceil((float)total / GetW());
		if (rows < 1)
			rows = 1;
		for (; rows > 0; rows--)
		{
			cTabStrip152_009D7858 *strip = new cTabStrip152_009D7858;
			static_cast<cIGZTabsA152_009D7858 *>(strip)->AddRef();
			strip->SetFont(font);
			strip->SetImage(objE8);
			strip->SetArea(0, 0, GetW(), uF0);
			ChildAdd(strip);
			strip->SetFlag(0x800, true);
			objs.push_back(strip);
			uF8++;
			static_cast<cIGZTabsA152_009D7858 *>(strip)->Release();
		}
		cPtrList152_009D7858::iterator strip = objs.begin();
		for (cTabList152_009D7858::iterator tab = texts.begin(); tab != texts.end(); ++tab)
		{
			if (strip == objs.end())
				strip = objs.begin();
			const cTabEntry152_009D7858 &entry = *tab;   // (the id is read through the entry pointer that is passed)
			while (!(*strip)->AddTab(&entry, entry.id))
			{
				++strip;
				if (strip == objs.end())
				{
					cTabStrip152_009D7858 *newStrip = new cTabStrip152_009D7858;
					newStrip->SetFont(font);
					newStrip->SetImage(objE8);
					newStrip->SetArea(0, 0, GetW(), uF0);
					ChildAdd(newStrip);
					objs.push_back(newStrip);
					uF8++;
					strip = objs.begin();
				}
			}
			++strip;   // the next tab goes to the next row
		}
		for (cPtrList152_009D7858::iterator strip = objs.begin(); strip != objs.end(); ++strip)
			(*strip)->Layout();
		SetH((uF0 - 4) * uF8 + 4);
		InvalidateSelfAndParents();
		dirty = false;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
