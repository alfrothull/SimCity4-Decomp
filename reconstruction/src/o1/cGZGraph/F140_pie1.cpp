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
	virtual void SetStringCC(int32_t i, const cRZString &s, bool reset) = 0;   // 19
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
	virtual void SetString1C(const cRZString &s, bool reset) = 0;   // 37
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
	virtual void Slot48(cPieShape *shape) = 0;   // 48
	virtual void Slot49() = 0;   // 49
	virtual cPieShape *Slot50() = 0;   // 50
	virtual cPieShape *Slot51() = 0;   // 51
	virtual cPieShape *Slot52() = 0;   // 52
	virtual cPieShape *Slot53() = 0;   // 53
	virtual void Slot54() = 0;   // 54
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
	virtual void SetStringCC(int32_t i, const cRZString &s, bool reset);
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
	virtual void SetString1C(const cRZString &s, bool reset);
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
	virtual void Slot48(cPieShape *shape);
	virtual void Slot49();
	virtual cPieShape *Slot50();
	virtual cPieShape *Slot51();
	virtual cPieShape *Slot52();
	virtual cPieShape *Slot53();
	virtual void Slot54();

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

// ---- shape objects the pie windows draw (names inferred): a base with a
// virtual destructor and a Draw slot, and four derived kinds.
class cIGZPieImage : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual const cRZRect *GetRect() = 0;   // 12
};

class cPieShape
{
public:
	virtual ~cPieShape() {}   // 0x009B4023
	virtual void Draw(cIGZWinPie *target, cIGZPieCanvas *c) {}   // 0x0096E960
	uint32_t m4;
};

class cPieShapeObj : public cPieShape
{
public:
	cPieShapeObj();
	virtual ~cPieShapeObj();
	virtual void Draw(cIGZWinPie *target, cIGZPieCanvas *c);
	virtual bool Slot2() { return true; }
	virtual void SetObject(cIGZPieImage *img);
	cIGZPieImage *obj;
	int32_t x, y;
	bool flag;
};

class cPieShapeLine : public cPieShape
{
public:
	cPieShapeLine() : obj(0), v1c(1) {}
	virtual void Draw(cIGZWinPie *target, cIGZPieCanvas *c);
	cRZRect rect;
	cIGZUnknown *obj;
	int32_t v1c;
};

class cPieShapeFill : public cPieShape
{
public:
	cPieShapeFill();
	virtual void Draw(cIGZWinPie *target, cIGZPieCanvas *c);
	cRZRect rect;
	bool b18;
	int32_t i1c;
	int32_t i20;
	bool b24;
	int32_t i28;
};

class cPieShapeRadial : public cPieShape
{
public:
	cPieShapeRadial();
	virtual void Draw(cIGZWinPie *target, cIGZPieCanvas *c);
	cRZRect rect;
	cIGZUnknown *obj;
	int32_t i1c;
	bool b20, b21;
	int32_t i24;
	float f28;
};

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl tan(double);

extern void __cdecl FUN_00931180(cIGZPieCanvas *c, const cRZRect *r, int32_t v, int32_t f);

// (a derived window re-exporting Slot43)
class cPieWinD4F : public cGZWinPie
{
public:
	virtual bool Slot43(cIGZPieCanvas *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f);
};

#pragma code_seg(".text$009B293A")
bool cPieWinD4F::Slot43(cIGZPieCanvas *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f)
{
	return cGZWinPie::Slot43(c, a, b, d, e, o, f);
}

#pragma code_seg(".text$009BA932")
void cGZWinPie::SetStringCC(int32_t i, const cRZString &s, bool reset)
{
	strsCC[i] = s;
	if (reset)
		rectF4[i].left = 0x7fffffff;
}

#pragma code_seg(".text$009BA967")
void cGZWinPie::SetString1C(const cRZString &s, bool reset)
{
	str1C = s;
	if (reset)
		rect30.left = 0x7fffffff;
}

#pragma code_seg(".text$009B6A64")
void cGZWinPie::Slot47(cPieShape *shape)
{
	shapes.push_back(*(cHtmlCell **)&shape);
}
#pragma code_seg(".text$009B695C")
void cGZWinPie::Slot48(cPieShape *shape)
{
	shapes.remove(*(cHtmlCell **)&shape);
}
#pragma code_seg()
