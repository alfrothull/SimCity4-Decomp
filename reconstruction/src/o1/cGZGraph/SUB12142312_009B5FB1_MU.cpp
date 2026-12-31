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

// ---- cGZWinPie_009B5FB1 (provisional name): the family of windows behind the vtables
// 0xADE188 / 0xADE648 / 0xADEA90 / 0xADEEC0 / 0xADF2E8. cGZWin first, with the
// interface cIGZWinPie_009B5FB1 (iid 0x02CF2351) at +0xD8. The interface methods are numbered
// by vtable slot; members are named by their offset from the interface.

class cPieShape_009B5FB1;
class cHtmlCell_009B5FB1;
struct cPieRect_009B5FB1 : cRZRect { cPieRect_009B5FB1(); };   // 0x00441A50
extern const float gFloatMin_009B5FB1;   // 0x00A81054
extern const float gFloatUnset_009B5FB1;   // 0x00B17C1C
class cIGZPieCanvas_009B5FB1 : public cIGZUnknown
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
	virtual bool Slot29_009B5FB1(cIGZUnknown *bmp, const cRZRect *src, const cRZRect *dst, int32_t d) = 0;   // 0x74
};

class cIGZWinPie_009B5FB1 : public cIGZUnknown
{
public:
	virtual void SetByte54_009B5FB1(uint8_t v) = 0;   // 3
	virtual void SetByte55_009B5FB1(uint8_t v) = 0;   // 4
	virtual void SetInt50_009B5FB1(int32_t v) = 0;   // 5
	virtual void SetInt58_009B5FB1(int32_t v) = 0;   // 6
	virtual void SetObject6C_009B5FB1(cIGZUnknown *obj) = 0;   // 7
	virtual void SetBytes64_5C_009B5FB1(uint8_t a, uint8_t b) = 0;   // 8
	virtual void SetInt68_009B5FB1(int32_t v) = 0;   // 9
	virtual void SetInt60_009B5FB1(int32_t v) = 0;   // 10
	virtual void SetObject70_009B5FB1(cIGZUnknown *obj) = 0;   // 11
	virtual void SetRect08_009B5FB1(const cRZRect *rect) = 0;   // 12
	virtual void GetRect08_009B5FB1(cRZRect *rect) = 0;   // 13
	virtual void Refresh_009B5FB1(cIGZPieCanvas_009B5FB1 *win) = 0;   // 14
	virtual void SetFloat84_009B5FB1(int32_t i, float v) = 0;   // 15
	virtual void SetFloat8C_009B5FB1(int32_t i, float v) = 0;   // 16
	virtual void SetInt0C4_009B5FB1(int32_t i, int32_t v) = 0;   // 17
	virtual void Slot18() = 0;   // 18
	virtual void Slot19() = 0;   // 19
	virtual void SetRectF4_009B5FB1(int32_t i, const cRZRect *rect) = 0;   // 20
	virtual void SetObject11C_009B5FB1(int32_t i, cIGZUnknown *obj, int32_t v) = 0;   // 21
	virtual void SetInt13C_009B5FB1(int32_t i, int32_t v) = 0;   // 22
	virtual void SetFlag75_009B5FB1(int32_t i, int32_t v) = 0;   // 23
	virtual void SetFloat94_009B5FB1(int32_t i, float v) = 0;   // 24
	virtual void Slot25(int32_t i, uint32_t n, bool flag) = 0;   // 25
	virtual void SetFlag79_009B5FB1(int32_t i, int32_t v) = 0;   // 26
	virtual void SetByteA4_009B5FB1(int32_t i, int32_t v) = 0;   // 27
	virtual void SetIntA8_009B5FB1(int32_t i, int32_t v) = 0;   // 28
	virtual void SetObject12C_009B5FB1(int32_t i, cIGZUnknown *obj, int32_t v) = 0;   // 29
	virtual void SetFlag7D_009B5FB1(int32_t i, int32_t v) = 0;   // 30
	virtual void SetIntB8_009B5FB1(int32_t v) = 0;   // 31
	virtual void SetFlag77_009B5FB1(int32_t i, int32_t v) = 0;   // 32
	virtual void SetFloat9C_009B5FB1(int32_t i, float v) = 0;   // 33
	virtual void Slot34(int32_t i, uint32_t n, bool flag) = 0;   // 34
	virtual void SetFlag7B_009B5FB1(int32_t i, int32_t v) = 0;   // 35
	virtual void SetIntB0_009B5FB1(int32_t i, int32_t v) = 0;   // 36
	virtual void Slot37_009B5FB1() = 0;   // 37
	virtual void SetRect30_009B5FB1(const cRZRect *rect) = 0;   // 38
	virtual void SetObject40_009B5FB1(cIGZUnknown *obj, int32_t v) = 0;   // 39
	virtual void Slot40_009B5FB1() = 0;   // 40
	virtual bool Slot41_009B5FB1(uint32_t n) = 0;   // 41
	virtual void Slot42_009B5FB1() = 0;   // 42
	virtual bool Slot43_009B5FB1(cIGZPieCanvas_009B5FB1 *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f) = 0;   // 43
	virtual void Slot44_009B5FB1(cIGZPieCanvas_009B5FB1 *c, const cRZRect *r, int32_t v, int32_t f) = 0;   // 44
	virtual void Slot45_009B5FB1() = 0;   // 45
	virtual bool Slot46(cIGZUnknown *bmp, cIGZPieCanvas_009B5FB1 *c, const cRZRect *src, const cRZRect *dst) = 0;   // 46
	virtual void Slot47(cPieShape_009B5FB1 *shape) = 0;   // 47
	virtual void Slot48() = 0;   // 48
	virtual void Slot49() = 0;   // 49
	virtual cPieShape_009B5FB1 *Slot50() = 0;   // 50
	virtual cPieShape_009B5FB1 *Slot51_009B5FB1() = 0;   // 51
	virtual cPieShape_009B5FB1 *Slot52_009B5FB1() = 0;   // 52
	virtual cPieShape_009B5FB1 *Slot53_009B5FB1() = 0;   // 53
	virtual cGZWin *Slot54_009B5FB1() = 0;   // 54
};

class cGZWinPie_009B5FB1 : public cGZWin, public cIGZWinPie_009B5FB1
{
public:
	cGZWinPie_009B5FB1();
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
	virtual ~cGZWinPie_009B5FB1();
	virtual void V151_009B5FB1();   // 151
	virtual void V152_009B5FB1(cIGZPieCanvas_009B5FB1 *c);   // 152
	virtual void V153_009B5FB1(cIGZPieCanvas_009B5FB1 *c);   // 153
	virtual void V154_009B5FB1(cIGZPieCanvas_009B5FB1 *win);   // 154
	virtual void V155_009B5FB1(cIGZPieCanvas_009B5FB1 *c, int32_t a);   // 155
	virtual void V156_009B5FB1(cIGZPieCanvas_009B5FB1 *c, int32_t a);   // 156
	virtual void V157(cIGZPieCanvas_009B5FB1 *c);   // 157
	virtual void V158_009B5FB1(cIGZPieCanvas_009B5FB1 *c);   // 158
	virtual void V159_009B5FB1(cIGZPieCanvas_009B5FB1 *c);   // 159
	virtual int32_t V160_009B5FB1(int32_t axis, float v, int32_t flag);   // 160
	virtual float V161_009B5FB1(int32_t axis, int32_t v, int32_t flag);   // 161
	virtual int32_t V162_009B5FB1(int32_t i, float f);   // 162
	virtual float V163_009B5FB1(int32_t i, int32_t v);   // 163
	virtual float V164_009B5FB1(int32_t i);   // 164
	virtual float V165_009B5FB1(int32_t i);   // 165
	virtual void V166_009B5FB1(int32_t i);   // 166
	virtual int32_t V167_009B5FB1(int32_t axis, int32_t v);   // 167
	virtual int32_t V168_009B5FB1(int32_t axis, int32_t v);   // 168
	virtual int32_t V169_009B5FB1(int32_t i);   // 169
	virtual void V170_009B5FB1();   // 170
	virtual void V171_009B5FB1(cRZRect *rect);   // 171
	virtual void V172_009B5FB1(cRZRect *rect);   // 172
	virtual void V173_009B5FB1(int32_t i, cRZRect *rect);   // 173
	virtual void V174_009B5FB1(int32_t i, float *out);   // 174
	virtual void V175_009B5FB1(int32_t i, float *out);   // 175
	virtual void V176_009B5FB1(int32_t i, float *out);   // 176
	virtual void V177_009B5FB1(int32_t i, float *out);   // 177
	virtual void SetByte54_009B5FB1(uint8_t v);
	virtual void SetByte55_009B5FB1(uint8_t v);
	virtual void SetInt50_009B5FB1(int32_t v);
	virtual void SetInt58_009B5FB1(int32_t v);
	virtual void SetObject6C_009B5FB1(cIGZUnknown *obj);
	virtual void SetBytes64_5C_009B5FB1(uint8_t a, uint8_t b);
	virtual void SetInt68_009B5FB1(int32_t v);
	virtual void SetInt60_009B5FB1(int32_t v);
	virtual void SetObject70_009B5FB1(cIGZUnknown *obj);
	virtual void SetRect08_009B5FB1(const cRZRect *rect);
	virtual void GetRect08_009B5FB1(cRZRect *rect);
	virtual void Refresh_009B5FB1(cIGZPieCanvas_009B5FB1 *win);
	virtual void SetFloat84_009B5FB1(int32_t i, float v);
	virtual void SetFloat8C_009B5FB1(int32_t i, float v);
	virtual void SetInt0C4_009B5FB1(int32_t i, int32_t v);
	virtual void Slot18();
	virtual void Slot19();
	virtual void SetRectF4_009B5FB1(int32_t i, const cRZRect *rect);
	virtual void SetObject11C_009B5FB1(int32_t i, cIGZUnknown *obj, int32_t v);
	virtual void SetInt13C_009B5FB1(int32_t i, int32_t v);
	virtual void SetFlag75_009B5FB1(int32_t i, int32_t v);
	virtual void SetFloat94_009B5FB1(int32_t i, float v);
	virtual void Slot25(int32_t i, uint32_t n, bool flag);
	virtual void SetFlag79_009B5FB1(int32_t i, int32_t v);
	virtual void SetByteA4_009B5FB1(int32_t i, int32_t v);
	virtual void SetIntA8_009B5FB1(int32_t i, int32_t v);
	virtual void SetObject12C_009B5FB1(int32_t i, cIGZUnknown *obj, int32_t v);
	virtual void SetFlag7D_009B5FB1(int32_t i, int32_t v);
	virtual void SetIntB8_009B5FB1(int32_t v);
	virtual void SetFlag77_009B5FB1(int32_t i, int32_t v);
	virtual void SetFloat9C_009B5FB1(int32_t i, float v);
	virtual void Slot34(int32_t i, uint32_t n, bool flag);
	virtual void SetFlag7B_009B5FB1(int32_t i, int32_t v);
	virtual void SetIntB0_009B5FB1(int32_t i, int32_t v);
	virtual void Slot37_009B5FB1();
	virtual void SetRect30_009B5FB1(const cRZRect *rect);
	virtual void SetObject40_009B5FB1(cIGZUnknown *obj, int32_t v);
	virtual void Slot40_009B5FB1();
	virtual bool Slot41_009B5FB1(uint32_t n);
	virtual void Slot42_009B5FB1();
	virtual bool Slot43_009B5FB1(cIGZPieCanvas_009B5FB1 *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f);
	virtual void Slot44_009B5FB1(cIGZPieCanvas_009B5FB1 *c, const cRZRect *r, int32_t v, int32_t f);
	virtual void Slot45_009B5FB1();
	virtual bool Slot46(cIGZUnknown *bmp, cIGZPieCanvas_009B5FB1 *c, const cRZRect *src, const cRZRect *dst);
	virtual void Slot47(cPieShape_009B5FB1 *shape);
	virtual void Slot48();
	virtual void Slot49();
	virtual cPieShape_009B5FB1 *Slot50();
	virtual cPieShape_009B5FB1 *Slot51_009B5FB1();
	virtual cPieShape_009B5FB1 *Slot52_009B5FB1();
	virtual cPieShape_009B5FB1 *Slot53_009B5FB1();
	virtual cGZWin *Slot54_009B5FB1();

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
	cPieRect_009B5FB1 rectF4[2];           // +0x1CC
	int32_t m114, m118;
	cIGZUnknown *obj11C[2];       // +0x1F4
	int32_t i124[2];              // +0x1FC
	cIGZUnknown *obj12C[2];       // +0x204
	int32_t i134[2];              // +0x20C
	int32_t i13C[2];              // +0x214
	uint32_t g144;
	void *buf148;                 // +0x220
	uint32_t cap14C;              // +0x224
	std::list<cHtmlCell_009B5FB1 *> shapes;   // +0x228
};

#include <vector>
#pragma warning(disable: 4355)

// ---- the derived windows of the cGZWinPie_009B5FB1 family (names inferred). Each derives from
// cGZWinPie_009B5FB1 plus an abstract interface at +0x22C (its own QueryInterface/AddRef/Release,
// own methods, and some that mirror the virtuals of cGZWinPie_009B5FB1).
struct cVec148_009B5FB1 { cVec148_009B5FB1() : a(0), b(0), c(0) {} uint32_t a, b, c; ~cVec148_009B5FB1(); };   // 0x00419140
struct cVecS65EE_009B5FB1 { cVecS65EE_009B5FB1() : a(0), b(0), c(0) {} uint32_t a, b, c; ~cVecS65EE_009B5FB1(); };   // 0x009965EE

struct cElemA_009B5FB1
{
	uint8_t b0, b1;
	int32_t i4;
	uint8_t b8;
	int32_t iC;
	int32_t i10;
	cRZString s;   // +0x14
	cElemA_009B5FB1 &operator=(const cElemA_009B5FB1 &o);   // 0x009B974E
};

struct cElemB_009B5FB1
{
	uint8_t b0;
	int32_t i4;
	uint8_t b8;
	int32_t iC;
	int32_t i10;
	cRZString s;   // +0x14
	cElemB_009B5FB1();   // 0x009B74CE
	cElemB_009B5FB1 &operator=(const cElemB_009B5FB1 &o);   // 0x009B978D
};

struct cElemC_009B5FB1
{
	uint8_t b0;
	int32_t i4;
	int32_t i8;
	cRZString s;   // +0xC
	uint8_t b20;
	cElemC_009B5FB1();   // 0x009B74F0
	cElemC_009B5FB1 &operator=(const cElemC_009B5FB1 &o);   // 0x009B97C6
};

struct cElemD_009B5FB1
{
	int32_t i0, i4;
	cRZString s;   // +8
	cElemD_009B5FB1();   // 0x009B750D
	cElemD_009B5FB1 &operator=(const cElemD_009B5FB1 &o);   // 0x009B97FB
};

// ---- 0x00ADE648
class cPieIfaceC1_009B5FB1
{
public:
	cPieIfaceC1_009B5FB1() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3_009B5FB1() = 0; virtual void C4_009B5FB1() = 0; virtual void C5_009B5FB1() = 0; virtual void C6_009B5FB1() = 0;
	virtual void C7_009B5FB1() = 0; virtual void C8_009B5FB1() = 0; virtual void C9_009B5FB1() = 0; virtual void C10_009B5FB1() = 0;
	virtual void C11_009B5FB1() = 0; virtual void C12_009B5FB1() = 0; virtual void C13_009B5FB1() = 0; virtual void C14_009B5FB1() = 0;
	virtual void C15_009B5FB1() = 0; virtual void C16_009B5FB1() = 0; virtual void C17_009B5FB1() = 0; virtual void C18_009B5FB1() = 0;
	virtual void C19_009B5FB1() = 0; virtual void C20_009B5FB1() = 0; virtual void C21_009B5FB1() = 0; virtual void C22_009B5FB1() = 0;
	virtual void C23_009B5FB1() = 0; virtual int32_t C24_009B5FB1(uint32_t a, uint32_t b) = 0; virtual void C25_009B5FB1() = 0; virtual void C26_009B5FB1() = 0;
	virtual void C27_009B5FB1() = 0; virtual void C28_009B5FB1() = 0;
	virtual void Slot40_009B5FB1() = 0;   // 29
	virtual void Refresh_009B5FB1(cIGZPieCanvas_009B5FB1 *win) = 0;   // 30
	virtual void V157(cIGZPieCanvas_009B5FB1 *c) = 0;   // 31
	virtual void C32_009B5FB1() = 0; virtual void C33_009B5FB1() = 0;
	virtual float V164_009B5FB1(int32_t i) = 0;   // 34
	virtual float V165_009B5FB1(int32_t i) = 0;   // 35
	virtual void C36_009B5FB1() = 0; virtual int32_t C37_009B5FB1() = 0;
	virtual cGZWin *Slot54_009B5FB1() = 0;   // 38
	virtual cIGZWinPie_009B5FB1 *GetWinPie_009B5FB1() = 0;   // 39
};

class cPieWinBar_009B5FB1 : public cGZWinPie_009B5FB1, public cPieIfaceC1_009B5FB1
{
public:
	cPieWinBar_009B5FB1();
	virtual ~cPieWinBar_009B5FB1();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V155_009B5FB1(cIGZPieCanvas_009B5FB1 *c, int32_t a);
	virtual void V156_009B5FB1(cIGZPieCanvas_009B5FB1 *c, int32_t a);
	virtual void V157(cIGZPieCanvas_009B5FB1 *c);
	virtual float V164_009B5FB1(int32_t i);
	virtual float V165_009B5FB1(int32_t i);
	virtual void Refresh_009B5FB1(cIGZPieCanvas_009B5FB1 *win);
	virtual void Slot40_009B5FB1();
	virtual cGZWin *Slot54_009B5FB1();
	virtual void C3_009B5FB1(); virtual void C4_009B5FB1(); virtual void C5_009B5FB1(); virtual void C6_009B5FB1();
	virtual void C7_009B5FB1(); virtual void C8_009B5FB1(); virtual void C9_009B5FB1(); virtual void C10_009B5FB1();
	virtual void C11_009B5FB1(); virtual void C12_009B5FB1(); virtual void C13_009B5FB1(); virtual void C14_009B5FB1();
	virtual void C15_009B5FB1(); virtual void C16_009B5FB1(); virtual void C17_009B5FB1(); virtual void C18_009B5FB1();
	virtual void C19_009B5FB1(); virtual void C20_009B5FB1(); virtual void C21_009B5FB1(); virtual void C22_009B5FB1();
	virtual void C23_009B5FB1(); virtual int32_t C24_009B5FB1(uint32_t a, uint32_t b); virtual void C25_009B5FB1(); virtual void C26_009B5FB1();
	virtual void C27_009B5FB1(); virtual void C28_009B5FB1();
	virtual void C32_009B5FB1(); virtual void C33_009B5FB1();
	virtual void C36_009B5FB1(); virtual int32_t C37_009B5FB1();
	virtual cIGZWinPie_009B5FB1 *GetWinPie_009B5FB1() { return this; }
	int32_t mode;
	int32_t flag;
	std::vector<std::vector<float> > rows;   // +0x238
	std::vector<cElemB_009B5FB1> elems;   // +0x244
	cVec148_009B5FB1 v250;   // +0x250
	float f25c, f260, f264;
};

// ---- 0x00ADEA90
class cPieIfaceC2_009B5FB1
{
public:
	cPieIfaceC2_009B5FB1() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3_009B5FB1() = 0; virtual void C4_009B5FB1() = 0; virtual void C5_009B5FB1() = 0; virtual void C6_009B5FB1() = 0;
	virtual void C7_009B5FB1() = 0; virtual void C8_009B5FB1() = 0; virtual void C9_009B5FB1() = 0; virtual void C10_009B5FB1() = 0;
	virtual void C11_009B5FB1() = 0; virtual void C12_009B5FB1() = 0; virtual void C13_009B5FB1() = 0; virtual void C14_009B5FB1() = 0;
	virtual void C15_009B5FB1() = 0; virtual void C16_009B5FB1() = 0; virtual void C17_009B5FB1() = 0; virtual void C18_009B5FB1() = 0;
	virtual void C19_009B5FB1() = 0; virtual void C20_009B5FB1() = 0; virtual void C21_009B5FB1() = 0;
	virtual void V172_009B5FB1(cRZRect *rect) = 0;   // 22
	virtual void V174_009B5FB1(int32_t i, float *out) = 0;   // 23
	virtual void V175_009B5FB1(int32_t i, float *out) = 0;   // 24
	virtual float V164_009B5FB1(int32_t i) = 0;   // 25
	virtual float V165_009B5FB1(int32_t i) = 0;   // 26
	virtual void Refresh_009B5FB1(cIGZPieCanvas_009B5FB1 *win) = 0;   // 27
	virtual void V157(cIGZPieCanvas_009B5FB1 *c) = 0;   // 28
	virtual void V151_009B5FB1() = 0;   // 29
	virtual void C30_009B5FB1(cIGZPieCanvas_009B5FB1 *c, int32_t *pt, int32_t row) = 0;
	virtual cGZWin *Slot54_009B5FB1() = 0;   // 31
	virtual cIGZWinPie_009B5FB1 *GetWinPie_009B5FB1() = 0;   // 32
};

class cPieWinB2_009B5FB1 : public cGZWinPie_009B5FB1, public cPieIfaceC2_009B5FB1
{
public:
	cPieWinB2_009B5FB1();
	virtual ~cPieWinB2_009B5FB1();
	bool ShutdownB2_009B5FB1();   // 0x009B625F (the same function as the Shutdown slot)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V151_009B5FB1();
	virtual void V157(cIGZPieCanvas_009B5FB1 *c);
	virtual float V164_009B5FB1(int32_t i);
	virtual float V165_009B5FB1(int32_t i);
	virtual void V172_009B5FB1(cRZRect *rect);
	virtual void V174_009B5FB1(int32_t i, float *out);
	virtual void V175_009B5FB1(int32_t i, float *out);
	virtual void Refresh_009B5FB1(cIGZPieCanvas_009B5FB1 *win);
	virtual cGZWin *Slot54_009B5FB1();
	virtual void C3_009B5FB1(); virtual void C4_009B5FB1(); virtual void C5_009B5FB1(); virtual void C6_009B5FB1();
	virtual void C7_009B5FB1(); virtual void C8_009B5FB1(); virtual void C9_009B5FB1(); virtual void C10_009B5FB1();
	virtual void C11_009B5FB1(); virtual void C12_009B5FB1(); virtual void C13_009B5FB1(); virtual void C14_009B5FB1();
	virtual void C15_009B5FB1(); virtual void C16_009B5FB1(); virtual void C17_009B5FB1(); virtual void C18_009B5FB1();
	virtual void C19_009B5FB1(); virtual void C20_009B5FB1(); virtual void C21_009B5FB1();
	virtual void C30_009B5FB1(cIGZPieCanvas_009B5FB1 *c, int32_t *pt, int32_t row);
	virtual cIGZWinPie_009B5FB1 *GetWinPie_009B5FB1();
	uint8_t flag230;
	cVecS65EE_009B5FB1 strs;   // +0x234
	std::vector<cElemC_009B5FB1> elems;   // +0x240
	int32_t i24c;
	int32_t i250;
};

// ---- 0x00ADEEC0
class cPieIfaceC3_009B5FB1
{
public:
	cPieIfaceC3_009B5FB1() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool Init() = 0;   // 3
	virtual bool Shutdown() = 0;   // 4
	virtual void C5_009B5FB1() = 0; virtual void C6_009B5FB1() = 0; virtual void C7_009B5FB1() = 0; virtual void C8_009B5FB1() = 0;
	virtual void C9_009B5FB1() = 0; virtual void C10_009B5FB1() = 0;
	virtual void Refresh_009B5FB1(cIGZPieCanvas_009B5FB1 *win) = 0;   // 11
	virtual void V157(cIGZPieCanvas_009B5FB1 *c) = 0;   // 12
	virtual void SetRect08_009B5FB1(const cRZRect *rect) = 0;   // 13
	virtual void C14_009B5FB1() = 0; virtual void C15_009B5FB1() = 0; virtual void C16_009B5FB1() = 0; virtual void C17_009B5FB1() = 0;
	virtual void C18_009B5FB1() = 0; virtual void C19_009B5FB1() = 0; virtual void C20_009B5FB1() = 0; virtual void C21_009B5FB1() = 0;
	virtual void C22_009B5FB1() = 0; virtual void C23_009B5FB1() = 0; virtual void C24_009B5FB1() = 0; virtual void C25_009B5FB1() = 0;
	virtual void C26_009B5FB1() = 0; virtual void C27_009B5FB1() = 0; virtual void C28_009B5FB1() = 0;
	virtual cGZWin *Slot54_009B5FB1() = 0;   // 29
	virtual cIGZWinPie_009B5FB1 *GetWinPie_009B5FB1() = 0;   // 30
};

class cPieWinC3_009B5FB1 : public cGZWinPie_009B5FB1, public cPieIfaceC3_009B5FB1
{
public:
	cPieWinC3_009B5FB1();
	virtual ~cPieWinC3_009B5FB1();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V151_009B5FB1();
	virtual void V157(cIGZPieCanvas_009B5FB1 *c);
	virtual void SetRect08_009B5FB1(const cRZRect *rect);
	virtual void Refresh_009B5FB1(cIGZPieCanvas_009B5FB1 *win);
	virtual cGZWin *Slot54_009B5FB1();
	virtual void C5_009B5FB1(); virtual void C6_009B5FB1(); virtual void C7_009B5FB1(); virtual void C8_009B5FB1();
	virtual void C9_009B5FB1(); virtual void C10_009B5FB1();
	virtual void C14_009B5FB1(); virtual void C15_009B5FB1(); virtual void C16_009B5FB1(); virtual void C17_009B5FB1();
	virtual void C18_009B5FB1(); virtual void C19_009B5FB1(); virtual void C20_009B5FB1(); virtual void C21_009B5FB1();
	virtual void C22_009B5FB1(); virtual void C23_009B5FB1(); virtual void C24_009B5FB1(); virtual void C25_009B5FB1();
	virtual void C26_009B5FB1(); virtual void C27_009B5FB1(); virtual void C28_009B5FB1();
	virtual cIGZWinPie_009B5FB1 *GetWinPie_009B5FB1();
	int32_t i230;
	bool b234;
	std::vector<int32_t> v238;
	int32_t i244;
	std::vector<cElemD_009B5FB1> elems;   // +0x248
	float f254;
	int32_t i258;
	int32_t i25c;
	int32_t i260, i264;
	cRZRect r268;
	cRZRect z278;
	int32_t i288;
};

// ---- 0x00ADF2E8 (its thunks and the later slots live in game code at 0x0076B6xx)
class cPieIfaceC4_009B5FB1
{
public:
	cPieIfaceC4_009B5FB1() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3_009B5FB1() = 0;
	virtual void C4_009B5FB1(cIGZUnknown *o, int32_t v) = 0;
	virtual void C5_009B5FB1() = 0;
	virtual void C6_009B5FB1() = 0;
	virtual void C7_009B5FB1() = 0;
	virtual void C8_009B5FB1() = 0;
	virtual void C9_009B5FB1() = 0;
	virtual void C10_009B5FB1() = 0;
	virtual void C11_009B5FB1() = 0;
	virtual void C12_009B5FB1() = 0;
	virtual void C13_009B5FB1() = 0;
	virtual void C14_009B5FB1() = 0;
	virtual void C15_009B5FB1() = 0;
	virtual void C16_009B5FB1() = 0;
	virtual void C17_009B5FB1() = 0;
	virtual void C18_009B5FB1() = 0;
	virtual void C19_009B5FB1() = 0;
	virtual void C20_009B5FB1() = 0;
	virtual void C21_009B5FB1() = 0;
	virtual void C22_009B5FB1() = 0;
	virtual void C23_009B5FB1() = 0;
	virtual void C24_009B5FB1() = 0;
	virtual float V164_009B5FB1(int32_t i) = 0;   // 25
	virtual float V165_009B5FB1(int32_t i) = 0;   // 26
	virtual void Refresh_009B5FB1(cIGZPieCanvas_009B5FB1 *win) = 0;   // 27
	virtual void V157(cIGZPieCanvas_009B5FB1 *c) = 0;   // 28
	virtual void V151_009B5FB1() = 0;   // 29
	virtual int32_t C30_009B5FB1(int32_t i) = 0; virtual void C31_009B5FB1(cIGZPieCanvas_009B5FB1 *c, int32_t *pts, int32_t i) = 0; virtual void C32_009B5FB1(cIGZPieCanvas_009B5FB1 *c, int32_t *pts, int32_t i) = 0;
	virtual cGZWin *Slot54_009B5FB1() = 0;   // 33
	virtual cIGZWinPie_009B5FB1 *GetWinPie_009B5FB1() = 0;   // 34
};

class cPieWinD4_009B5FB1 : public cGZWinPie_009B5FB1, public cPieIfaceC4_009B5FB1
{
public:
	cPieWinD4_009B5FB1();
	virtual ~cPieWinD4_009B5FB1();
	bool ShutdownD4_009B5FB1();   // 0x009B5E8B (the same function as the Shutdown slot)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V151_009B5FB1();
	virtual void V155_009B5FB1(cIGZPieCanvas_009B5FB1 *c, int32_t a);
	virtual void V156_009B5FB1(cIGZPieCanvas_009B5FB1 *c, int32_t a);
	virtual void V157(cIGZPieCanvas_009B5FB1 *c);
	virtual float V164_009B5FB1(int32_t i);
	virtual float V165_009B5FB1(int32_t i);
	virtual void Refresh_009B5FB1(cIGZPieCanvas_009B5FB1 *win);
	virtual bool Slot43_009B5FB1(cIGZPieCanvas_009B5FB1 *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f);
	virtual void C3_009B5FB1();
	virtual void C4_009B5FB1(cIGZUnknown *o, int32_t v);
	virtual void C5_009B5FB1();
	virtual void C6_009B5FB1();
	virtual void C7_009B5FB1();
	virtual void C8_009B5FB1();
	virtual void C9_009B5FB1();
	virtual void C10_009B5FB1();
	virtual void C11_009B5FB1();
	virtual void C12_009B5FB1();
	virtual void C13_009B5FB1();
	virtual void C14_009B5FB1();
	virtual void C15_009B5FB1();
	virtual void C16_009B5FB1();
	virtual void C17_009B5FB1();
	virtual void C18_009B5FB1();
	virtual void C19_009B5FB1();
	virtual void C20_009B5FB1();
	virtual void C21_009B5FB1();
	virtual void C22_009B5FB1();
	virtual void C23_009B5FB1();
	virtual void C24_009B5FB1();
	virtual int32_t C30_009B5FB1(int32_t i); virtual void C31_009B5FB1(cIGZPieCanvas_009B5FB1 *c, int32_t *pts, int32_t i); virtual void C32_009B5FB1(cIGZPieCanvas_009B5FB1 *c, int32_t *pts, int32_t i);
	virtual cGZWin *Slot54_009B5FB1() { return this; }
	virtual cIGZWinPie_009B5FB1 *GetWinPie_009B5FB1() { return this; }
	int32_t mode;   // +0x230
	std::vector<std::vector<float> > rows;   // +0x234
	std::vector<cElemA_009B5FB1> elems;   // +0x240
	cVec148_009B5FB1 v24c;
	class cIGZPieLegend_009B5FB1 *legend;   // +0x258
	int32_t i25c;
};
extern void __cdecl RZSTLFree_009B5FB1(void *p);   // 0x0090CF63

struct cPieFontKey_009B5FB1
{
	cPieFontKey_009B5FB1(const char *s);   // 0x00408480
	~cPieFontKey_009B5FB1()
	{
		*(void **)this = (void *)0x00A80810;
		if (buf)
			RZSTLFree_009B5FB1(buf);
	}
	void *vptr;
	void *buf;
	uint32_t w[3];
};

// (the font service: slot 11 loads a font by name)
class cIGZPieFontSvc_009B5FB1 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual cIGZUnknown *Load(const cPieFontKey_009B5FB1 &name, int32_t a, int32_t size, int32_t b, int32_t c) = 0;   // 11
};
cIGZPieFontSvc_009B5FB1 *RZGetPieFontSvc_009B5FB1();   // 0x00913D22

#pragma code_seg()

class cIGZPieLegend_009B5FB1 : public cIGZUnknown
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
	virtual void U35_009B5FB1() = 0; virtual void U36_009B5FB1() = 0; virtual void U37_009B5FB1() = 0; virtual void U38_009B5FB1() = 0;
	virtual void U39_009B5FB1() = 0; virtual void U40_009B5FB1() = 0; virtual void U41_009B5FB1() = 0; virtual void U42_009B5FB1() = 0;
	virtual void U43_009B5FB1() = 0; virtual void U44_009B5FB1() = 0; virtual void U45_009B5FB1() = 0; virtual void U46_009B5FB1() = 0;
	virtual void U47_009B5FB1() = 0; virtual void U48_009B5FB1() = 0; virtual void U49_009B5FB1() = 0; virtual void U50_009B5FB1() = 0;
	virtual void U51_009B5FB1() = 0; virtual void U52_009B5FB1() = 0; virtual void U53_009B5FB1() = 0; virtual void U54_009B5FB1() = 0;
	virtual bool BeginDraw(cIGZPieCanvas_009B5FB1 *c) = 0;   // 55
	virtual void EndDraw(cIGZPieCanvas_009B5FB1 *c) = 0;     // 56
};

#pragma code_seg(".text$009B5FB1")
void cPieWinD4_009B5FB1::V157(cIGZPieCanvas_009B5FB1 *c)
{
	int32_t count = rows.size();
	if (count == 0)
		return;
	uint32_t n = rows[0].size();
	if (n == 0)
		return;
	int32_t vertical = mode == 0;
	int32_t i, j;
	int32_t line[4];
	int32_t pt[2];
	if (c->Lock(0x8004))
	{
		for (i = 0; i < count; i++)
		{
			if (elems[i].b8)
			{
				std::vector<float> &row = rows[i];
				n = row.size();
				for (j = 0; j < (int32_t)(n - 1); j++)
				{
					float a = row[j];
					float b = row[j + 1];
					line[0] = C30_009B5FB1(j);
					line[1] = V160_009B5FB1(vertical, a, 1);
					line[2] = C30_009B5FB1(j + 1);
					line[3] = V160_009B5FB1(vertical, b, 1);
					if (mode == 1)
					{
						int32_t t = line[0];
						line[0] = line[3];
						line[3] = line[2];
						line[2] = line[1];
						line[1] = t;
					}
					C32_009B5FB1(c, line, i);
				}
			}
		}
		c->Unlock(0x8004);
	}
	if (legend && legend->BeginDraw(c))
	{
		for (i = 0; i < count; i++)
		{
			if (elems[i].b0)
			{
				std::vector<float> &row = rows[i];
				for (j = 0; j < (int32_t)n; j++)
				{
					float a = row[j];
					pt[0] = C30_009B5FB1(j);
					pt[1] = V160_009B5FB1(vertical, a, 1);
					if (mode == 1)
					{
						int32_t t = pt[0];
						pt[0] = pt[1];
						pt[1] = t;
					}
					C31_009B5FB1(c, pt, i);
				}
			}
		}
		legend->EndDraw(c);
	}
}
// submitted: noratheexplora
