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

// ---- a grid/list window (name inferred, iid 0x3AE8BAD2): laid out as cIGZWinF_009CFA64 (+0,
// vtable 0xAE3240, 62 slots) and cGZWin (+4, vtable 0xAE2FE0). Only the smaller
// methods are written here.
class cIGZObjF_009CFA64 : public cIGZUnknown {};
class cIGZScrollF_009CFA64 : public cIGZUnknown
{
public:
	virtual void S3() = 0; virtual void S4() = 0;
	virtual void SetPos(uint32_t pos) = 0;   // slot 5
};

struct cItemF_009CFA64
{
	uint8_t pad[0x1C];
	int32_t f1C, f20, f24, f28, f2C, f30, f34, f38, f3C, f40;
};

class cIGZWinF_009CFA64 : public cIGZUnknown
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
	virtual void Pull_009CFA64(int32_t n) = 0;   // slot 27
	virtual void PullBack() = 0;        // slot 28
	virtual void S29() = 0; virtual void S30_009CFA64() = 0;
	virtual int32_t *GetItemPtr_009CFA64(int32_t id) = 0;   // slot 31
	virtual bool SetItemText(int32_t id, int32_t value) = 0;
	virtual int32_t GetItemInt1C(int32_t id) = 0;
	virtual bool SetItemInt1C(int32_t id, int32_t value) = 0;
	virtual int32_t GetItemField(int32_t id, int32_t which) = 0;
	virtual void SetObj(cIGZObjF_009CFA64 *obj) = 0;   // slot 37
	virtual int32_t GetItemInt20_009CFA64(int32_t id) = 0;
	virtual void S39_009CFA64() = 0;
	virtual int32_t GetArr(int32_t index) = 0;   // slot 40
	virtual void SetArr(int32_t index, int32_t value) = 0;
	virtual int32_t GetItemField2(int32_t id, int32_t which) = 0;   // slot 42
};

class cGZWinF : public cIGZWinF_009CFA64, public cGZWin
{
public:
	__forceinline void ApplyFlags_009CFA64(uint32_t f) { dirty = true; flags = f; InvalidateSelfAndParents(); }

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
	virtual void Pull_009CFA64(int32_t n);
	virtual void PullBack();
	virtual int32_t *GetItemPtr_009CFA64(int32_t id);
	virtual bool SetItemText(int32_t id, int32_t value);
	virtual int32_t GetItemInt1C(int32_t id);
	virtual bool SetItemInt1C(int32_t id, int32_t value);
	virtual int32_t GetItemField(int32_t id, int32_t which);
	virtual void SetObj(cIGZObjF_009CFA64 *obj);
	virtual int32_t GetItemInt20_009CFA64(int32_t id);
	virtual int32_t GetArr(int32_t index);
	virtual void SetArr(int32_t index, int32_t value);
	virtual int32_t GetItemField2(int32_t id, int32_t which);

	cItemF_009CFA64 *FindItem(int32_t id);   // 0x009D1EE1
	void SelfDestroy_009CFA64();   // 0x009CFA1D
	void Layout3956();   // 0x009D3956
	void Layout354F();   // 0x009D354F

protected:
	uint8_t pad_[0x104 - 0xDC];
	int32_t *vecBegin, *vecEnd;   // +0x104
	uint8_t pad2_[0x114 - 0x10C];
	cIGZObjF_009CFA64 *obj;         // +0x114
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
	cIGZScrollF_009CFA64 *child;    // +0x154
	uint32_t pos158, pad15C;
	uint32_t limit160, pad164, base168;
	int32_t pair16Ca, pair16Cb;   // +0x16C
	int32_t arr174[4];     // +0x174 (the last is also read as int180)
};

#pragma code_seg(".text$009CFA64")
void cGZWinF::SetFlagF(uint32_t mask, bool on)
{
	if (on)
	{
		if (!(mask & flags))
			ApplyFlags_009CFA64(flags | mask);
	}
	else
	{
		if (mask & flags)
			ApplyFlags_009CFA64(~mask & flags);
	}
}


#pragma code_seg()
// submitted: noratheexplora
