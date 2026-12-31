// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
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
	virtual void Refresh(cIGZWin *win) = 0;   // 14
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
	virtual void Slot25(int32_t i, int32_t n, bool flag) = 0;   // 25
	virtual void SetFlag79(int32_t i, int32_t v) = 0;   // 26
	virtual void SetByteA4(int32_t i, int32_t v) = 0;   // 27
	virtual void SetIntA8(int32_t i, int32_t v) = 0;   // 28
	virtual void SetObject12C(int32_t i, cIGZUnknown *obj, int32_t v) = 0;   // 29
	virtual void SetFlag7D(int32_t i, int32_t v) = 0;   // 30
	virtual void SetIntB8(int32_t v) = 0;   // 31
	virtual void SetFlag77(int32_t i, int32_t v) = 0;   // 32
	virtual void SetFloat9C(int32_t i, float v) = 0;   // 33
	virtual void Slot34(int32_t i, int32_t n, bool flag) = 0;   // 34
	virtual void SetFlag7B(int32_t i, int32_t v) = 0;   // 35
	virtual void SetIntB0(int32_t i, int32_t v) = 0;   // 36
	virtual void Slot37() = 0;   // 37
	virtual void SetRect30(const cRZRect *rect) = 0;   // 38
	virtual void SetObject40(cIGZUnknown *obj, int32_t v) = 0;   // 39
	virtual void Slot40() = 0;   // 40
	virtual void Slot41() = 0;   // 41
	virtual void Slot42() = 0;   // 42
	virtual void Slot43() = 0;   // 43
	virtual void Slot44() = 0;   // 44
	virtual void Slot45() = 0;   // 45
	virtual void Slot46() = 0;   // 46
	virtual void Slot47() = 0;   // 47
	virtual void Slot48() = 0;   // 48
	virtual void Slot49() = 0;   // 49
	virtual void Slot50() = 0;   // 50
	virtual void Slot51() = 0;   // 51
	virtual void Slot52() = 0;   // 52
	virtual void Slot53() = 0;   // 53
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
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual bool GZPaint();
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZWinPie();
	virtual void V151();   // 151
	virtual void V152(cIGZWin *win);   // 152
	virtual void V153(cIGZWin *win);   // 153
	virtual void V154(cIGZWin *win);   // 154
	virtual void V155(int32_t a, cIGZWin *win);   // 155
	virtual void V156(int32_t a, cIGZWin *win);   // 156
	virtual void V157(cIGZWin *win);   // 157
	virtual void V158(cIGZWin *win);   // 158
	virtual void V159(cIGZWin *win);   // 159
	virtual void V160();   // 160
	virtual void V161();   // 161
	virtual void V162();   // 162
	virtual void V163();   // 163
	virtual float V164(int32_t i);   // 164
	virtual float V165(int32_t i);   // 165
	virtual void V166(int32_t i);   // 166
	virtual int32_t V167(int32_t axis, int32_t v);   // 167
	virtual int32_t V168(int32_t axis, int32_t v);   // 168
	virtual void V169();   // 169
	virtual void V170();   // 170
	virtual void V171(cRZRect *rect);   // 171
	virtual void V172();   // 172
	virtual void V173();   // 173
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
	virtual void Refresh(cIGZWin *win);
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
	virtual void Slot25(int32_t i, int32_t n, bool flag);
	virtual void SetFlag79(int32_t i, int32_t v);
	virtual void SetByteA4(int32_t i, int32_t v);
	virtual void SetIntA8(int32_t i, int32_t v);
	virtual void SetObject12C(int32_t i, cIGZUnknown *obj, int32_t v);
	virtual void SetFlag7D(int32_t i, int32_t v);
	virtual void SetIntB8(int32_t v);
	virtual void SetFlag77(int32_t i, int32_t v);
	virtual void SetFloat9C(int32_t i, float v);
	virtual void Slot34(int32_t i, int32_t n, bool flag);
	virtual void SetFlag7B(int32_t i, int32_t v);
	virtual void SetIntB0(int32_t i, int32_t v);
	virtual void Slot37();
	virtual void SetRect30(const cRZRect *rect);
	virtual void SetObject40(cIGZUnknown *obj, int32_t v);
	virtual void Slot40();
	virtual void Slot41();
	virtual void Slot42();
	virtual void Slot43();
	virtual void Slot44();
	virtual void Slot45();
	virtual void Slot46();
	virtual void Slot47();
	virtual void Slot48();
	virtual void Slot49();
	virtual void Slot50();
	virtual void Slot51();
	virtual void Slot52();
	virtual void Slot53();
	virtual void Slot54();

protected:
	uint8_t gap04[4];
	cRZRect rect08;               // +0xE0
	uint32_t value18;             // +0xF0
	uint32_t value1C;             // +0xF4
	uint8_t gap20[16];
	cRZRect rect30;               // +0x108
	cIGZUnknown *obj40;           // +0x118
	int32_t int44;                // +0x11C
	int32_t int48;                // +0x120
	uint8_t gap4C[4];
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
	uint8_t gapBC[8];
	int32_t iC4[2];               // +0x19C
	uint8_t gapCC[40];
	cRZRect rectF4[2];            // +0x1CC
	uint8_t gap114[8];
	cIGZUnknown *obj11C[2];       // +0x1F4
	int32_t i124[2];              // +0x1FC
	cIGZUnknown *obj12C[2];       // +0x204
	int32_t i134[2];              // +0x20C
	int32_t i13C[2];              // +0x214
	uint8_t gap144[16];
};

#pragma code_seg(".text$009B1E73")
bool cGZWinPie::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x02CF2351)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinPie *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009B1E4A")
bool cGZWinPie::Init()
{
	if (IsInitialized())
		return true;
	SetFlag(0x10000, true);
	return cGZWin::Init();
}

#pragma code_seg(".text$009B1EA0")
bool cGZWinPie::GZPaint()
{
	Refresh(NULL);
	return true;
}

#pragma code_seg(".text$009B1EB0")
bool cGZWinPie::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
	CaptureMouse();
	return true;
}

#pragma code_seg(".text$009B1EBA")
bool cGZWinPie::GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags)
{
	if (IsMouseCaptured())
		ReleaseMouse();
	return true;
}

#pragma code_seg(".text$009B1ED3")
bool cGZWinPie::GZOnMouseMove(int32_t x, int32_t z, uint32_t flags)
{
	if (IsMouseCaptured())
		IsPointInWindowWindowCoordinates(x, z);
	return true;
}

#pragma code_seg(".text$009B1EF7")
void cGZWinPie::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	cGZWin::SetArea(left, top, right, bottom);
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009B1F1D")
void cGZWinPie::SetRect08(const cRZRect *rect)
{
	rect08 = *rect;
}

#pragma code_seg(".text$009B1F2F")
void cGZWinPie::GetRect08(cRZRect *rect)
{
	*rect = rect08;
}

#pragma code_seg(".text$009B1F41")
void cGZWinPie::SetByte55(uint8_t v)
{
	b55 = v;
}

#pragma code_seg(".text$009B1F4B")
void cGZWinPie::SetByte54(uint8_t v)
{
	b54 = v;
}

#pragma code_seg(".text$009B1F55")
void cGZWinPie::SetInt50(int32_t v)
{
	int50 = v;
}

#pragma code_seg(".text$009B1F5F")
void cGZWinPie::SetInt58(int32_t v)
{
	int58 = v;
}

#pragma code_seg(".text$009B1F69")
void cGZWinPie::SetBytes64_5C(uint8_t a, uint8_t b)
{
	b64 = a;
	b5C = b;
}

#pragma code_seg(".text$009B1F7A")
void cGZWinPie::SetInt68(int32_t v)
{
	int68 = v;
}

#pragma code_seg(".text$009B1F84")
void cGZWinPie::SetInt60(int32_t v)
{
	int60 = v;
}

#pragma code_seg(".text$009B1F8E")
void cGZWinPie::SetObject6C(cIGZUnknown *obj)
{
	if (obj)
		obj->AddRef();
	if (obj6C)
		obj6C->Release();
	obj6C = obj;
}

#pragma code_seg(".text$009B1FB5")
void cGZWinPie::SetObject70(cIGZUnknown *obj)
{
	if (obj)
		obj->AddRef();
	if (obj70)
		obj70->Release();
	obj70 = obj;
}

#pragma code_seg(".text$009B1FDC")
void cGZWinPie::SetFloat84(int32_t i, float v)
{
	f84[i] = v;
}

#pragma code_seg(".text$009B1FEE")
void cGZWinPie::SetFloat8C(int32_t i, float v)
{
	f8C[i] = v;
}

#pragma code_seg(".text$009B2000")
void cGZWinPie::SetInt0C4(int32_t i, int32_t v)
{
	iC4[i] = v;
}

#pragma code_seg(".text$009B2012")
void cGZWinPie::SetRectF4(int32_t i, const cRZRect *rect)
{
	rectF4[i] = *rect;
}

#pragma code_seg(".text$009B202F")
void cGZWinPie::SetObject11C(int32_t i, cIGZUnknown *obj, int32_t v)
{
	if (obj != obj11C[i])
	{
		if (obj)
			obj->AddRef();
		if (obj11C[i])
			obj11C[i]->Release();
		obj11C[i] = obj;
	}
	if (v != 0x80000000)
		i124[i] = v;
}

#pragma code_seg(".text$009B207B")
void cGZWinPie::SetInt13C(int32_t i, int32_t v)
{
	i13C[i] = v;
}

#pragma code_seg(".text$009B208D")
void cGZWinPie::SetFlag75(int32_t i, int32_t v)
{
	flags75[i] = v != 0;
}

#pragma code_seg(".text$009B20A0")
void cGZWinPie::SetFloat94(int32_t i, float v)
{
	f94[i] = v;
}

#pragma code_seg(".text$009B211A")
void cGZWinPie::SetFlag79(int32_t i, int32_t v)
{
	flags79[i] = v != 0;
}

#pragma code_seg(".text$009B212D")
void cGZWinPie::SetByteA4(int32_t i, int32_t v)
{
	if (v < 0)
		v = 0;
	else if (v > 9)
		v = 9;
	bA4[i] = (uint8_t)v;
}

#pragma code_seg(".text$009B214F")
void cGZWinPie::SetIntA8(int32_t i, int32_t v)
{
	iA8[i] = v;
}

#pragma code_seg(".text$009B2161")
void cGZWinPie::SetFlag7D(int32_t i, int32_t v)
{
	flags7D[i] = v != 0;
}

#pragma code_seg(".text$009B2174")
void cGZWinPie::SetObject12C(int32_t i, cIGZUnknown *obj, int32_t v)
{
	if (obj != obj12C[i])
	{
		if (obj)
			obj->AddRef();
		if (obj12C[i])
			obj12C[i]->Release();
		obj12C[i] = obj;
	}
	if (v != 0x80000000)
		i134[i] = v;
}

#pragma code_seg(".text$009B21C0")
void cGZWinPie::SetFlag77(int32_t i, int32_t v)
{
	flags77[i] = v == 1;
}

#pragma code_seg(".text$009B21D3")
void cGZWinPie::SetFloat9C(int32_t i, float v)
{
	f9C[i] = v;
}

#pragma code_seg(".text$009B2283")
void cGZWinPie::SetFlag7B(int32_t i, int32_t v)
{
	flags7B[i] = v == 1;
}

#pragma code_seg(".text$009B2296")
void cGZWinPie::SetIntB0(int32_t i, int32_t v)
{
	iB0[i] = v;
}

#pragma code_seg(".text$009B22A8")
void cGZWinPie::SetIntB8(int32_t v)
{
	iB8 = v;
}

#pragma code_seg(".text$009B22B5")
void cGZWinPie::SetRect30(const cRZRect *rect)
{
	rect30 = *rect;
}

#pragma code_seg(".text$009B22C7")
void cGZWinPie::SetObject40(cIGZUnknown *obj, int32_t v)
{
	if (obj != obj40)
	{
		if (obj)
			obj->AddRef();
		if (obj40)
			obj40->Release();
		obj40 = obj;
	}
	if (v != 0x80000000)
		int44 = v;
}

#pragma code_seg(".text$009B2301")
void cGZWinPie::V174(int32_t i, float *out)
{
	float f = V165(i);
	*out = f;
	if (f >= 0.0f)
		f = 0.0f;
	else
		f *= 1.1111112f;
	*out = f;
}

#pragma code_seg(".text$009B2333")
void cGZWinPie::V175(int32_t i, float *out)
{
	float f = V164(i);
	*out = f;
	if (f <= 0.0f)
		f = 0.0f;
	else
		f *= 1.1111112f;
	*out = f;
}

#pragma code_seg(".text$009B23F6")
void cGZWinPie::V176(int32_t i, float *out)
{
	*out = (f8C[i] - f84[i]) * 0.125f;
}

#pragma code_seg(".text$009B2417")
void cGZWinPie::V177(int32_t i, float *out)
{
	*out = f94[i] * 0.5f;
}

#pragma code_seg(".text$009B2568")
float cGZWinPie::V164(int32_t i)
{
	return 90.0f;
}

#pragma code_seg(".text$009B2571")
float cGZWinPie::V165(int32_t i)
{
	return 0.0f;
}

#pragma code_seg(".text$009B257A")
int32_t cGZWinPie::V167(int32_t axis, int32_t v)
{
	if (axis == 0)
		return v - rect08.left;
	if (axis == 1)
		return v - rect08.top;
	return 0;
}

#pragma code_seg(".text$009B25A5")
int32_t cGZWinPie::V168(int32_t axis, int32_t v)
{
	if (axis == 0)
		return rect08.left + v;
	if (axis == 1)
		return rect08.top + v;
	return 0;
}

#pragma code_seg(".text$009B387A")
void cGZWinPie::V171(cRZRect *rect)
{
	int32_t bottom = int48 + 4;
	int32_t right = GetW() - 4;
	rect->left = 4;
	rect->top = 4;
	rect->bottom = bottom;
	rect->right = right;
}

// ---- the derived members of the family: each adds an interface at +0x22C.

class cIGZWinPieF : public cIGZUnknown { public: virtual void SlotF3() = 0; };
class cIGZWinPieB : public cIGZUnknown { public: virtual void SlotB3() = 0; };
class cIGZWinPieD : public cIGZUnknown { public: virtual void SlotD3() = 0; };
class cIGZWinPieE : public cIGZUnknown { public: virtual void SlotE3() = 0; };

class cGZWinPieF : public cGZWinPie, public cIGZWinPieF
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
};

class cGZWinPieB : public cGZWinPie, public cIGZWinPieB
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class cGZWinPieD : public cGZWinPie, public cIGZWinPieD
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class cGZWinPieE : public cGZWinPie, public cIGZWinPieE
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#pragma code_seg(".text$009B28C9")
bool cGZWinPieF::Init()
{
	return cGZWinPie::Init();
}

#pragma code_seg(".text$009B28CE")
bool cGZWinPieF::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x12CF2351)
		return cGZWinPie::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinPieF *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009B2943")
bool cGZWinPieB::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x22CF2351)
		return cGZWinPie::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinPieB *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009B2A38")
bool cGZWinPieD::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x32CF2351)
		return cGZWinPie::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinPieD *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009B2BEF")
bool cGZWinPieE::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x42CF2351)
		return cGZWinPie::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinPieE *>(this);
	AddRef();
	return true;
}
#pragma code_seg()
