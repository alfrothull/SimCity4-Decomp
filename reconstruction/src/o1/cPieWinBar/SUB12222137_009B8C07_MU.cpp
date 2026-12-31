// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include <float.h>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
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

#pragma warning(disable: 4716)

// ---- cGZWinPie_009B8C07 (provisional name): the family of windows behind the vtables
// 0xADE188 / 0xADE648 / 0xADEA90 / 0xADEEC0 / 0xADF2E8. cGZWin first, with the
// interface cIGZWinPie_009B8C07 (iid 0x02CF2351) at +0xD8. The interface methods are numbered
// by vtable slot; members are named by their offset from the interface.

class cPieShape_009B8C07;
class cHtmlCell_009B8C07;
struct cPieRect_009B8C07 : cRZRect { cPieRect_009B8C07(); };   // 0x00441A50
extern const float gFloatMin_009B8C07;   // 0x00A81054
extern const float gFloatUnset_009B8C07;   // 0x00B17C1C
class cIGZPieCanvas_009B8C07 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual bool Lock(uint32_t flag) = 0;     // 6
	virtual void Unlock(uint32_t flag) = 0;   // 7
	virtual bool IsLocked() = 0;              // 8
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0; virtual void Unused17() = 0;
	virtual void Slot18(uint32_t a, const cRZRect *r) = 0;   // 0x48
	virtual void Unused19() = 0; virtual void Unused20() = 0; virtual void Unused21() = 0;
	virtual void Unused22() = 0; virtual void Unused23() = 0; virtual void Unused24() = 0;
	virtual void Unused25() = 0; virtual void Unused26() = 0; virtual void Unused27() = 0;
	virtual bool Slot28(int32_t a, int32_t b, int32_t c, int32_t d, cIGZUnknown *e, int32_t f) = 0;   // 0x70
	virtual bool Slot29_009B8C07(cIGZUnknown *bmp, const cRZRect *src, const cRZRect *dst, int32_t d) = 0;   // 0x74
};

class cIGZWinPie_009B8C07 : public cIGZUnknown
{
public:
	virtual void SetByte54_009B8C07(uint8_t v) = 0;   // 3
	virtual void SetByte55_009B8C07(uint8_t v) = 0;   // 4
	virtual void SetInt50_009B8C07(int32_t v) = 0;   // 5
	virtual void SetInt58_009B8C07(int32_t v) = 0;   // 6
	virtual void SetObject6C_009B8C07(cIGZUnknown *obj) = 0;   // 7
	virtual void SetBytes64_5C_009B8C07(uint8_t a, uint8_t b) = 0;   // 8
	virtual void SetInt68_009B8C07(int32_t v) = 0;   // 9
	virtual void SetInt60_009B8C07(int32_t v) = 0;   // 10
	virtual void SetObject70_009B8C07(cIGZUnknown *obj) = 0;   // 11
	virtual void SetRect08_009B8C07(const cRZRect *rect) = 0;   // 12
	virtual void GetRect08_009B8C07(cRZRect *rect) = 0;   // 13
	virtual void Refresh_009B8C07(cIGZPieCanvas_009B8C07 *win) = 0;   // 14
	virtual void SetFloat84_009B8C07(int32_t i, float v) = 0;   // 15
	virtual void SetFloat8C_009B8C07(int32_t i, float v) = 0;   // 16
	virtual void SetInt0C4_009B8C07(int32_t i, int32_t v) = 0;   // 17
	virtual void Slot18() = 0;   // 18
	virtual void Slot19() = 0;   // 19
	virtual void SetRectF4_009B8C07(int32_t i, const cRZRect *rect) = 0;   // 20
	virtual void SetObject11C_009B8C07(int32_t i, cIGZUnknown *obj, int32_t v) = 0;   // 21
	virtual void SetInt13C_009B8C07(int32_t i, int32_t v) = 0;   // 22
	virtual void SetFlag75_009B8C07(int32_t i, int32_t v) = 0;   // 23
	virtual void SetFloat94_009B8C07(int32_t i, float v) = 0;   // 24
	virtual void Slot25(int32_t i, uint32_t n, bool flag) = 0;   // 25
	virtual void SetFlag79_009B8C07(int32_t i, int32_t v) = 0;   // 26
	virtual void SetByteA4_009B8C07(int32_t i, int32_t v) = 0;   // 27
	virtual void SetIntA8_009B8C07(int32_t i, int32_t v) = 0;   // 28
	virtual void SetObject12C_009B8C07(int32_t i, cIGZUnknown *obj, int32_t v) = 0;   // 29
	virtual void SetFlag7D_009B8C07(int32_t i, int32_t v) = 0;   // 30
	virtual void SetIntB8_009B8C07(int32_t v) = 0;   // 31
	virtual void SetFlag77_009B8C07(int32_t i, int32_t v) = 0;   // 32
	virtual void SetFloat9C_009B8C07(int32_t i, float v) = 0;   // 33
	virtual void Slot34(int32_t i, uint32_t n, bool flag) = 0;   // 34
	virtual void SetFlag7B_009B8C07(int32_t i, int32_t v) = 0;   // 35
	virtual void SetIntB0_009B8C07(int32_t i, int32_t v) = 0;   // 36
	virtual void Slot37_009B8C07() = 0;   // 37
	virtual void SetRect30_009B8C07(const cRZRect *rect) = 0;   // 38
	virtual void SetObject40_009B8C07(cIGZUnknown *obj, int32_t v) = 0;   // 39
	virtual void Slot40_009B8C07() = 0;   // 40
	virtual bool Slot41_009B8C07(uint32_t n) = 0;   // 41
	virtual void Slot42_009B8C07() = 0;   // 42
	virtual bool Slot43_009B8C07(cIGZPieCanvas_009B8C07 *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f) = 0;   // 43
	virtual void Slot44_009B8C07(cIGZPieCanvas_009B8C07 *c, const cRZRect *r, int32_t v, int32_t f) = 0;   // 44
	virtual void Slot45_009B8C07() = 0;   // 45
	virtual bool Slot46(cIGZUnknown *bmp, cIGZPieCanvas_009B8C07 *c, const cRZRect *src, const cRZRect *dst) = 0;   // 46
	virtual void Slot47(cPieShape_009B8C07 *shape) = 0;   // 47
	virtual void Slot48() = 0;   // 48
	virtual void Slot49() = 0;   // 49
	virtual cPieShape_009B8C07 *Slot50() = 0;   // 50
	virtual cPieShape_009B8C07 *Slot51_009B8C07() = 0;   // 51
	virtual cPieShape_009B8C07 *Slot52_009B8C07() = 0;   // 52
	virtual cPieShape_009B8C07 *Slot53_009B8C07() = 0;   // 53
	virtual cGZWin *Slot54_009B8C07() = 0;   // 54
};

class cIGZPieFont_009B8C07 : public cIGZUnknown
{
public:
	virtual void U03() = 0; virtual void U04() = 0; virtual void U05() = 0; virtual void U06() = 0;
	virtual void U07() = 0; virtual void U08() = 0; virtual void U09() = 0; virtual void U10() = 0;
	virtual void U11() = 0; virtual void U12() = 0; virtual void U13() = 0; virtual void U14() = 0;
	virtual void U15() = 0; virtual void U16() = 0; virtual void U17() = 0; virtual void U18() = 0;
	virtual void U19() = 0; virtual void U20() = 0; virtual void U21() = 0; virtual void U22() = 0;
	virtual void U23() = 0; virtual void U24() = 0; virtual void U25() = 0; virtual void U26() = 0;
	virtual void U27() = 0; virtual void U28() = 0; virtual void U29() = 0; virtual void U30() = 0;
	virtual void U31() = 0; virtual void U32() = 0; virtual void U33() = 0; virtual void U34() = 0;
	virtual void U35_009B8C07() = 0; virtual void U36_009B8C07() = 0;
	virtual int32_t GetHeight(int32_t a, int32_t b) = 0;   // 37
	virtual void U38_009B8C07() = 0; virtual void U39_009B8C07() = 0; virtual void U40_009B8C07() = 0; virtual void U41_009B8C07() = 0;
	virtual void U42_009B8C07() = 0; virtual void U43_009B8C07() = 0; virtual void U44_009B8C07() = 0; virtual void U45_009B8C07() = 0;
	virtual void U46_009B8C07() = 0; virtual void U47_009B8C07() = 0;
	virtual int32_t GetWidth(const char *text, int32_t length) = 0;   // 48
	virtual void U49_009B8C07() = 0; virtual void U50_009B8C07() = 0; virtual void U51_009B8C07() = 0;
	virtual void DrawText(cIGZPieCanvas_009B8C07 *c, cRZRect *r, const char *text, int32_t length, int32_t a,
		int32_t color, int32_t backColor, int32_t d, int32_t e) = 0;   // 52
};

class cGZWinPie_009B8C07 : public cGZWin, public cIGZWinPie_009B8C07
{
public:
	cGZWinPie_009B8C07();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual bool GZPaint();
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZWinPie_009B8C07();
	virtual void V151_009B8C07();   // 151
	virtual void V152_009B8C07(cIGZPieCanvas_009B8C07 *c);   // 152
	virtual void V153_009B8C07(cIGZPieCanvas_009B8C07 *c);   // 153
	virtual void V154_009B8C07(cIGZPieCanvas_009B8C07 *win);   // 154
	virtual void V155_009B8C07(cIGZPieCanvas_009B8C07 *c, int32_t a);   // 155
	virtual void V156(cIGZPieCanvas_009B8C07 *c, int32_t a);   // 156
	virtual void V157_009B8C07(cIGZPieCanvas_009B8C07 *c);   // 157
	virtual void V158_009B8C07(cIGZPieCanvas_009B8C07 *c);   // 158
	virtual void V159_009B8C07(cIGZPieCanvas_009B8C07 *c);   // 159
	virtual int32_t V160_009B8C07(int32_t axis, float v, int32_t flag);   // 160
	virtual float V161_009B8C07(int32_t axis, int32_t v, int32_t flag);   // 161
	virtual int32_t V162_009B8C07(int32_t i, float f);   // 162
	virtual float V163_009B8C07(int32_t i, int32_t v);   // 163
	virtual float V164_009B8C07(int32_t i);   // 164
	virtual float V165_009B8C07(int32_t i);   // 165
	virtual void V166_009B8C07(int32_t i);   // 166
	virtual int32_t V167_009B8C07(int32_t axis, int32_t v);   // 167
	virtual int32_t V168_009B8C07(int32_t axis, int32_t v);   // 168
	virtual int32_t V169_009B8C07(int32_t i);   // 169
	virtual void V170_009B8C07();   // 170
	virtual void V171_009B8C07(cRZRect *rect);   // 171
	virtual void V172_009B8C07(cRZRect *rect);   // 172
	virtual void V173_009B8C07(int32_t i, cRZRect *rect);   // 173
	virtual void V174_009B8C07(int32_t i, float *out);   // 174
	virtual void V175_009B8C07(int32_t i, float *out);   // 175
	virtual void V176_009B8C07(int32_t i, float *out);   // 176
	virtual void V177_009B8C07(int32_t i, float *out);   // 177
	virtual void SetByte54_009B8C07(uint8_t v);
	virtual void SetByte55_009B8C07(uint8_t v);
	virtual void SetInt50_009B8C07(int32_t v);
	virtual void SetInt58_009B8C07(int32_t v);
	virtual void SetObject6C_009B8C07(cIGZUnknown *obj);
	virtual void SetBytes64_5C_009B8C07(uint8_t a, uint8_t b);
	virtual void SetInt68_009B8C07(int32_t v);
	virtual void SetInt60_009B8C07(int32_t v);
	virtual void SetObject70_009B8C07(cIGZUnknown *obj);
	virtual void SetRect08_009B8C07(const cRZRect *rect);
	virtual void GetRect08_009B8C07(cRZRect *rect);
	virtual void Refresh_009B8C07(cIGZPieCanvas_009B8C07 *win);
	virtual void SetFloat84_009B8C07(int32_t i, float v);
	virtual void SetFloat8C_009B8C07(int32_t i, float v);
	virtual void SetInt0C4_009B8C07(int32_t i, int32_t v);
	virtual void Slot18();
	virtual void Slot19();
	virtual void SetRectF4_009B8C07(int32_t i, const cRZRect *rect);
	virtual void SetObject11C_009B8C07(int32_t i, cIGZUnknown *obj, int32_t v);
	virtual void SetInt13C_009B8C07(int32_t i, int32_t v);
	virtual void SetFlag75_009B8C07(int32_t i, int32_t v);
	virtual void SetFloat94_009B8C07(int32_t i, float v);
	virtual void Slot25(int32_t i, uint32_t n, bool flag);
	virtual void SetFlag79_009B8C07(int32_t i, int32_t v);
	virtual void SetByteA4_009B8C07(int32_t i, int32_t v);
	virtual void SetIntA8_009B8C07(int32_t i, int32_t v);
	virtual void SetObject12C_009B8C07(int32_t i, cIGZUnknown *obj, int32_t v);
	virtual void SetFlag7D_009B8C07(int32_t i, int32_t v);
	virtual void SetIntB8_009B8C07(int32_t v);
	virtual void SetFlag77_009B8C07(int32_t i, int32_t v);
	virtual void SetFloat9C_009B8C07(int32_t i, float v);
	virtual void Slot34(int32_t i, uint32_t n, bool flag);
	virtual void SetFlag7B_009B8C07(int32_t i, int32_t v);
	virtual void SetIntB0_009B8C07(int32_t i, int32_t v);
	virtual void Slot37_009B8C07();
	virtual void SetRect30_009B8C07(const cRZRect *rect);
	virtual void SetObject40_009B8C07(cIGZUnknown *obj, int32_t v);
	virtual void Slot40_009B8C07();
	virtual bool Slot41_009B8C07(uint32_t n);
	virtual void Slot42_009B8C07();
	virtual bool Slot43_009B8C07(cIGZPieCanvas_009B8C07 *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f);
	virtual void Slot44_009B8C07(cIGZPieCanvas_009B8C07 *c, const cRZRect *r, int32_t v, int32_t f);
	virtual void Slot45_009B8C07();
	virtual bool Slot46(cIGZUnknown *bmp, cIGZPieCanvas_009B8C07 *c, const cRZRect *src, const cRZRect *dst);
	virtual void Slot47(cPieShape_009B8C07 *shape);
	virtual void Slot48();
	virtual void Slot49();
	virtual cPieShape_009B8C07 *Slot50();
	virtual cPieShape_009B8C07 *Slot51_009B8C07();
	virtual cPieShape_009B8C07 *Slot52_009B8C07();
	virtual cPieShape_009B8C07 *Slot53_009B8C07();
	virtual cGZWin *Slot54_009B8C07();

protected:
	int32_t m04;
	cRZRect rect08;               // +0xE0
	union { uint32_t value18; uint8_t byte18; };             // +0xF0
	cRZString str1C;              // +0xF4
	cRZRect rect30;               // +0x108
	cIGZUnknown *obj40;           // +0x118
	int32_t int44;                // +0x11C
	int32_t int48;                // +0x120
	int32_t m4C;
	int32_t int50;                // +0x128
	uint8_t b54;                     // +0x12C
	uint8_t b55;                     // +0x12D
	uint8_t gap56[2];
	int32_t int58;                // +0x130
	uint8_t b5C;                  // +0x134
	uint8_t gap5D[3];
	int32_t int60;                // +0x138
	uint8_t b64;                  // +0x13C
	uint8_t gap65[3];
	int32_t int68;                // +0x140
	cIGZUnknown *obj6C;           // +0x144
	cIGZUnknown *obj70;           // +0x148
	bool b74;                     // +0x14C
	bool flags75[2];              // +0x14D
	bool flags77[2];              // +0x14F
	bool flags79[2];              // +0x151
	bool flags7B[2];              // +0x153
	bool showLabels[2];           // +0x155
	uint8_t gap7F[1];
	cIGZUnknown *obj80;           // +0x158
	float f84[2];                 // +0x15C
	float f8C[2];                 // +0x164
	float f94[2];                 // +0x16C
	float f9C[2];                 // +0x174
	uint8_t bA4[2];               // +0x17C
	uint8_t gapA6[2];
	int32_t iA8[2];               // +0x180
	int32_t iB0[2];               // +0x188
	int32_t iB8;                  // +0x190
	int32_t mBC, mC0;
	int32_t iC4[2];               // +0x19C
	cRZString strsCC[2];          // +0x1A4
	cPieRect_009B8C07 rectF4[2];           // +0x1CC
	int32_t m114, m118;
	cIGZUnknown *obj11C[2];       // +0x1F4
	int32_t i124[2];              // +0x1FC
	cIGZPieFont_009B8C07 *labelFonts[2];   // +0x204
	int32_t labelColors[2];       // +0x20C (0x80000000 = none set)
	int32_t i13C[2];              // +0x214
	uint32_t g144;
	void *buf148;                 // +0x220
	uint32_t cap14C;              // +0x224
	std::list<cHtmlCell_009B8C07 *> shapes;   // +0x228
};

#include <vector>
#pragma warning(disable: 4355)

// ---- the derived windows of the cGZWinPie_009B8C07 family (names inferred). Each derives from
// cGZWinPie_009B8C07 plus an abstract interface at +0x22C (its own QueryInterface/AddRef/Release,
// own methods, and some that mirror the virtuals of cGZWinPie_009B8C07).
struct cVec148_009B8C07 { cVec148_009B8C07() : a(0), b(0), c(0) {} uint32_t a, b, c; ~cVec148_009B8C07(); };   // 0x00419140

struct cElemB_009B8C07
{
	uint8_t b0;
	int32_t i4;
	uint8_t b8;
	int32_t iC;
	int32_t i10;
	cRZString s;   // +0x14
	cElemB_009B8C07();   // 0x009B74CE
	cElemB_009B8C07 &operator=(const cElemB_009B8C07 &o);   // 0x009B978D
};

// ---- 0x00ADE648
class cPieIfaceC1_009B8C07
{
public:
	cPieIfaceC1_009B8C07() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3_009B8C07() = 0; virtual void C4_009B8C07() = 0; virtual void C5_009B8C07() = 0; virtual void C6_009B8C07() = 0;
	virtual void C7_009B8C07() = 0; virtual void C8_009B8C07() = 0; virtual void C9_009B8C07() = 0; virtual void C10_009B8C07() = 0;
	virtual void C11_009B8C07() = 0; virtual void C12_009B8C07() = 0; virtual void C13_009B8C07() = 0; virtual void C14_009B8C07() = 0;
	virtual void C15_009B8C07() = 0; virtual void C16_009B8C07() = 0; virtual void C17_009B8C07() = 0; virtual void C18_009B8C07() = 0;
	virtual void C19_009B8C07() = 0; virtual void C20_009B8C07() = 0; virtual void C21_009B8C07() = 0; virtual void C22_009B8C07() = 0;
	virtual void C23_009B8C07() = 0; virtual int32_t C24_009B8C07(uint32_t a, uint32_t b) = 0; virtual void C25_009B8C07() = 0; virtual void C26_009B8C07() = 0;
	virtual void C27_009B8C07() = 0; virtual void C28_009B8C07(uint32_t i, cRZRect *r) = 0;
	virtual void Slot40_009B8C07() = 0;   // 29
	virtual void Refresh_009B8C07(cIGZPieCanvas_009B8C07 *win) = 0;   // 30
	virtual void V157_009B8C07(cIGZPieCanvas_009B8C07 *c) = 0;   // 31
	virtual void C32_009B8C07() = 0; virtual void C33_009B8C07() = 0;
	virtual float V164_009B8C07(int32_t i) = 0;   // 34
	virtual float V165_009B8C07(int32_t i) = 0;   // 35
	virtual void C36_009B8C07() = 0; virtual int32_t C37_009B8C07() = 0;
	virtual cGZWin *Slot54_009B8C07() = 0;   // 38
	virtual cIGZWinPie_009B8C07 *GetWinPie_009B8C07() = 0;   // 39
};

class cPieWinBar_009B8C07 : public cGZWinPie_009B8C07, public cPieIfaceC1_009B8C07
{
public:
	cPieWinBar_009B8C07();
	virtual ~cPieWinBar_009B8C07();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V155_009B8C07(cIGZPieCanvas_009B8C07 *c, int32_t a);
	virtual void V156(cIGZPieCanvas_009B8C07 *c, int32_t a);
	virtual void V157_009B8C07(cIGZPieCanvas_009B8C07 *c);
	virtual float V164_009B8C07(int32_t i);
	virtual float V165_009B8C07(int32_t i);
	virtual void Refresh_009B8C07(cIGZPieCanvas_009B8C07 *win);
	virtual void Slot40_009B8C07();
	virtual cGZWin *Slot54_009B8C07();
	virtual void C3_009B8C07(); virtual void C4_009B8C07(); virtual void C5_009B8C07(); virtual void C6_009B8C07();
	virtual void C7_009B8C07(); virtual void C8_009B8C07(); virtual void C9_009B8C07(); virtual void C10_009B8C07();
	virtual void C11_009B8C07(); virtual void C12_009B8C07(); virtual void C13_009B8C07(); virtual void C14_009B8C07();
	virtual void C15_009B8C07(); virtual void C16_009B8C07(); virtual void C17_009B8C07(); virtual void C18_009B8C07();
	virtual void C19_009B8C07(); virtual void C20_009B8C07(); virtual void C21_009B8C07(); virtual void C22_009B8C07();
	virtual void C23_009B8C07(); virtual int32_t C24_009B8C07(uint32_t a, uint32_t b); virtual void C25_009B8C07(); virtual void C26_009B8C07();
	virtual void C27_009B8C07(); virtual void C28_009B8C07(uint32_t i, cRZRect *r);
	virtual void C32_009B8C07(); virtual void C33_009B8C07();
	virtual void C36_009B8C07(); virtual int32_t C37_009B8C07();
	virtual cIGZWinPie_009B8C07 *GetWinPie_009B8C07() { return this; }
	int32_t mode;
	int32_t orientation;
	std::vector<std::vector<float> > rows;   // +0x238
	std::vector<cElemB_009B8C07> elems;   // +0x244
	std::vector<cRZString> labels;   // +0x250
	float f25c, f260, f264;
};

#pragma code_seg(".text$009B8C07")
void cPieWinBar_009B8C07::V156(cIGZPieCanvas_009B8C07 *canvas, int32_t flags)
{
	// (shared by both arms: each has the same slot in the two of them)
	int32_t color, height, margin;
	uint32_t i, count;
	if (orientation == 0)
	{
		if ((flags & 2) && showLabels[1])
			cGZWinPie_009B8C07::V156(canvas, 2);
		if ((flags & 1) && showLabels[0] && rows.size() != 0)
		{
			cIGZPieFont_009B8C07 *font = labelFonts[0];
			if (font)
			{
				color = labelColors[0];
				height = font->GetHeight(0, 0);
				margin = V169_009B8C07(0);
				for (i = 0, count = std::min(rows[0].size(), labels.size()); i < count; ++i)
				{
					const cRZString &label = labels[i];
					if (label.size())
					{
						cRZRect rect;
						C28_009B8C07(i, &rect);
						int32_t width = font->GetWidth(label.c_str(), label.size());
						rect.top = rect08.bottom + margin;
						rect.bottom = rect.top + height;
						rect.left = rect.left + ((rect.right - rect.left) / 2 - width / 2) - 1;
						rect.right = width + rect.left + 2;
						if (color == 0x80000000)
							font->DrawText(canvas, &rect, label.c_str(), label.size(), 1, 0x8000000, 0x8000000, 0, 0);
						else
							font->DrawText(canvas, &rect, label.c_str(), label.size(), 1, color, 0x8000000, 0, 0);
					}
				}
			}
		}
	}
	else if (orientation == 1)
	{
		if ((flags & 1) && showLabels[0])
			cGZWinPie_009B8C07::V156(canvas, 1);
		if ((flags & 2) && showLabels[1] && rows.size() != 0)
		{
			cIGZPieFont_009B8C07 *font = labelFonts[1];
			if (font)
			{
				color = labelColors[1];
				height = font->GetHeight(0, 0);
				margin = V169_009B8C07(1);
				for (i = 0, count = std::min(rows[0].size(), labels.size()); i < count; ++i)
				{
					const cRZString &label = labels[i];
					if (!label.empty())
					{
						cRZRect rect;
						C28_009B8C07(i, &rect);
						int32_t width = font->GetWidth(label.c_str(), label.size());
						rect.right = rect08.left - margin;
						rect.left = rect.right - width;
						rect.top += (rect.bottom - rect.top) / 2 - height / 2;
						rect.bottom = rect.top + height + 1;
						if (color == 0x80000000)
							font->DrawText(canvas, &rect, label.c_str(), label.size(), 1, 0x8000000, 0x8000000, 0, 0);
						else
							font->DrawText(canvas, &rect, label.c_str(), label.size(), 1, color, 0x8000000, 0, 0);
					}
				}
			}
		}
	}
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
