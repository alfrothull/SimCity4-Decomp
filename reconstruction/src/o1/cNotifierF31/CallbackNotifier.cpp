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

// ---- f31: a small reference-counted notifier (class unknown; vtable 0xAE434C, 7 slots)
// that owns a cRZCallbackTimer (constructor 0x00932C23, destructor 0x00932AFE).
class cRZCallbackTimer
{
public:
	cRZCallbackTimer();   // 0x00932C23
	virtual ~cRZCallbackTimer();   // 0x00932AFE
	virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5(); virtual void V6();
	virtual void V7();   // slot 7
protected:
	uint8_t data[0x28 - 4];
};

class cNotifierF31 : public cIGZUnknown
{
public:
	cNotifierF31();    // 0x009D9F0E
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009D9841
	virtual uint32_t AddRef();                                  // 0x00968B60
	virtual uint32_t Release();                                 // 0x009D9863
	virtual void Slot3();                                       // 0x009D9EA8
	virtual void Init();                                       // 0x009D9D57
	virtual void Shutdown();                                       // 0x009D987A
	virtual ~cNotifierF31();                                    // body 0x009D9833

	bool Notify(uint32_t id, uint32_t a, uint32_t b);           // 0x009D9996
	bool SetTarget(uint32_t target);                            // 0x009D9A5F
	bool ClearTarget(uint32_t target);                          // 0x009D9A81
	bool OnTargetMsgA(const cGZMessage *msg);                   // 0x009D99D8
	bool OnTargetMsgB(const cGZMessage *msg);                   // 0x009D99F8
	bool OnClearMsg(const cGZMessage *msg);                     // 0x009D9BA2

protected:
	int32_t refCount;       // +4
	bool b08;               // +8
	cRZCallbackTimer timer; // +0xC
	uint32_t f34, f38, f3C; // +0x34
	bool active;            // +0x40
	uint32_t f44;           // +0x44
	uint32_t target;        // +0x48
};

#pragma code_seg(".text$009D9F0E")
cNotifierF31::cNotifierF31() : refCount(0), b08(false), timer()
{
	target = (uint32_t)-1;
	f34 = 0;
	f38 = 0;
	f3C = 0;
	active = false;
	f44 = 0;
}

#pragma code_seg(".text$009D9841")
bool cNotifierF31::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 1:
	case 0x22C010CD:
		*outPtr = this;
		AddRef();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D9863")
uint32_t cNotifierF31::Release()
{
	if (refCount > 1)
		return --refCount;
	delete this;
	return 0;
}

#pragma code_seg(".text$009D9833")
cNotifierF31::~cNotifierF31()
{
}

#pragma code_seg(".text$009D9A5F")
bool cNotifierF31::SetTarget(uint32_t t)
{
	Notify(0xE2C7C838, 0, 0);
	target = t;
	active = true;
	return true;
}

#pragma code_seg(".text$009D9A81")
bool cNotifierF31::ClearTarget(uint32_t t)
{
	if (t == 0xDEADBEEF || target == t)
	{
		target = (uint32_t)-1;
		timer.V7();
		active = false;
		return Notify(0xE2C7C839, 0, 0);
	}
	return false;
}

#pragma code_seg(".text$009D99D8")
bool cNotifierF31::OnTargetMsgA(const cGZMessage *msg)
{
	if (msg->data1 == target)
		return Notify(0xE2C7C83A, msg->data1, 0);
	return false;
}

#pragma code_seg(".text$009D99F8")
bool cNotifierF31::OnTargetMsgB(const cGZMessage *msg)
{
	if (msg->data1 == target)
		return Notify(0xE2C7C83B, msg->data1, 0);
	return false;
}

#pragma code_seg(".text$009D9BA2")
bool cNotifierF31::OnClearMsg(const cGZMessage *msg)
{
	return ClearTarget(msg->data1);
}

#pragma code_seg()
