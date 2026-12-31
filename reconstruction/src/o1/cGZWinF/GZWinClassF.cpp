// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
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

// ---- a grid/list window (name inferred, iid 0x3AE8BAD2): laid out as cIGZWinF (+0,
// vtable 0xAE3240, 62 slots) and cGZWin (+4, vtable 0xAE2FE0). Only the smaller
// methods are written here.
class cIGZObjF : public cIGZUnknown {};
class cIGZScrollF : public cIGZUnknown
{
public:
	virtual void S3() = 0; virtual void S4() = 0;
	virtual void SetPos(uint32_t pos) = 0;   // slot 5
};

struct cItemF
{
	uint8_t pad[0x1C];
	int32_t f1C, f20, f24, f28, f2C, f30, f34, f38, f3C, f40;
};

class cIGZWinF : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void SetFlagF(uint32_t mask, bool on) = 0;   // slot 3
	virtual bool GetFlagF(uint32_t mask) = 0;
	virtual void SetPair138(int32_t a, int32_t b) = 0;
	virtual void GetPair138(int32_t *a, int32_t *b) = 0;
	virtual void SetInt134(int32_t v) = 0;
	virtual void S8() = 0;
	virtual void SetPair16C(int32_t a, int32_t b) = 0;
	virtual void GetPair16C(int32_t *a, int32_t *b) = 0;
	virtual void SetInt128(int32_t v) = 0;
	virtual void S12() = 0;
	virtual void SetInt130(uint32_t v) = 0;
	virtual uint32_t GetInt130() = 0;
	virtual void SetInt124(uint32_t v) = 0;
	virtual uint32_t GetColor124() = 0;
	virtual void SetInt180(int32_t v) = 0;
	virtual int32_t GetInt180() = 0;
	virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0;
	virtual void S23() = 0; virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0;
	virtual void Pull(int32_t n) = 0;   // slot 27
	virtual void PullBack() = 0;        // slot 28
	virtual void S29() = 0; virtual void S30() = 0;
	virtual int32_t *GetItemPtr(int32_t id) = 0;   // slot 31
	virtual bool SetItemText(int32_t id, int32_t value) = 0;
	virtual int32_t GetItemInt1C(int32_t id) = 0;
	virtual bool SetItemInt1C(int32_t id, int32_t value) = 0;
	virtual int32_t GetItemField(int32_t id, int32_t which) = 0;
	virtual void SetObj(cIGZObjF *obj) = 0;   // slot 37
	virtual int32_t GetItemInt20(int32_t id) = 0;
	virtual void S39() = 0;
	virtual int32_t GetArr(int32_t index) = 0;   // slot 40
	virtual void SetArr(int32_t index, int32_t value) = 0;
	virtual int32_t GetItemField2(int32_t id, int32_t which) = 0;   // slot 42
};

class cGZWinF : public cIGZWinF, public cGZWin
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual bool GZOnMouseWheel(int32_t x, int32_t z, uint32_t flags, int32_t delta);

	virtual void SetFlagF(uint32_t mask, bool on);
	virtual bool GetFlagF(uint32_t mask);
	virtual void SetPair138(int32_t a, int32_t b);
	virtual void GetPair138(int32_t *a, int32_t *b);
	virtual void SetInt134(int32_t v);
	virtual void SetPair16C(int32_t a, int32_t b);
	virtual void GetPair16C(int32_t *a, int32_t *b);
	virtual void SetInt128(int32_t v);
	virtual void SetInt130(uint32_t v);
	virtual uint32_t GetInt130();
	virtual void SetInt124(uint32_t v);
	virtual uint32_t GetColor124();
	virtual void SetInt180(int32_t v);
	virtual int32_t GetInt180();
	virtual void Pull(int32_t n);
	virtual void PullBack();
	virtual int32_t *GetItemPtr(int32_t id);
	virtual bool SetItemText(int32_t id, int32_t value);
	virtual int32_t GetItemInt1C(int32_t id);
	virtual bool SetItemInt1C(int32_t id, int32_t value);
	virtual int32_t GetItemField(int32_t id, int32_t which);
	virtual void SetObj(cIGZObjF *obj);
	virtual int32_t GetItemInt20(int32_t id);
	virtual int32_t GetArr(int32_t index);
	virtual void SetArr(int32_t index, int32_t value);
	virtual int32_t GetItemField2(int32_t id, int32_t which);

	cItemF *FindItem(int32_t id);   // 0x009D1EE1
	void SelfDestroy();   // 0x009CFA1D
	void Layout3956();   // 0x009D3956
	void Layout354F();   // 0x009D354F

protected:
	uint8_t pad_[0x104 - 0xDC];
	int32_t *vecBegin, *vecEnd;   // +0x104
	uint8_t pad2_[0x114 - 0x10C];
	cIGZObjF *obj;         // +0x114
	uint32_t count;        // +0x118
	bool flag11C;          // +0x11C
	bool dirty;            // +0x11D
	uint8_t pad4_[0x124 - 0x11E];
	uint32_t int124;       // +0x124
	int32_t int128;        // +0x128
	uint32_t pad12C;
	uint32_t int130;       // +0x130
	int32_t int134;        // +0x134
	int32_t pair138a, pair138b;   // +0x138
	uint8_t pad5_[0x148 - 0x140];
	uint32_t flags;        // +0x148
	uint8_t pad6_[0x154 - 0x14C];
	cIGZScrollF *child;    // +0x154
	uint32_t pos158, pad15C;
	uint32_t limit160, pad164, base168;
	int32_t pair16Ca, pair16Cb;   // +0x16C
	int32_t arr174[4];     // +0x174 (the last is also read as int180)
};

#pragma code_seg(".text$009CFA42")
bool cGZWinF::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x3AE8BAD2)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinF *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009D006C")
uint32_t cGZWinF::Release()
{
	if (refCount > 1)
		return --refCount;
	SelfDestroy();
	return 0;
}

#pragma code_seg(".text$009CFAA6")
bool cGZWinF::GetFlagF(uint32_t mask)
{
	return (flags & mask) != 0;
}

#pragma code_seg(".text$009CFAB9")
void cGZWinF::SetPair138(int32_t a, int32_t b)
{
	if (pair138a != a || pair138b != b)
	{
		pair138b = b;
		dirty = true;
		pair138a = a;
		InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009CFAF2")
void cGZWinF::GetPair138(int32_t *a, int32_t *b)
{
	*a = pair138a;
	*b = pair138b;
}

#pragma code_seg(".text$009CFB0D")
void cGZWinF::SetInt134(int32_t v)
{
	if (int134 != v)
	{
		dirty = true;
		int134 = v;
		InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009CFB32")
void cGZWinF::SetPair16C(int32_t a, int32_t b)
{
	pair16Ca = a;
	pair16Cb = b;
}

#pragma code_seg(".text$009CFB49")
void cGZWinF::GetPair16C(int32_t *a, int32_t *b)
{
	*a = pair16Ca;
	*b = pair16Cb;
}

#pragma code_seg(".text$009CFB64")
void cGZWinF::SetInt128(int32_t v)
{
	if (int128 != v)
	{
		dirty = true;
		int128 = v;
		InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009CFB89")
void cGZWinF::SetInt130(uint32_t v)
{
	if (v > count)
		v = count;
	if (int130 != v)
	{
		dirty = true;
		int130 = v;
		InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009CFBBA")
uint32_t cGZWinF::GetInt130()
{
	return int130;
}

#pragma code_seg(".text$009CFBC1")
void cGZWinF::SetInt124(uint32_t v)
{
	uint32_t n = ConvertNativeToPackedRGB(v);
	if (int124 != n)
	{
		int124 = n;
		dirty = true;
		InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009CFBF8")
uint32_t cGZWinF::GetColor124()
{
	return ConvertPackedRGBToNative(int124);
}

#pragma code_seg(".text$009CFC0C")
int32_t cGZWinF::GetInt180()
{
	return arr174[3];
}

#pragma code_seg(".text$009CFC13")
void cGZWinF::PullBack()
{
	Pull(0);
}

#pragma code_seg(".text$009CFC1B")
void cGZWinF::SetObj(cIGZObjF *newObj)
{
	if (obj != newObj)
	{
		if (newObj)
			newObj->AddRef();
		if (obj)
			obj->Release();
		obj = newObj;
	}
}

#pragma code_seg(".text$009CFC50")
int32_t cGZWinF::GetArr(int32_t index)
{
	if (index < 4)
		return arr174[index];
	return 0;
}

#pragma code_seg(".text$009CFC67")
void cGZWinF::SetArr(int32_t index, int32_t value)
{
	if (index < 4)
		arr174[index] = value;
}

#pragma code_seg(".text$009D21F2")
int32_t cGZWinF::GetItemInt1C(int32_t id)
{
	cItemF *item = FindItem(id);
	if (item)
		return item->f1C;
	return 0;
}

#pragma code_seg(".text$009D2209")
bool cGZWinF::SetItemInt1C(int32_t id, int32_t value)
{
	cItemF *item = FindItem(id);
	if (item)
	{
		item->f1C = value;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D22BD")
int32_t cGZWinF::GetItemInt20(int32_t id)
{
	cItemF *item = FindItem(id);
	if (item)
		return item->f20;
	return 0;
}

#pragma code_seg(".text$009D2226")
int32_t cGZWinF::GetItemField(int32_t id, int32_t which)
{
	cItemF *item = FindItem(id);
	if (item)
	{
		switch (which)
		{
		case 0:
			return item->f34;
		case 1:
			return item->f38;
		case 2:
			return item->f3C;
		case 3:
			return item->f40;
		}
	}
	return -1;
}

#pragma code_seg(".text$009D2343")
int32_t cGZWinF::GetItemField2(int32_t id, int32_t which)
{
	cItemF *item = FindItem(id);
	if (item)
	{
		switch (which)
		{
		case 0:
			return item->f24;
		case 1:
			return item->f2C;
		case 2:
			return item->f28;
		case 3:
			return item->f30;
		}
	}
	return 0;
}

#pragma code_seg(".text$009CFCE8")
void cGZWinF::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	cGZWin::SetArea(left, top, right, bottom);
	dirty = true;
}

#pragma code_seg(".text$009D3F56")
bool cGZWinF::Init()
{
	cGZWin::Init();
	if (!flag11C)
		Layout3956();
	Layout354F();
	return true;
}

#pragma code_seg(".text$009CFF09")
bool cGZWinF::GZOnMouseWheel(int32_t x, int32_t z, uint32_t mouseFlags, int32_t delta)
{
	if (child)
	{
		uint32_t pos = pos158;
		if (delta < 0)
		{
			if (base168 + pos >= limit160)
				return true;
			pos++;
		}
		else
		{
			if (pos <= 0)
				return true;
			pos--;
		}
		child->SetPos(pos);
	}
	return true;
}
#pragma code_seg()
