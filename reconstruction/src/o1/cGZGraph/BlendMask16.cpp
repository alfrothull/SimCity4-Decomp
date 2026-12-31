// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include <float.h>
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

#pragma warning(disable: 4716)

// ---- cGZWinPie (provisional name): the family of windows behind the vtables
// 0xADE188 / 0xADE648 / 0xADEA90 / 0xADEEC0 / 0xADF2E8. cGZWin first, with the
// interface cIGZWinPie (iid 0x02CF2351) at +0xD8. The interface methods are numbered
// by vtable slot; members are named by their offset from the interface.

class cPieShape;
class cHtmlCell;
struct cPieRect : cRZRect { cPieRect(); };   // 0x00441A50
extern const float gFloatMin;   // 0x00A81054
extern const float gFloatUnset;   // 0x00B17C1C
class cIGZPieCanvas : public cIGZUnknown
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
	virtual bool Slot29(cIGZUnknown *bmp, const cRZRect *src, const cRZRect *dst, int32_t d) = 0;   // 0x74
};

class cIGZWinPie : public cIGZUnknown
{
public:
	virtual void SetByte54(uint8_t v) = 0;   // 3
	virtual void SetByte55(uint8_t v) = 0;   // 4
	virtual void SetInt50(int32_t v) = 0;   // 5
	virtual void SetInt58(int32_t v) = 0;   // 6
	virtual void SetObject6C(cIGZUnknown *obj) = 0;   // 7
	virtual void SetBytes64_5C(uint8_t a, uint8_t b) = 0;   // 8
	virtual void SetInt68(int32_t v) = 0;   // 9
	virtual void SetInt60(int32_t v) = 0;   // 10
	virtual void SetObject70(cIGZUnknown *obj) = 0;   // 11
	virtual void SetRect08(const cRZRect *rect) = 0;   // 12
	virtual void GetRect08(cRZRect *rect) = 0;   // 13
	virtual void Refresh(cIGZPieCanvas *win) = 0;   // 14
	virtual void SetFloat84(int32_t i, float v) = 0;   // 15
	virtual void SetFloat8C(int32_t i, float v) = 0;   // 16
	virtual void SetInt0C4(int32_t i, int32_t v) = 0;   // 17
	virtual void Slot18() = 0;   // 18
	virtual void Slot19() = 0;   // 19
	virtual void SetRectF4(int32_t i, const cRZRect *rect) = 0;   // 20
	virtual void SetObject11C(int32_t i, cIGZUnknown *obj, int32_t v) = 0;   // 21
	virtual void SetInt13C(int32_t i, int32_t v) = 0;   // 22
	virtual void SetFlag75(int32_t i, int32_t v) = 0;   // 23
	virtual void SetFloat94(int32_t i, float v) = 0;   // 24
	virtual void Slot25(int32_t i, uint32_t n, bool flag) = 0;   // 25
	virtual void SetFlag79(int32_t i, int32_t v) = 0;   // 26
	virtual void SetByteA4(int32_t i, int32_t v) = 0;   // 27
	virtual void SetIntA8(int32_t i, int32_t v) = 0;   // 28
	virtual void SetObject12C(int32_t i, cIGZUnknown *obj, int32_t v) = 0;   // 29
	virtual void SetFlag7D(int32_t i, int32_t v) = 0;   // 30
	virtual void SetIntB8(int32_t v) = 0;   // 31
	virtual void SetFlag77(int32_t i, int32_t v) = 0;   // 32
	virtual void SetFloat9C(int32_t i, float v) = 0;   // 33
	virtual void Slot34(int32_t i, uint32_t n, bool flag) = 0;   // 34
	virtual void SetFlag7B(int32_t i, int32_t v) = 0;   // 35
	virtual void SetIntB0(int32_t i, int32_t v) = 0;   // 36
	virtual void Slot37() = 0;   // 37
	virtual void SetRect30(const cRZRect *rect) = 0;   // 38
	virtual void SetObject40(cIGZUnknown *obj, int32_t v) = 0;   // 39
	virtual void Slot40() = 0;   // 40
	virtual bool Slot41(uint32_t n) = 0;   // 41
	virtual void Slot42() = 0;   // 42
	virtual bool Slot43(cIGZPieCanvas *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f) = 0;   // 43
	virtual void Slot44(cIGZPieCanvas *c, const cRZRect *r, int32_t v, int32_t f) = 0;   // 44
	virtual void Slot45() = 0;   // 45
	virtual bool Slot46(cIGZUnknown *bmp, cIGZPieCanvas *c, const cRZRect *src, const cRZRect *dst) = 0;   // 46
	virtual void Slot47(cPieShape *shape) = 0;   // 47
	virtual void Slot48() = 0;   // 48
	virtual void Slot49() = 0;   // 49
	virtual cPieShape *Slot50() = 0;   // 50
	virtual cPieShape *Slot51() = 0;   // 51
	virtual cPieShape *Slot52() = 0;   // 52
	virtual cPieShape *Slot53() = 0;   // 53
	virtual cGZWin *Slot54() = 0;   // 54
};

class cGZWinPie : public cGZWin, public cIGZWinPie
{
public:
	cGZWinPie();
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
	virtual ~cGZWinPie();
	virtual void V151();   // 151
	virtual void V152(cIGZPieCanvas *c);   // 152
	virtual void V153(cIGZPieCanvas *c);   // 153
	virtual void V154(cIGZPieCanvas *win);   // 154
	virtual void V155(cIGZPieCanvas *c, int32_t a);   // 155
	virtual void V156(cIGZPieCanvas *c, int32_t a);   // 156
	virtual void V157(cIGZPieCanvas *c);   // 157
	virtual void V158(cIGZPieCanvas *c);   // 158
	virtual void V159(cIGZPieCanvas *c);   // 159
	virtual int32_t V160(int32_t axis, float v, int32_t flag);   // 160
	virtual float V161(int32_t axis, int32_t v, int32_t flag);   // 161
	virtual int32_t V162(int32_t i, float f);   // 162
	virtual float V163(int32_t i, int32_t v);   // 163
	virtual float V164(int32_t i);   // 164
	virtual float V165(int32_t i);   // 165
	virtual void V166(int32_t i);   // 166
	virtual int32_t V167(int32_t axis, int32_t v);   // 167
	virtual int32_t V168(int32_t axis, int32_t v);   // 168
	virtual int32_t V169(int32_t i);   // 169
	virtual void V170();   // 170
	virtual void V171(cRZRect *rect);   // 171
	virtual void V172(cRZRect *rect);   // 172
	virtual void V173(int32_t i, cRZRect *rect);   // 173
	virtual void V174(int32_t i, float *out);   // 174
	virtual void V175(int32_t i, float *out);   // 175
	virtual void V176(int32_t i, float *out);   // 176
	virtual void V177(int32_t i, float *out);   // 177
	virtual void SetByte54(uint8_t v);
	virtual void SetByte55(uint8_t v);
	virtual void SetInt50(int32_t v);
	virtual void SetInt58(int32_t v);
	virtual void SetObject6C(cIGZUnknown *obj);
	virtual void SetBytes64_5C(uint8_t a, uint8_t b);
	virtual void SetInt68(int32_t v);
	virtual void SetInt60(int32_t v);
	virtual void SetObject70(cIGZUnknown *obj);
	virtual void SetRect08(const cRZRect *rect);
	virtual void GetRect08(cRZRect *rect);
	virtual void Refresh(cIGZPieCanvas *win);
	virtual void SetFloat84(int32_t i, float v);
	virtual void SetFloat8C(int32_t i, float v);
	virtual void SetInt0C4(int32_t i, int32_t v);
	virtual void Slot18();
	virtual void Slot19();
	virtual void SetRectF4(int32_t i, const cRZRect *rect);
	virtual void SetObject11C(int32_t i, cIGZUnknown *obj, int32_t v);
	virtual void SetInt13C(int32_t i, int32_t v);
	virtual void SetFlag75(int32_t i, int32_t v);
	virtual void SetFloat94(int32_t i, float v);
	virtual void Slot25(int32_t i, uint32_t n, bool flag);
	virtual void SetFlag79(int32_t i, int32_t v);
	virtual void SetByteA4(int32_t i, int32_t v);
	virtual void SetIntA8(int32_t i, int32_t v);
	virtual void SetObject12C(int32_t i, cIGZUnknown *obj, int32_t v);
	virtual void SetFlag7D(int32_t i, int32_t v);
	virtual void SetIntB8(int32_t v);
	virtual void SetFlag77(int32_t i, int32_t v);
	virtual void SetFloat9C(int32_t i, float v);
	virtual void Slot34(int32_t i, uint32_t n, bool flag);
	virtual void SetFlag7B(int32_t i, int32_t v);
	virtual void SetIntB0(int32_t i, int32_t v);
	virtual void Slot37();
	virtual void SetRect30(const cRZRect *rect);
	virtual void SetObject40(cIGZUnknown *obj, int32_t v);
	virtual void Slot40();
	virtual bool Slot41(uint32_t n);
	virtual void Slot42();
	virtual bool Slot43(cIGZPieCanvas *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f);
	virtual void Slot44(cIGZPieCanvas *c, const cRZRect *r, int32_t v, int32_t f);
	virtual void Slot45();
	virtual bool Slot46(cIGZUnknown *bmp, cIGZPieCanvas *c, const cRZRect *src, const cRZRect *dst);
	virtual void Slot47(cPieShape *shape);
	virtual void Slot48();
	virtual void Slot49();
	virtual cPieShape *Slot50();
	virtual cPieShape *Slot51();
	virtual cPieShape *Slot52();
	virtual cPieShape *Slot53();
	virtual cGZWin *Slot54();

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
	bool flags7D[2];              // +0x155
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
	cPieRect rectF4[2];           // +0x1CC
	int32_t m114, m118;
	cIGZUnknown *obj11C[2];       // +0x1F4
	int32_t i124[2];              // +0x1FC
	cIGZUnknown *obj12C[2];       // +0x204
	int32_t i134[2];              // +0x20C
	int32_t i13C[2];              // +0x214
	uint32_t g144;
	void *buf148;                 // +0x220
	uint32_t cap14C;              // +0x224
	std::list<cHtmlCell *> shapes;   // +0x228
};

#include <vector>
#pragma warning(disable: 4355)

// ---- the derived windows of the cGZWinPie family (names inferred). Each derives from
// cGZWinPie plus an abstract interface at +0x22C (its own QueryInterface/AddRef/Release,
// own methods, and some that mirror the virtuals of cGZWinPie).
struct cVec148 { cVec148() : a(0), b(0), c(0) {} uint32_t a, b, c; ~cVec148(); };   // 0x00419140
struct cVecS65EE { cVecS65EE() : a(0), b(0), c(0) {} uint32_t a, b, c; ~cVecS65EE(); };   // 0x009965EE

struct cElemA
{
	uint8_t b0, b1;
	int32_t i4;
	uint8_t b8;
	int32_t iC;
	int32_t i10;
	cRZString s;   // +0x14
	cElemA &operator=(const cElemA &o);   // 0x009B974E
};

struct cElemB
{
	uint8_t b0;
	int32_t i4;
	uint8_t b8;
	int32_t iC;
	int32_t i10;
	cRZString s;   // +0x14
	cElemB();   // 0x009B74CE
	cElemB &operator=(const cElemB &o);   // 0x009B978D
};

struct cElemC
{
	uint8_t b0;
	int32_t i4;
	int32_t i8;
	cRZString s;   // +0xC
	uint8_t b20;
	cElemC();   // 0x009B74F0
	cElemC &operator=(const cElemC &o);   // 0x009B97C6
};

struct cElemD
{
	int32_t i0, i4;
	cRZString s;   // +8
	cElemD();   // 0x009B750D
	cElemD &operator=(const cElemD &o);   // 0x009B97FB
};

// ---- 0x00ADE648
class cPieIfaceC1
{
public:
	cPieIfaceC1() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3() = 0; virtual void C4() = 0; virtual void C5() = 0; virtual void C6() = 0;
	virtual void C7() = 0; virtual void C8() = 0; virtual void C9() = 0; virtual void C10() = 0;
	virtual void C11() = 0; virtual void C12() = 0; virtual void C13() = 0; virtual void C14() = 0;
	virtual void C15() = 0; virtual void C16() = 0; virtual void C17() = 0; virtual void C18() = 0;
	virtual void C19() = 0; virtual void C20() = 0; virtual void C21() = 0; virtual void C22() = 0;
	virtual void C23() = 0; virtual int32_t C24(uint32_t a, uint32_t b) = 0; virtual void C25() = 0; virtual void C26() = 0;
	virtual void C27() = 0; virtual void C28() = 0;
	virtual void Slot40() = 0;   // 29
	virtual void Refresh(cIGZPieCanvas *win) = 0;   // 30
	virtual void V157(cIGZPieCanvas *c) = 0;   // 31
	virtual void C32() = 0; virtual void C33() = 0;
	virtual float V164(int32_t i) = 0;   // 34
	virtual float V165(int32_t i) = 0;   // 35
	virtual void C36() = 0; virtual int32_t C37() = 0;
	virtual cGZWin *Slot54() = 0;   // 38
	virtual cIGZWinPie *GetWinPie() = 0;   // 39
};

class cPieWinBar : public cGZWinPie, public cPieIfaceC1
{
public:
	cPieWinBar();
	virtual ~cPieWinBar();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V155(cIGZPieCanvas *c, int32_t a);
	virtual void V156(cIGZPieCanvas *c, int32_t a);
	virtual void V157(cIGZPieCanvas *c);
	virtual float V164(int32_t i);
	virtual float V165(int32_t i);
	virtual void Refresh(cIGZPieCanvas *win);
	virtual void Slot40();
	virtual cGZWin *Slot54();
	virtual void C3(); virtual void C4(); virtual void C5(); virtual void C6();
	virtual void C7(); virtual void C8(); virtual void C9(); virtual void C10();
	virtual void C11(); virtual void C12(); virtual void C13(); virtual void C14();
	virtual void C15(); virtual void C16(); virtual void C17(); virtual void C18();
	virtual void C19(); virtual void C20(); virtual void C21(); virtual void C22();
	virtual void C23(); virtual int32_t C24(uint32_t a, uint32_t b); virtual void C25(); virtual void C26();
	virtual void C27(); virtual void C28();
	virtual void C32(); virtual void C33();
	virtual void C36(); virtual int32_t C37();
	virtual cIGZWinPie *GetWinPie() { return this; }
	int32_t mode;
	int32_t flag;
	std::vector<std::vector<float> > rows;   // +0x238
	std::vector<cElemB> elems;   // +0x244
	cVec148 v250;   // +0x250
	float f25c, f260, f264;
};

// ---- 0x00ADEA90
class cPieIfaceC2
{
public:
	cPieIfaceC2() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3() = 0; virtual void C4() = 0; virtual void C5() = 0; virtual void C6() = 0;
	virtual void C7() = 0; virtual void C8() = 0; virtual void C9() = 0; virtual void C10() = 0;
	virtual void C11() = 0; virtual void C12() = 0; virtual void C13() = 0; virtual void C14() = 0;
	virtual void C15() = 0; virtual void C16() = 0; virtual void C17() = 0; virtual void C18() = 0;
	virtual void C19() = 0; virtual void C20() = 0; virtual void C21() = 0;
	virtual void V172(cRZRect *rect) = 0;   // 22
	virtual void V174(int32_t i, float *out) = 0;   // 23
	virtual void V175(int32_t i, float *out) = 0;   // 24
	virtual float V164(int32_t i) = 0;   // 25
	virtual float V165(int32_t i) = 0;   // 26
	virtual void Refresh(cIGZPieCanvas *win) = 0;   // 27
	virtual void V157(cIGZPieCanvas *c) = 0;   // 28
	virtual void V151() = 0;   // 29
	virtual void C30(cIGZPieCanvas *c, int32_t *pt, int32_t row) = 0;
	virtual cGZWin *Slot54() = 0;   // 31
	virtual cIGZWinPie *GetWinPie() = 0;   // 32
};

class cPieWinB2 : public cGZWinPie, public cPieIfaceC2
{
public:
	cPieWinB2();
	virtual ~cPieWinB2();
	bool ShutdownB2();   // 0x009B625F (the same function as the Shutdown slot)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V151();
	virtual void V157(cIGZPieCanvas *c);
	virtual float V164(int32_t i);
	virtual float V165(int32_t i);
	virtual void V172(cRZRect *rect);
	virtual void V174(int32_t i, float *out);
	virtual void V175(int32_t i, float *out);
	virtual void Refresh(cIGZPieCanvas *win);
	virtual cGZWin *Slot54();
	virtual void C3(); virtual void C4(); virtual void C5(); virtual void C6();
	virtual void C7(); virtual void C8(); virtual void C9(); virtual void C10();
	virtual void C11(); virtual void C12(); virtual void C13(); virtual void C14();
	virtual void C15(); virtual void C16(); virtual void C17(); virtual void C18();
	virtual void C19(); virtual void C20(); virtual void C21();
	virtual void C30(cIGZPieCanvas *c, int32_t *pt, int32_t row);
	virtual cIGZWinPie *GetWinPie();
	uint8_t flag230;
	cVecS65EE strs;   // +0x234
	std::vector<cElemC> elems;   // +0x240
	int32_t i24c;
	int32_t i250;
};

// ---- 0x00ADEEC0
class cPieIfaceC3
{
public:
	cPieIfaceC3() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool Init() = 0;   // 3
	virtual bool Shutdown() = 0;   // 4
	virtual void C5() = 0; virtual void C6() = 0; virtual void C7() = 0; virtual void C8() = 0;
	virtual void C9() = 0; virtual void C10() = 0;
	virtual void Refresh(cIGZPieCanvas *win) = 0;   // 11
	virtual void V157(cIGZPieCanvas *c) = 0;   // 12
	virtual void SetRect08(const cRZRect *rect) = 0;   // 13
	virtual void C14() = 0; virtual void C15() = 0; virtual void C16() = 0; virtual void C17() = 0;
	virtual void C18() = 0; virtual void C19() = 0; virtual void C20() = 0; virtual void C21() = 0;
	virtual void C22() = 0; virtual void C23() = 0; virtual void C24() = 0; virtual void C25() = 0;
	virtual void C26() = 0; virtual void C27() = 0; virtual void C28() = 0;
	virtual cGZWin *Slot54() = 0;   // 29
	virtual cIGZWinPie *GetWinPie() = 0;   // 30
};

class cPieWinC3 : public cGZWinPie, public cPieIfaceC3
{
public:
	cPieWinC3();
	virtual ~cPieWinC3();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V151();
	virtual void V157(cIGZPieCanvas *c);
	virtual void SetRect08(const cRZRect *rect);
	virtual void Refresh(cIGZPieCanvas *win);
	virtual cGZWin *Slot54();
	virtual void C5(); virtual void C6(); virtual void C7(); virtual void C8();
	virtual void C9(); virtual void C10();
	virtual void C14(); virtual void C15(); virtual void C16(); virtual void C17();
	virtual void C18(); virtual void C19(); virtual void C20(); virtual void C21();
	virtual void C22(); virtual void C23(); virtual void C24(); virtual void C25();
	virtual void C26(); virtual void C27(); virtual void C28();
	virtual cIGZWinPie *GetWinPie();
	int32_t i230;
	bool b234;
	std::vector<int32_t> v238;
	int32_t i244;
	std::vector<cElemD> elems;   // +0x248
	float f254;
	int32_t i258;
	int32_t i25c;
	int32_t i260, i264;
	cRZRect r268;
	cRZRect z278;
	int32_t i288;
};

// ---- 0x00ADF2E8 (its thunks and the later slots live in game code at 0x0076B6xx)
class cPieIfaceC4
{
public:
	cPieIfaceC4() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3() = 0;
	virtual void C4(cIGZUnknown *o, int32_t v) = 0;
	virtual void C5() = 0;
	virtual void C6() = 0;
	virtual void C7() = 0;
	virtual void C8() = 0;
	virtual void C9() = 0;
	virtual void C10() = 0;
	virtual void C11() = 0;
	virtual void C12() = 0;
	virtual void C13() = 0;
	virtual void C14() = 0;
	virtual void C15() = 0;
	virtual void C16() = 0;
	virtual void C17() = 0;
	virtual void C18() = 0;
	virtual void C19() = 0;
	virtual void C20() = 0;
	virtual void C21() = 0;
	virtual void C22() = 0;
	virtual void C23() = 0;
	virtual void C24() = 0;
	virtual float V164(int32_t i) = 0;   // 25
	virtual float V165(int32_t i) = 0;   // 26
	virtual void Refresh(cIGZPieCanvas *win) = 0;   // 27
	virtual void V157(cIGZPieCanvas *c) = 0;   // 28
	virtual void V151() = 0;   // 29
	virtual int32_t C30(int32_t i) = 0; virtual void C31() = 0; virtual void C32() = 0;
	virtual cGZWin *Slot54() = 0;   // 33
	virtual cIGZWinPie *GetWinPie() = 0;   // 34
};

class cPieWinD4 : public cGZWinPie, public cPieIfaceC4
{
public:
	cPieWinD4();
	virtual ~cPieWinD4();
	bool ShutdownD4();   // 0x009B5E8B (the same function as the Shutdown slot)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V151();
	virtual void V155(cIGZPieCanvas *c, int32_t a);
	virtual void V156(cIGZPieCanvas *c, int32_t a);
	virtual void V157(cIGZPieCanvas *c);
	virtual float V164(int32_t i);
	virtual float V165(int32_t i);
	virtual void Refresh(cIGZPieCanvas *win);
	virtual bool Slot43(cIGZPieCanvas *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f);
	virtual void C3();
	virtual void C4(cIGZUnknown *o, int32_t v);
	virtual void C5();
	virtual void C6();
	virtual void C7();
	virtual void C8();
	virtual void C9();
	virtual void C10();
	virtual void C11();
	virtual void C12();
	virtual void C13();
	virtual void C14();
	virtual void C15();
	virtual void C16();
	virtual void C17();
	virtual void C18();
	virtual void C19();
	virtual void C20();
	virtual void C21();
	virtual void C22();
	virtual void C23();
	virtual void C24();
	virtual int32_t C30(int32_t i); virtual void C31(); virtual void C32();
	virtual cGZWin *Slot54() { return this; }
	virtual cIGZWinPie *GetWinPie() { return this; }
	int32_t mode;   // +0x230
	std::vector<std::vector<float> > rows;   // +0x234
	std::vector<cElemA> elems;   // +0x240
	cVec148 v24c;
	int32_t i258;
	int32_t i25c;
};
extern void __cdecl RZSTLFree(void *p);   // 0x0090CF63

struct cPieFontKey
{
	cPieFontKey(const char *s);   // 0x00408480
	~cPieFontKey()
	{
		*(void **)this = (void *)0x00A80810;
		if (buf)
			RZSTLFree(buf);
	}
	void *vptr;
	void *buf;
	uint32_t w[3];
};

// (the font service: slot 11 loads a font by name)
class cIGZPieFontSvc : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual cIGZUnknown *Load(const cPieFontKey &name, int32_t a, int32_t size, int32_t b, int32_t c) = 0;   // 11
};
cIGZPieFontSvc *RZGetPieFontSvc();   // 0x00913D22
struct cGZPixelFmt2 { int32_t type; uint32_t bitsPerPixel; };
// (a drawing buffer: the slots used by the blend routine)
class cIGZBlendBuf : public cIGZUnknown
{
public:
	virtual void U03() = 0; virtual void U04() = 0; virtual void U05() = 0; 
	virtual bool Lock(uint32_t flags) = 0;     // 6
	virtual void Unlock(uint32_t flags) = 0;   // 7
	virtual void U08() = 0; virtual void U09() = 0; virtual void U10() = 0; virtual void U11() = 0; virtual void U12() = 0; virtual void U13() = 0; virtual void U14() = 0; 
	virtual cGZPixelFmt2 GetPixelFormat() = 0;   // 15
	virtual void U16() = 0; virtual void U17() = 0; virtual void U18() = 0; virtual void U19() = 0; virtual void U20() = 0; virtual void U21() = 0; virtual void U22() = 0; virtual void U23() = 0; virtual void U24() = 0; virtual void U25() = 0; virtual void U26() = 0; virtual void U27() = 0; virtual void U28() = 0; virtual void U29() = 0; 
	virtual uint32_t MakeColor(uint8_t red, uint8_t green, uint8_t blue) = 0;   // 30
	virtual void UnmakeColor(uint32_t color, uint8_t &red, uint8_t &green, uint8_t &blue) = 0;   // 31
	virtual void U32() = 0; virtual void U33() = 0; 
	virtual uint8_t *GetBits() = 0;       // 34
	virtual uint32_t GetPitch() = 0;       // 35
};

#pragma code_seg(".text$009B2FE0")
bool __cdecl BlendMask16(cIGZBlendBuf *dst, cIGZBlendBuf *mask, const cRZRect *rect, const cRZPoint *at)
{
	bool ok = false;
	bool result;
	uint8_t b, g, r;
	if (!dst->Lock(0x8040))
		return false;
	if (!mask->Lock(0x8040))
		result = false;
	else
	{
		if (dst->GetPixelFormat().bitsPerPixel == 16)
		{
			int32_t skipB;
			int32_t skipA;
			uint32_t half;
			uint8_t *rowEnd;
			int32_t pitchB;
			uint16_t *d;
			int32_t width = rect->right - rect->left;
			pitchB = mask->GetPitch();
			half = dst->GetPitch() >> 1;
			skipA = half - width;
			skipB = pitchB - width;
			d = (uint16_t *)dst->GetBits() + (at->y * half + at->x);
			uint8_t *s = mask->GetBits() + rect->top * pitchB + rect->left;
			rowEnd = s + width;
			uint8_t *end = s + (rect->bottom - rect->top) * pitchB;
			int32_t scale = 0x80;
			while (s < end)
			{
				while (s < rowEnd)
				{
					dst->UnmakeColor(*d, r, g, b);
					if (*s >= 0x84)
					{
						r += (*s - scale) * (0xff - r) / scale;
						g += (*s - scale) * (0xff - g) / scale;
						b += (*s - scale) * (0xff - b) / scale;
					}
					else if (*s <= 0x7c)
					{
						r = *s * r / scale;
						g = *s * g / scale;
						b = *s * b / scale;
					}
					*d = (uint16_t)dst->MakeColor(r, g, b);
					d++;
					s++;
				}
				d += skipA;
				s += skipB;
				rowEnd += pitchB;
			}
			ok = true;
		}
		mask->Unlock(0x8040);
		result = ok;
	}
	dst->Unlock(0x8040);
	return result;
}
#pragma code_seg()
