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

// ---- cGZWinPie_009B45CE (provisional name): the family of windows behind the vtables
// 0xADE188 / 0xADE648 / 0xADEA90 / 0xADEEC0 / 0xADF2E8. cGZWin first, with the
// interface cIGZWinPie_009B45CE (iid 0x02CF2351) at +0xD8. The interface methods are numbered
// by vtable slot; members are named by their offset from the interface.

class cPieShape_009B45CE;
class cHtmlCell_009B45CE;
struct cPieRect_009B45CE : cRZRect { cPieRect_009B45CE(); };   // 0x00441A50
extern const float gFloatMin_009B45CE;   // 0x00A81054
extern const float gFloatUnset_009B45CE;   // 0x00B17C1C
class cIGZPieCanvas_009B45CE : public cIGZUnknown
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
	virtual bool Slot29_009B45CE(cIGZUnknown *bmp, const cRZRect *src, const cRZRect *dst, int32_t d) = 0;   // 0x74
};

class cIGZWinPie_009B45CE : public cIGZUnknown
{
public:
	virtual void SetByte54_009B45CE(uint8_t v) = 0;   // 3
	virtual void SetByte55_009B45CE(uint8_t v) = 0;   // 4
	virtual void SetInt50_009B45CE(int32_t v) = 0;   // 5
	virtual void SetInt58_009B45CE(int32_t v) = 0;   // 6
	virtual void SetObject6C_009B45CE(cIGZUnknown *obj) = 0;   // 7
	virtual void SetBytes64_5C_009B45CE(uint8_t a, uint8_t b) = 0;   // 8
	virtual void SetInt68_009B45CE(int32_t v) = 0;   // 9
	virtual void SetInt60_009B45CE(int32_t v) = 0;   // 10
	virtual void SetObject70_009B45CE(cIGZUnknown *obj) = 0;   // 11
	virtual void SetRect08_009B45CE(const cRZRect *rect) = 0;   // 12
	virtual void GetRect08_009B45CE(cRZRect *rect) = 0;   // 13
	virtual void Refresh_009B45CE(cIGZPieCanvas_009B45CE *win) = 0;   // 14
	virtual void SetFloat84_009B45CE(int32_t i, float v) = 0;   // 15
	virtual void SetFloat8C_009B45CE(int32_t i, float v) = 0;   // 16
	virtual void SetInt0C4_009B45CE(int32_t i, int32_t v) = 0;   // 17
	virtual void Slot18() = 0;   // 18
	virtual void Slot19() = 0;   // 19
	virtual void SetRectF4_009B45CE(int32_t i, const cRZRect *rect) = 0;   // 20
	virtual void SetObject11C_009B45CE(int32_t i, cIGZUnknown *obj, int32_t v) = 0;   // 21
	virtual void SetInt13C_009B45CE(int32_t i, int32_t v) = 0;   // 22
	virtual void SetFlag75_009B45CE(int32_t i, int32_t v) = 0;   // 23
	virtual void SetFloat94_009B45CE(int32_t i, float v) = 0;   // 24
	virtual void Slot25(int32_t i, uint32_t n, bool flag) = 0;   // 25
	virtual void SetFlag79_009B45CE(int32_t i, int32_t v) = 0;   // 26
	virtual void SetByteA4_009B45CE(int32_t i, int32_t v) = 0;   // 27
	virtual void SetIntA8_009B45CE(int32_t i, int32_t v) = 0;   // 28
	virtual void SetObject12C_009B45CE(int32_t i, cIGZUnknown *obj, int32_t v) = 0;   // 29
	virtual void SetFlag7D_009B45CE(int32_t i, int32_t v) = 0;   // 30
	virtual void SetIntB8_009B45CE(int32_t v) = 0;   // 31
	virtual void SetFlag77_009B45CE(int32_t i, int32_t v) = 0;   // 32
	virtual void SetFloat9C_009B45CE(int32_t i, float v) = 0;   // 33
	virtual void Slot34(int32_t i, uint32_t n, bool flag) = 0;   // 34
	virtual void SetFlag7B_009B45CE(int32_t i, int32_t v) = 0;   // 35
	virtual void SetIntB0_009B45CE(int32_t i, int32_t v) = 0;   // 36
	virtual void Slot37_009B45CE() = 0;   // 37
	virtual void SetRect30_009B45CE(const cRZRect *rect) = 0;   // 38
	virtual void SetObject40_009B45CE(cIGZUnknown *obj, int32_t v) = 0;   // 39
	virtual void Slot40_009B45CE() = 0;   // 40
	virtual bool Slot41_009B45CE(uint32_t n) = 0;   // 41
	virtual void Slot42_009B45CE() = 0;   // 42
	virtual bool Slot43_009B45CE(cIGZPieCanvas_009B45CE *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f) = 0;   // 43
	virtual void Slot44_009B45CE(cIGZPieCanvas_009B45CE *c, const cRZRect *r, int32_t v, int32_t f) = 0;   // 44
	virtual void Slot45_009B45CE() = 0;   // 45
	virtual bool Slot46(cIGZUnknown *bmp, cIGZPieCanvas_009B45CE *c, const cRZRect *src, const cRZRect *dst) = 0;   // 46
	virtual void Slot47(cPieShape_009B45CE *shape) = 0;   // 47
	virtual void Slot48() = 0;   // 48
	virtual void Slot49() = 0;   // 49
	virtual cPieShape_009B45CE *Slot50() = 0;   // 50
	virtual cPieShape_009B45CE *Slot51_009B45CE() = 0;   // 51
	virtual cPieShape_009B45CE *Slot52_009B45CE() = 0;   // 52
	virtual cPieShape_009B45CE *Slot53_009B45CE() = 0;   // 53
	virtual cGZWin *Slot54_009B45CE() = 0;   // 54
};

class cGZWinPie_009B45CE : public cGZWin, public cIGZWinPie_009B45CE
{
public:
	cGZWinPie_009B45CE();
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
	virtual ~cGZWinPie_009B45CE();
	virtual void V151_009B45CE();   // 151
	virtual void V152_009B45CE(cIGZPieCanvas_009B45CE *c);   // 152
	virtual void V153_009B45CE(cIGZPieCanvas_009B45CE *c);   // 153
	virtual void V154_009B45CE(cIGZPieCanvas_009B45CE *win);   // 154
	virtual void V155(cIGZPieCanvas_009B45CE *c, int32_t a);   // 155
	virtual void V156_009B45CE(cIGZPieCanvas_009B45CE *c, int32_t a);   // 156
	virtual void V157_009B45CE(cIGZPieCanvas_009B45CE *c);   // 157
	virtual void V158_009B45CE(cIGZPieCanvas_009B45CE *c);   // 158
	virtual void V159_009B45CE(cIGZPieCanvas_009B45CE *c);   // 159
	virtual int32_t V160_009B45CE(int32_t axis, float v, int32_t flag);   // 160
	virtual float V161_009B45CE(int32_t axis, int32_t v, int32_t flag);   // 161
	virtual int32_t V162_009B45CE(int32_t i, float f);   // 162
	virtual float V163_009B45CE(int32_t i, int32_t v);   // 163
	virtual float V164_009B45CE(int32_t i);   // 164
	virtual float V165_009B45CE(int32_t i);   // 165
	virtual void V166_009B45CE(int32_t i);   // 166
	virtual int32_t V167_009B45CE(int32_t axis, int32_t v);   // 167
	virtual int32_t V168_009B45CE(int32_t axis, int32_t v);   // 168
	virtual int32_t V169_009B45CE(int32_t i);   // 169
	virtual void V170_009B45CE();   // 170
	virtual void V171_009B45CE(cRZRect *rect);   // 171
	virtual void V172_009B45CE(cRZRect *rect);   // 172
	virtual void V173_009B45CE(int32_t i, cRZRect *rect);   // 173
	virtual void V174_009B45CE(int32_t i, float *out);   // 174
	virtual void V175_009B45CE(int32_t i, float *out);   // 175
	virtual void V176_009B45CE(int32_t i, float *out);   // 176
	virtual void V177_009B45CE(int32_t i, float *out);   // 177
	virtual void SetByte54_009B45CE(uint8_t v);
	virtual void SetByte55_009B45CE(uint8_t v);
	virtual void SetInt50_009B45CE(int32_t v);
	virtual void SetInt58_009B45CE(int32_t v);
	virtual void SetObject6C_009B45CE(cIGZUnknown *obj);
	virtual void SetBytes64_5C_009B45CE(uint8_t a, uint8_t b);
	virtual void SetInt68_009B45CE(int32_t v);
	virtual void SetInt60_009B45CE(int32_t v);
	virtual void SetObject70_009B45CE(cIGZUnknown *obj);
	virtual void SetRect08_009B45CE(const cRZRect *rect);
	virtual void GetRect08_009B45CE(cRZRect *rect);
	virtual void Refresh_009B45CE(cIGZPieCanvas_009B45CE *win);
	virtual void SetFloat84_009B45CE(int32_t i, float v);
	virtual void SetFloat8C_009B45CE(int32_t i, float v);
	virtual void SetInt0C4_009B45CE(int32_t i, int32_t v);
	virtual void Slot18();
	virtual void Slot19();
	virtual void SetRectF4_009B45CE(int32_t i, const cRZRect *rect);
	virtual void SetObject11C_009B45CE(int32_t i, cIGZUnknown *obj, int32_t v);
	virtual void SetInt13C_009B45CE(int32_t i, int32_t v);
	virtual void SetFlag75_009B45CE(int32_t i, int32_t v);
	virtual void SetFloat94_009B45CE(int32_t i, float v);
	virtual void Slot25(int32_t i, uint32_t n, bool flag);
	virtual void SetFlag79_009B45CE(int32_t i, int32_t v);
	virtual void SetByteA4_009B45CE(int32_t i, int32_t v);
	virtual void SetIntA8_009B45CE(int32_t i, int32_t v);
	virtual void SetObject12C_009B45CE(int32_t i, cIGZUnknown *obj, int32_t v);
	virtual void SetFlag7D_009B45CE(int32_t i, int32_t v);
	virtual void SetIntB8_009B45CE(int32_t v);
	virtual void SetFlag77_009B45CE(int32_t i, int32_t v);
	virtual void SetFloat9C_009B45CE(int32_t i, float v);
	virtual void Slot34(int32_t i, uint32_t n, bool flag);
	virtual void SetFlag7B_009B45CE(int32_t i, int32_t v);
	virtual void SetIntB0_009B45CE(int32_t i, int32_t v);
	virtual void Slot37_009B45CE();
	virtual void SetRect30_009B45CE(const cRZRect *rect);
	virtual void SetObject40_009B45CE(cIGZUnknown *obj, int32_t v);
	virtual void Slot40_009B45CE();
	virtual bool Slot41_009B45CE(uint32_t n);
	virtual void Slot42_009B45CE();
	virtual bool Slot43_009B45CE(cIGZPieCanvas_009B45CE *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f);
	virtual void Slot44_009B45CE(cIGZPieCanvas_009B45CE *c, const cRZRect *r, int32_t v, int32_t f);
	virtual void Slot45_009B45CE();
	virtual bool Slot46(cIGZUnknown *bmp, cIGZPieCanvas_009B45CE *c, const cRZRect *src, const cRZRect *dst);
	virtual void Slot47(cPieShape_009B45CE *shape);
	virtual void Slot48();
	virtual void Slot49();
	virtual cPieShape_009B45CE *Slot50();
	virtual cPieShape_009B45CE *Slot51_009B45CE();
	virtual cPieShape_009B45CE *Slot52_009B45CE();
	virtual cPieShape_009B45CE *Slot53_009B45CE();
	virtual cGZWin *Slot54_009B45CE();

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
	cPieRect_009B45CE rectF4[2];           // +0x1CC
	int32_t m114, m118;
	cIGZUnknown *obj11C[2];       // +0x1F4
	int32_t i124[2];              // +0x1FC
	cIGZUnknown *obj12C[2];       // +0x204
	int32_t i134[2];              // +0x20C
	int32_t i13C[2];              // +0x214
	uint32_t g144;
	void *buf148;                 // +0x220
	uint32_t cap14C;              // +0x224
	std::list<cHtmlCell_009B45CE *> shapes;   // +0x228
};

#include <vector>
#pragma warning(disable: 4355)

// ---- the derived windows of the cGZWinPie_009B45CE family (names inferred). Each derives from
// cGZWinPie_009B45CE plus an abstract interface at +0x22C (its own QueryInterface/AddRef/Release,
// own methods, and some that mirror the virtuals of cGZWinPie_009B45CE).
struct cVec148_009B45CE { cVec148_009B45CE() : a(0), b(0), c(0) {} uint32_t a, b, c; ~cVec148_009B45CE(); };   // 0x00419140
struct cVecS65EE_009B45CE { cVecS65EE_009B45CE() : a(0), b(0), c(0) {} uint32_t a, b, c; ~cVecS65EE_009B45CE(); };   // 0x009965EE

struct cElemA_009B45CE
{
	uint8_t b0, b1;
	int32_t i4;
	uint8_t b8;
	int32_t iC;
	int32_t i10;
	cRZString s;   // +0x14
	cElemA_009B45CE &operator=(const cElemA_009B45CE &o);   // 0x009B974E
};

struct cElemB_009B45CE
{
	uint8_t b0;
	int32_t i4;
	uint8_t b8;
	int32_t iC;
	int32_t i10;
	cRZString s;   // +0x14
	cElemB_009B45CE();   // 0x009B74CE
	cElemB_009B45CE &operator=(const cElemB_009B45CE &o);   // 0x009B978D
};

struct cElemC_009B45CE
{
	uint8_t b0;
	int32_t i4;
	int32_t i8;
	cRZString s;   // +0xC
	uint8_t b20;
	cElemC_009B45CE();   // 0x009B74F0
	cElemC_009B45CE &operator=(const cElemC_009B45CE &o);   // 0x009B97C6
};

struct cElemD_009B45CE
{
	int32_t i0, i4;
	cRZString s;   // +8
	cElemD_009B45CE();   // 0x009B750D
	cElemD_009B45CE &operator=(const cElemD_009B45CE &o);   // 0x009B97FB
};

// ---- 0x00ADE648
class cPieIfaceC1_009B45CE
{
public:
	cPieIfaceC1_009B45CE() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3_009B45CE() = 0; virtual void C4_009B45CE() = 0; virtual void C5_009B45CE() = 0; virtual void C6_009B45CE() = 0;
	virtual void C7_009B45CE() = 0; virtual void C8_009B45CE() = 0; virtual void C9_009B45CE() = 0; virtual void C10_009B45CE() = 0;
	virtual void C11_009B45CE() = 0; virtual void C12_009B45CE() = 0; virtual void C13_009B45CE() = 0; virtual void C14_009B45CE() = 0;
	virtual void C15_009B45CE() = 0; virtual void C16_009B45CE() = 0; virtual void C17_009B45CE() = 0; virtual void C18_009B45CE() = 0;
	virtual void C19_009B45CE() = 0; virtual void C20_009B45CE() = 0; virtual void C21_009B45CE() = 0; virtual void C22_009B45CE() = 0;
	virtual void C23_009B45CE() = 0; virtual int32_t C24_009B45CE(uint32_t a, uint32_t b) = 0; virtual void C25_009B45CE() = 0; virtual void C26_009B45CE() = 0;
	virtual void C27_009B45CE() = 0; virtual void C28_009B45CE() = 0;
	virtual void Slot40_009B45CE() = 0;   // 29
	virtual void Refresh_009B45CE(cIGZPieCanvas_009B45CE *win) = 0;   // 30
	virtual void V157_009B45CE(cIGZPieCanvas_009B45CE *c) = 0;   // 31
	virtual void C32_009B45CE() = 0; virtual void C33_009B45CE() = 0;
	virtual float V164_009B45CE(int32_t i) = 0;   // 34
	virtual float V165_009B45CE(int32_t i) = 0;   // 35
	virtual void C36_009B45CE() = 0; virtual int32_t C37_009B45CE() = 0;
	virtual cGZWin *Slot54_009B45CE() = 0;   // 38
	virtual cIGZWinPie_009B45CE *GetWinPie_009B45CE() = 0;   // 39
};

class cPieWinBar_009B45CE : public cGZWinPie_009B45CE, public cPieIfaceC1_009B45CE
{
public:
	cPieWinBar_009B45CE();
	virtual ~cPieWinBar_009B45CE();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V155(cIGZPieCanvas_009B45CE *c, int32_t a);
	virtual void V156_009B45CE(cIGZPieCanvas_009B45CE *c, int32_t a);
	virtual void V157_009B45CE(cIGZPieCanvas_009B45CE *c);
	virtual float V164_009B45CE(int32_t i);
	virtual float V165_009B45CE(int32_t i);
	virtual void Refresh_009B45CE(cIGZPieCanvas_009B45CE *win);
	virtual void Slot40_009B45CE();
	virtual cGZWin *Slot54_009B45CE();
	virtual void C3_009B45CE(); virtual void C4_009B45CE(); virtual void C5_009B45CE(); virtual void C6_009B45CE();
	virtual void C7_009B45CE(); virtual void C8_009B45CE(); virtual void C9_009B45CE(); virtual void C10_009B45CE();
	virtual void C11_009B45CE(); virtual void C12_009B45CE(); virtual void C13_009B45CE(); virtual void C14_009B45CE();
	virtual void C15_009B45CE(); virtual void C16_009B45CE(); virtual void C17_009B45CE(); virtual void C18_009B45CE();
	virtual void C19_009B45CE(); virtual void C20_009B45CE(); virtual void C21_009B45CE(); virtual void C22_009B45CE();
	virtual void C23_009B45CE(); virtual int32_t C24_009B45CE(uint32_t a, uint32_t b); virtual void C25_009B45CE(); virtual void C26_009B45CE();
	virtual void C27_009B45CE(); virtual void C28_009B45CE();
	virtual void C32_009B45CE(); virtual void C33_009B45CE();
	virtual void C36_009B45CE(); virtual int32_t C37_009B45CE();
	virtual cIGZWinPie_009B45CE *GetWinPie_009B45CE() { return this; }
	int32_t mode;
	int32_t flag;
	std::vector<std::vector<float> > rows;   // +0x238
	std::vector<cElemB_009B45CE> elems;   // +0x244
	cVec148_009B45CE v250;   // +0x250
	float f25c, f260, f264;
};

// ---- 0x00ADEA90
class cPieIfaceC2_009B45CE
{
public:
	cPieIfaceC2_009B45CE() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3_009B45CE() = 0; virtual void C4_009B45CE() = 0; virtual void C5_009B45CE() = 0; virtual void C6_009B45CE() = 0;
	virtual void C7_009B45CE() = 0; virtual void C8_009B45CE() = 0; virtual void C9_009B45CE() = 0; virtual void C10_009B45CE() = 0;
	virtual void C11_009B45CE() = 0; virtual void C12_009B45CE() = 0; virtual void C13_009B45CE() = 0; virtual void C14_009B45CE() = 0;
	virtual void C15_009B45CE() = 0; virtual void C16_009B45CE() = 0; virtual void C17_009B45CE() = 0; virtual void C18_009B45CE() = 0;
	virtual void C19_009B45CE() = 0; virtual void C20_009B45CE() = 0; virtual void C21_009B45CE() = 0;
	virtual void V172_009B45CE(cRZRect *rect) = 0;   // 22
	virtual void V174_009B45CE(int32_t i, float *out) = 0;   // 23
	virtual void V175_009B45CE(int32_t i, float *out) = 0;   // 24
	virtual float V164_009B45CE(int32_t i) = 0;   // 25
	virtual float V165_009B45CE(int32_t i) = 0;   // 26
	virtual void Refresh_009B45CE(cIGZPieCanvas_009B45CE *win) = 0;   // 27
	virtual void V157_009B45CE(cIGZPieCanvas_009B45CE *c) = 0;   // 28
	virtual void V151_009B45CE() = 0;   // 29
	virtual void C30_009B45CE(cIGZPieCanvas_009B45CE *c, int32_t *pt, int32_t row) = 0;
	virtual cGZWin *Slot54_009B45CE() = 0;   // 31
	virtual cIGZWinPie_009B45CE *GetWinPie_009B45CE() = 0;   // 32
};

class cPieWinB2_009B45CE : public cGZWinPie_009B45CE, public cPieIfaceC2_009B45CE
{
public:
	cPieWinB2_009B45CE();
	virtual ~cPieWinB2_009B45CE();
	bool ShutdownB2_009B45CE();   // 0x009B625F (the same function as the Shutdown slot)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V151_009B45CE();
	virtual void V157_009B45CE(cIGZPieCanvas_009B45CE *c);
	virtual float V164_009B45CE(int32_t i);
	virtual float V165_009B45CE(int32_t i);
	virtual void V172_009B45CE(cRZRect *rect);
	virtual void V174_009B45CE(int32_t i, float *out);
	virtual void V175_009B45CE(int32_t i, float *out);
	virtual void Refresh_009B45CE(cIGZPieCanvas_009B45CE *win);
	virtual cGZWin *Slot54_009B45CE();
	virtual void C3_009B45CE(); virtual void C4_009B45CE(); virtual void C5_009B45CE(); virtual void C6_009B45CE();
	virtual void C7_009B45CE(); virtual void C8_009B45CE(); virtual void C9_009B45CE(); virtual void C10_009B45CE();
	virtual void C11_009B45CE(); virtual void C12_009B45CE(); virtual void C13_009B45CE(); virtual void C14_009B45CE();
	virtual void C15_009B45CE(); virtual void C16_009B45CE(); virtual void C17_009B45CE(); virtual void C18_009B45CE();
	virtual void C19_009B45CE(); virtual void C20_009B45CE(); virtual void C21_009B45CE();
	virtual void C30_009B45CE(cIGZPieCanvas_009B45CE *c, int32_t *pt, int32_t row);
	virtual cIGZWinPie_009B45CE *GetWinPie_009B45CE();
	uint8_t flag230;
	cVecS65EE_009B45CE strs;   // +0x234
	std::vector<cElemC_009B45CE> elems;   // +0x240
	int32_t i24c;
	int32_t i250;
};

// ---- 0x00ADEEC0
class cPieIfaceC3_009B45CE
{
public:
	cPieIfaceC3_009B45CE() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool Init() = 0;   // 3
	virtual bool Shutdown() = 0;   // 4
	virtual void C5_009B45CE() = 0; virtual void C6_009B45CE() = 0; virtual void C7_009B45CE() = 0; virtual void C8_009B45CE() = 0;
	virtual void C9_009B45CE() = 0; virtual void C10_009B45CE() = 0;
	virtual void Refresh_009B45CE(cIGZPieCanvas_009B45CE *win) = 0;   // 11
	virtual void V157_009B45CE(cIGZPieCanvas_009B45CE *c) = 0;   // 12
	virtual void SetRect08_009B45CE(const cRZRect *rect) = 0;   // 13
	virtual void C14_009B45CE() = 0; virtual void C15_009B45CE() = 0; virtual void C16_009B45CE() = 0; virtual void C17_009B45CE() = 0;
	virtual void C18_009B45CE() = 0; virtual void C19_009B45CE() = 0; virtual void C20_009B45CE() = 0; virtual void C21_009B45CE() = 0;
	virtual void C22_009B45CE() = 0; virtual void C23_009B45CE() = 0; virtual void C24_009B45CE() = 0; virtual void C25_009B45CE() = 0;
	virtual void C26_009B45CE() = 0; virtual void C27_009B45CE() = 0; virtual void C28_009B45CE() = 0;
	virtual cGZWin *Slot54_009B45CE() = 0;   // 29
	virtual cIGZWinPie_009B45CE *GetWinPie_009B45CE() = 0;   // 30
};

class cPieWinC3_009B45CE : public cGZWinPie_009B45CE, public cPieIfaceC3_009B45CE
{
public:
	cPieWinC3_009B45CE();
	virtual ~cPieWinC3_009B45CE();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V151_009B45CE();
	virtual void V157_009B45CE(cIGZPieCanvas_009B45CE *c);
	virtual void SetRect08_009B45CE(const cRZRect *rect);
	virtual void Refresh_009B45CE(cIGZPieCanvas_009B45CE *win);
	virtual cGZWin *Slot54_009B45CE();
	virtual void C5_009B45CE(); virtual void C6_009B45CE(); virtual void C7_009B45CE(); virtual void C8_009B45CE();
	virtual void C9_009B45CE(); virtual void C10_009B45CE();
	virtual void C14_009B45CE(); virtual void C15_009B45CE(); virtual void C16_009B45CE(); virtual void C17_009B45CE();
	virtual void C18_009B45CE(); virtual void C19_009B45CE(); virtual void C20_009B45CE(); virtual void C21_009B45CE();
	virtual void C22_009B45CE(); virtual void C23_009B45CE(); virtual void C24_009B45CE(); virtual void C25_009B45CE();
	virtual void C26_009B45CE(); virtual void C27_009B45CE(); virtual void C28_009B45CE();
	virtual cIGZWinPie_009B45CE *GetWinPie_009B45CE();
	int32_t i230;
	bool b234;
	std::vector<int32_t> v238;
	int32_t i244;
	std::vector<cElemD_009B45CE> elems;   // +0x248
	float f254;
	int32_t i258;
	int32_t i25c;
	int32_t i260, i264;
	cRZRect r268;
	cRZRect z278;
	int32_t i288;
};

// ---- 0x00ADF2E8 (its thunks and the later slots live in game code at 0x0076B6xx)
class cPieIfaceC4_009B45CE
{
public:
	cPieIfaceC4_009B45CE() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3_009B45CE() = 0;
	virtual void C4_009B45CE(cIGZUnknown *o, int32_t v) = 0;
	virtual void C5_009B45CE() = 0;
	virtual void C6_009B45CE() = 0;
	virtual void C7_009B45CE() = 0;
	virtual void C8_009B45CE() = 0;
	virtual void C9_009B45CE() = 0;
	virtual void C10_009B45CE() = 0;
	virtual void C11_009B45CE() = 0;
	virtual void C12_009B45CE() = 0;
	virtual void C13_009B45CE() = 0;
	virtual void C14_009B45CE() = 0;
	virtual void C15_009B45CE() = 0;
	virtual void C16_009B45CE() = 0;
	virtual void C17_009B45CE() = 0;
	virtual void C18_009B45CE() = 0;
	virtual void C19_009B45CE() = 0;
	virtual void C20_009B45CE() = 0;
	virtual void C21_009B45CE() = 0;
	virtual void C22_009B45CE() = 0;
	virtual void C23_009B45CE() = 0;
	virtual void C24_009B45CE() = 0;
	virtual float V164_009B45CE(int32_t i) = 0;   // 25
	virtual float V165_009B45CE(int32_t i) = 0;   // 26
	virtual void Refresh_009B45CE(cIGZPieCanvas_009B45CE *win) = 0;   // 27
	virtual void V157_009B45CE(cIGZPieCanvas_009B45CE *c) = 0;   // 28
	virtual void V151_009B45CE() = 0;   // 29
	virtual int32_t C30_009B45CE(int32_t i) = 0; virtual void C31_009B45CE() = 0; virtual void C32_009B45CE() = 0;
	virtual cGZWin *Slot54_009B45CE() = 0;   // 33
	virtual cIGZWinPie_009B45CE *GetWinPie_009B45CE() = 0;   // 34
};

class cPieWinD4_009B45CE : public cGZWinPie_009B45CE, public cPieIfaceC4_009B45CE
{
public:
	cPieWinD4_009B45CE();
	virtual ~cPieWinD4_009B45CE();
	bool ShutdownD4_009B45CE();   // 0x009B5E8B (the same function as the Shutdown slot)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V151_009B45CE();
	virtual void V155(cIGZPieCanvas_009B45CE *c, int32_t a);
	virtual void V156_009B45CE(cIGZPieCanvas_009B45CE *c, int32_t a);
	virtual void V157_009B45CE(cIGZPieCanvas_009B45CE *c);
	virtual float V164_009B45CE(int32_t i);
	virtual float V165_009B45CE(int32_t i);
	virtual void Refresh_009B45CE(cIGZPieCanvas_009B45CE *win);
	virtual bool Slot43_009B45CE(cIGZPieCanvas_009B45CE *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f);
	virtual void C3_009B45CE();
	virtual void C4_009B45CE(cIGZUnknown *o, int32_t v);
	virtual void C5_009B45CE();
	virtual void C6_009B45CE();
	virtual void C7_009B45CE();
	virtual void C8_009B45CE();
	virtual void C9_009B45CE();
	virtual void C10_009B45CE();
	virtual void C11_009B45CE();
	virtual void C12_009B45CE();
	virtual void C13_009B45CE();
	virtual void C14_009B45CE();
	virtual void C15_009B45CE();
	virtual void C16_009B45CE();
	virtual void C17_009B45CE();
	virtual void C18_009B45CE();
	virtual void C19_009B45CE();
	virtual void C20_009B45CE();
	virtual void C21_009B45CE();
	virtual void C22_009B45CE();
	virtual void C23_009B45CE();
	virtual void C24_009B45CE();
	virtual int32_t C30_009B45CE(int32_t i); virtual void C31_009B45CE(); virtual void C32_009B45CE();
	virtual cGZWin *Slot54_009B45CE() { return this; }
	virtual cIGZWinPie_009B45CE *GetWinPie_009B45CE() { return this; }
	int32_t mode;   // +0x230
	std::vector<std::vector<float> > rows;   // +0x234
	std::vector<cElemA_009B45CE> elems;   // +0x240
	cVec148_009B45CE v24c;
	int32_t i258;
	int32_t i25c;
};
extern void __cdecl RZSTLFree_009B45CE(void *p);   // 0x0090CF63

struct cPieFontKey_009B45CE
{
	cPieFontKey_009B45CE(const char *s);   // 0x00408480
	~cPieFontKey_009B45CE()
	{
		*(void **)this = (void *)0x00A80810;
		if (buf)
			RZSTLFree_009B45CE(buf);
	}
	void *vptr;
	void *buf;
	uint32_t w[3];
};

// (the font service: slot 11 loads a font by name)
class cIGZPieFontSvc_009B45CE : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual cIGZUnknown *Load(const cPieFontKey_009B45CE &name, int32_t a, int32_t size, int32_t b, int32_t c) = 0;   // 11
};
cIGZPieFontSvc_009B45CE *RZGetPieFontSvc_009B45CE();   // 0x00913D22
#pragma code_seg(".text$009B45CE")
void cPieWinD4_009B45CE::V155(cIGZPieCanvas_009B45CE *c, int32_t flags)
{
	if (mode == 0 && (flags & 2))
		cGZWinPie_009B45CE::V155(c, 2);
	if (mode == 1 && (flags & 1))
		cGZWinPie_009B45CE::V155(c, 1);

	if (!flags75[0] && !flags77[0] && !flags75[1] && !flags77[1])
		return;
	if (rows.size() == 0)
		return;
	if (!c->Lock(0x8004))
		return;

	cRZRect minorLine, majorLine;
	int32_t position;   // the second loop still reads the value the first one left here, as the original does
	uint32_t count, i;   // one i for both loops: the original keeps it in one stack slot
	if (mode == 0 && (flags & 1) && (flags75[0] || flags77[0]))
	{
		if (flags75[0])
		{
			minorLine.bottom = rect08.bottom + iA8[0];
			minorLine.top = flags79[0] ? rect08.top : rect08.bottom;
		}
		if (flags77[0])
		{
			majorLine.bottom = rect08.bottom + iB0[0];
			majorLine.top = flags7B[0] ? rect08.top : rect08.bottom;
		}
		for (i = 0, count = rows[0].size(); i < count; i++)
		{
			position = C30_009B45CE(i);
			if (flags77[0])
			{
				if (i == 0)
					majorLine.left = majorLine.right = rect08.left;
				else if (i == count - 1)
					majorLine.left = majorLine.right = rect08.right;
				else
					majorLine.left = majorLine.right = position;
				Slot43_009B45CE(c, majorLine.left, majorLine.top, majorLine.right, majorLine.bottom, (cIGZUnknown *)iB8, 1);
			}
			if (flags75[0] && i + 1 < count)
			{
				minorLine.left = minorLine.right = (C30_009B45CE(i + 1) + position) / 2;
				Slot43_009B45CE(c, minorLine.left, minorLine.top, minorLine.right, minorLine.bottom, (cIGZUnknown *)iB8, 1);
			}
		}
	}
	if (mode == 1 && (flags & 2) && (flags75[1] || flags77[1]))
	{
		if (flags75[1])
		{
			minorLine.left = rect08.left - iA8[1];
			minorLine.right = flags79[1] ? rect08.right : rect08.left;
		}
		if (flags77[1])
		{
			majorLine.left = rect08.left - iB0[1];
			majorLine.right = flags7B[1] ? rect08.right : rect08.left;
		}
		for (i = 0, count = rows[0].size(); i < count; i++)
		{
			int32_t y = C30_009B45CE(i);
			if (flags77[1])
			{
				if (i == 0)
					majorLine.top = majorLine.bottom = rect08.top;
				else if (i == count - 1)
					majorLine.top = majorLine.bottom = rect08.bottom;
				else
					majorLine.top = majorLine.bottom = y;
				Slot43_009B45CE(c, majorLine.left, majorLine.top, majorLine.right, majorLine.bottom, (cIGZUnknown *)iB8, 1);
			}
			if (flags75[1] && i + 1 < count)
			{
				minorLine.top = minorLine.bottom = (C30_009B45CE(i + 1) + position) / 2;
				Slot43_009B45CE(c, minorLine.left, minorLine.top, minorLine.right, minorLine.bottom, (cIGZUnknown *)iB8, 1);
			}
		}
	}
	c->Unlock(0x8004);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
