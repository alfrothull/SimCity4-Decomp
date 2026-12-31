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

class cIGZIcon : public cIGZUnknown
{
public:
	virtual cIGZWin *GetWin() = 0;   // slot 3
};

class cIVoiceI : public cIGZUnknown
{
};

// (a service with a lookup in slot 5 and a voice factory in slot 7)
class cIGZService22C2EB1F : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void *GetObj(uint32_t id) = 0;   // slot 5
	virtual void Unused06() = 0;
	virtual cIVoiceI *GetVoice(uint32_t id) = 0;   // slot 7
};
typedef cRZSysServPtrGame<cIGZService22C2EB1F, 0x22C2EB1F, 0xC2C2EB0F> cSvc22C2Ptr;   // 0x007B2480

// (an auto-reference whose assignment is out of line: 0x005447B0)
class cAutoRefV
{
public:
	cAutoRefV() : p(0) {}
	cAutoRefV &operator=(cIVoiceI *q);
	~cAutoRefV()
	{
		if (p)
			p->Release();
	}
	cIVoiceI *p;
};

// ---- f7: a popup-menu-like window (name inferred: "cGZWinItems"): a cGZWin (+0,
// vtable 0xAE3508) plus an interface at +0xD8 (vtable 0xAE3420, 57 slots), with
// a vector of 0x30-byte items at +0x18C. Offsets are absolute.
class cIGZItemsI : public cIGZUnknown
{
public:
	virtual void S03() = 0;
	virtual void S04() = 0;
	virtual void ClearItems() = 0;
	virtual bool AddItem(const cIGZString &text, cIGZIcon *icon) = 0;
	virtual bool SetSel(int32_t idx, bool notify) = 0;
	virtual void S08() = 0;
	virtual bool Layout() = 0;
	virtual bool Relayout() = 0;
	virtual int32_t GetCount() = 0;
	virtual int32_t HitTest(int32_t x, int32_t z) = 0;
	virtual void SetItemEnabled(int32_t idx, bool value) = 0;
	virtual float GetF160() = 0;
	virtual float GetF164() = 0;
	virtual void S16() = 0;
	virtual void SetI15C(int32_t v) = 0;
	virtual void S18() = 0;
	virtual void S19() = 0;
	virtual void S20() = 0;
	virtual void S21() = 0;
	virtual void S22() = 0;
	virtual void S23() = 0;
	virtual void S24() = 0;
	virtual void S25() = 0;
	virtual void S26() = 0;
	virtual void S27() = 0;
	virtual void S28() = 0;
	virtual void S29() = 0;
	virtual int32_t GetCenterX() = 0;
	virtual int32_t GetCenterY() = 0;
	virtual void S32() = 0;
	virtual void S33() = 0;
	virtual void S34() = 0;
	virtual void S35(void *p) = 0;
	virtual void S36() = 0;
	virtual void SetColE0(uint8_t r, uint8_t g, uint8_t b) = 0;
	virtual void S38() = 0;
	virtual void SetColE4(uint8_t r, uint8_t g, uint8_t b) = 0;
	virtual void S40() = 0;
	virtual void SetColE8(uint8_t r, uint8_t g, uint8_t b) = 0;
	virtual void S42() = 0;
	virtual void SetI158(int32_t v) = 0;
	virtual void SetI168(int32_t v) = 0;
	virtual void SetI16C(int32_t v) = 0;
	virtual void SetArea(int32_t l, int32_t t, int32_t r, int32_t b) = 0;
	virtual int32_t S47(int32_t a, int32_t b, int32_t c, int32_t d) = 0;
	virtual void S48(int32_t a, int32_t b, int32_t c, int32_t d) = 0;
	virtual int32_t S49() = 0;
	virtual void S50() = 0;
	virtual void S51(int32_t a, int32_t b, int32_t c, int32_t d) = 0;
	virtual void S52() = 0;
	virtual void SetSizes(int32_t a, int32_t b) = 0;
	virtual void SendNotify(int32_t arg) = 0;
	virtual void SendNotifyCur() = 0;
	virtual bool SetObj188(cIGZUnknown *o) = 0;
};

// (an auto-reference with out-of-line members, as in the original)
class cAutoRefI
{
public:
	cAutoRefI() : p(0) {}
	cAutoRefI(cIGZIcon *q);   // 0x004F20C0
	cAutoRefI(const cAutoRefI &o);   // 0x004E4BB0
	cAutoRefI &operator=(const cAutoRefI &o);   // 0x00997392
	~cAutoRefI()
	{
		if (p)
			p->Release();
	}
	cIGZIcon *p;
};

struct cItemI
{
	cItemI(const cIGZString &t, cIGZIcon *i);   // 0x009D57DF
	cItemI(const cItemI &o);   // 0x009D582B
	cItemI &operator=(const cItemI &o);   // 0x009D58C5
	~cItemI();   // 0x009D5814
	cRZString text;       // +0
	cAutoRefI icon;       // +0x14
	bool enabled;         // +0x18
	float f1C;
	int32_t f20, f24, f28, f2C;
};

class cIGZFont_009D5990 : public cIGZUnknown
{
public:
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5_009D5990() = 0;
	virtual void S6_009D5990() = 0;
	virtual void S7_009D5990() = 0;
	virtual void S8() = 0;
	virtual void S9_009D5990() = 0;
	virtual void S10_009D5990() = 0;
	virtual void S11_009D5990() = 0;
	virtual uint32_t GetCol_009D5990() = 0;   // 12
	virtual void S13_009D5990() = 0;
	virtual void SetCol_009D5990(uint32_t a, uint32_t mask) = 0;   // 14
	virtual void S15_009D5990() = 0;
	virtual void S16() = 0;
	virtual void S17_009D5990() = 0;
	virtual void S18() = 0;
	virtual void S19() = 0;
	virtual void S20() = 0;
	virtual void S21() = 0;
	virtual void S22() = 0;
	virtual void S23() = 0;
	virtual void S24() = 0;
	virtual void S25() = 0;
	virtual void S26() = 0;
	virtual void S27() = 0;
	virtual void S28() = 0;
	virtual void S29() = 0;
	virtual void S30_009D5990() = 0;
	virtual void S31_009D5990() = 0;
	virtual void S32() = 0;
	virtual void S33() = 0;
	virtual void S34() = 0;
	virtual void S35() = 0;
	virtual void S36() = 0;
	virtual void S37_009D5990() = 0;
	virtual void S38() = 0;
	virtual void S39_009D5990() = 0;
	virtual void S40() = 0;
	virtual void S41_009D5990() = 0;
	virtual void S42() = 0;
	virtual void S43_009D5990() = 0;
	virtual void S44_009D5990() = 0;
	virtual void S45_009D5990() = 0;
	virtual void S46_009D5990() = 0;
	virtual void S47() = 0;
	virtual void S48() = 0;
	virtual void S49() = 0;
	virtual void S50() = 0;
	virtual void Draw_009D5990(cIGZBuffer *buf, int32_t x, int32_t y, uint32_t a0, uint32_t a2, uint32_t m1, uint32_t m2, uint32_t z0, uint32_t z1) = 0;   // 51
};
class cIMeasureI_009D5990 : public cIGZUnknown
{
public:
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5_009D5990() = 0;
	virtual void S6_009D5990(void *items, int32_t idx, const void *item, int32_t *w, int32_t *h) = 0;
	virtual void S7_009D5990() = 0; virtual void S8() = 0;
	virtual void S9_009D5990(void *items, const void *item, int32_t *w, int32_t *h) = 0;
};

struct V3I_009D5990 { void *a, *b, *c; void Clear() { a = 0; b = 0; c = 0; } };
template<class T> __forceinline void Z3_009D5990(T *v) { v[0] = 0; v[1] = 0; v[2] = 0; }

class cGZWinItems : public cGZWin, public cIGZItemsI
{
public:
	cGZWinItems();
	virtual ~cGZWinItems();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool GZPaint();
	virtual bool GZOnCharacter(uint8_t character);
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseDownR(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpR(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual void DrawLabelFrame(uint32_t color, int32_t x, int32_t y, int32_t w, int32_t h);   // slot 151, 0x009D4720
	virtual void DrawFramedLabel(const char *text, int32_t item, int32_t length, cIGZFont_009D5990 *font, uint32_t textColor, uint32_t frameColor, int32_t x, int32_t y, int32_t w, int32_t h);   // slot 152, 0x009D4899
	virtual void S03();
	virtual void S04();
	virtual void ClearItems();
	virtual bool AddItem(const cIGZString &text, cIGZIcon *icon);
	virtual bool SetSel(int32_t idx, bool notify);
	virtual void S08();
	virtual bool Layout();
	virtual bool Relayout();
	virtual int32_t GetCount();
	virtual int32_t HitTest(int32_t x, int32_t z);
	virtual void SetItemEnabled(int32_t idx, bool value);
	virtual float GetF160();
	virtual float GetF164();
	virtual void S16();
	virtual void SetI15C(int32_t v);
	virtual void S18();
	virtual void S19();
	virtual void S20();
	virtual void S21();
	virtual void S22();
	virtual void S23();
	virtual void S24();
	virtual void S25();
	virtual void S26();
	virtual void S27();
	virtual void S28();
	virtual void S29();
	virtual int32_t GetCenterX();
	virtual int32_t GetCenterY();
	virtual void S32();
	virtual void S33();
	virtual void S34();
	virtual void S35(void *p);
	virtual void S36();
	virtual void SetColE0(uint8_t r, uint8_t g, uint8_t b);
	virtual void S38();
	virtual void SetColE4(uint8_t r, uint8_t g, uint8_t b);
	virtual void S40();
	virtual void SetColE8(uint8_t r, uint8_t g, uint8_t b);
	virtual void S42();
	virtual void SetI158(int32_t v);
	virtual void SetI168(int32_t v);
	virtual void SetI16C(int32_t v);
	virtual void SetArea(int32_t l, int32_t t, int32_t r, int32_t b);
	virtual int32_t S47(int32_t a, int32_t b, int32_t c, int32_t d);
	virtual void S48(int32_t a, int32_t b, int32_t c, int32_t d);
	virtual int32_t S49();
	virtual void S50();
	virtual void S51(int32_t a, int32_t b, int32_t c, int32_t d);
	virtual void S52();
	virtual void SetSizes(int32_t a, int32_t b);
	virtual void SendNotify(int32_t arg);
	virtual void SendNotifyCur();
	virtual bool SetObj188(cIGZUnknown *o);
	int32_t sel;   // +0xDC
	int32_t colE0, colE4, colE8;    // +0xE0
	cAutoRefV voiceEC, voiceF0;   // +0xEC
	cRZString textF4;               // +0xF4
	int32_t i108, i10C, i110, i114, i118, i11C, i120, i124, i128;
	int32_t i12C, i130, i134, i138, i13C, i140, i144;
	bool b148, b149, b14A;
	int32_t i14C;
	bool b150, b151;
	int32_t i154, i158, i15C;
	float f160, f164;
	int32_t i168, i16C, i170, i174, i178, i17C, i180;
	bool b184;
	cIGZUnknown *obj188;
	union { cItemI *itemsRaw[3]; V3I_009D5990 itemsV; };   // +0x18C (a std::vector<cItemI>, set up by hand)
	int32_t Cnt() { return (cItemI *)itemsRaw[1] - (cItemI *)itemsRaw[0]; }
	std::vector<cItemI> &Items() { return *reinterpret_cast<std::vector<cItemI> *>(itemsRaw); }
};

#pragma code_seg(".text$009D5990")
cGZWinItems::cGZWinItems() : sel(-1), colE0(0), colE4(0), colE8(0)
{
	f160 = 0;
	i16C = 1;
	f164 = 0;
	i178 = 1;
	i108 = 0;
	i10C = 0;
	i110 = 0;
	i114 = 0;
	i118 = 0;
	i11C = 0;
	i120 = 0;
	i124 = 0;
	i128 = 0;
	i12C = 0;
	i130 = 0;
	i134 = 0;
	i138 = 0;
	i13C = 0;
	i140 = 0;
	i144 = 0;
	b148 = false;
	b149 = false;
	b14A = false;
	i14C = 0;
	b151 = false;
	i154 = 0;
	i158 = 0;
	i15C = 0;
	i170 = 0;
	i174 = 0;
	b184 = false;
	obj188 = 0;
	i168 = 8;
	itemsV.Clear();
	i17C = 40;
	i180 = 20;
}


#pragma code_seg()
// submitted: e3-b; model claude-fable-5-2
