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

// ---- loose members of the cGZWinPie family's later interfaces. Their classes are
// not reconstructed yet, so each function sits in a stand-in class that only has
// the members and virtual slots the function touches.

// the interface at +0x22C of the 0xADE648 member (iid 0x22CF2351)
class cPieIfaceB
{
public:
	virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03(); virtual void S04();
	virtual void S05(); virtual void S06(); virtual void S07(); virtual void S08(); virtual void S09();
	virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14();
	virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
	virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23();
	virtual int32_t S24(int32_t a, int32_t b);
	virtual int32_t SetInt04(int32_t v);

	void SetFloat38(float v);
	int32_t Scale30(int32_t a, int32_t b);
	int32_t Scale30Half(int32_t a, int32_t b);

	int32_t int04, int08;
	uint8_t gap0C[0x24];
	float f30;
	uint8_t gap34[4];
	float f38;
};

#pragma code_seg(".text$009B297A")
void cPieIfaceB::SetFloat38(float v)
{
	if (v < 0.1f)
		v = 0.1f;
	else if (v > 1.0f)
		v = 1.0f;
	f38 = v;
}

#pragma code_seg(".text$009B29AC")
int32_t cPieIfaceB::Scale30(int32_t a, int32_t b)
{
	return (int32_t)(S24(a, b) + f30);
}

#pragma code_seg(".text$009B29D0")
int32_t cPieIfaceB::Scale30Half(int32_t a, int32_t b)
{
	return (int32_t)(S24(a, b) + f30 * 0.5f);
}

// (more interfaces of the family: each has such small setters)
class cPieIfaceX
{
public:
	void SetInt04(int32_t v);
	void SetLimited18(uint32_t v);
	void SetUnitFloat28(float v);
	void SetObject20(cIGZUnknown *obj, int32_t v);
	void SetObject2C(cIGZUnknown *obj, int32_t v);
	void SetObject40Late(cIGZUnknown *obj, int32_t v);

	uint8_t gap00[4];
	int32_t int04;
	uint8_t gap08[0x10];
	uint32_t value18;
	uint8_t gap1C[4];
	cIGZUnknown *obj20;
	int32_t int24;
	float f28;
	cIGZUnknown *obj2C;
	int32_t int30;
	uint8_t gap34[0xC];
	cIGZUnknown *obj40;
	int32_t int44;
};

#pragma code_seg(".text$009B2C1C")
void cPieIfaceX::SetInt04(int32_t v)
{
	int04 = v;
}

#pragma code_seg(".text$009B2C26")
void cPieIfaceX::SetLimited18(uint32_t v)
{
	if (v > 9)
		v = 9;
	value18 = v;
}

#pragma code_seg(".text$009B2C38")
void cPieIfaceX::SetUnitFloat28(float v)
{
	if (v < 0.0f)
		v = 0.0f;
	if (v > 1.0f)
	{
		v *= 0.01f;
		if (v > 1.0f)
			v = 1.0f;
	}
	f28 = v;
}

#pragma code_seg(".text$009B2A65")
void cPieIfaceX::SetObject20(cIGZUnknown *obj, int32_t v)
{
	if (obj != obj20)
	{
		if (obj)
			obj->AddRef();
		if (obj20)
			obj20->Release();
		obj20 = obj;
	}
	if (v != 0x80000000)
		int24 = v;
}

#pragma code_seg(".text$009B28FB")
void cPieIfaceX::SetObject2C(cIGZUnknown *obj, int32_t v)
{
	if (obj != obj2C)
	{
		if (obj)
			obj->AddRef();
		if (obj2C)
			obj2C->Release();
		obj2C = obj;
	}
	if (v != 0x80000000)
		int30 = v;
}

#pragma code_seg(".text$009B2713")
void cPieIfaceX::SetObject40Late(cIGZUnknown *obj, int32_t v)
{
	if (obj != obj40)
	{
		if (obj)
			obj->AddRef();
		if (obj40)
			obj40->Release();
		obj40 = obj;
	}
	if (int44 != 0x80000000)
		int44 = v;
}
#pragma code_seg()
