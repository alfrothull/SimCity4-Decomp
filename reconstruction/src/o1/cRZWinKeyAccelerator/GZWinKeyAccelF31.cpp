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

// ---- cGZWinKeyAccelerator (class 0x42E967BE, interface 0xE2C1B3C4; vtable 0xAE3770)
class cIGZMsgSrvF31 : public cIGZUnknown
{
public:
	virtual bool PostMsg(const cGZMessage *msg) = 0;   // slot 3 (name inferred)
};

struct cPairF31
{
	uint32_t first;
	cGZMessage second;
	cPairF31(const uint32_t &k, const cGZMessage &m);   // 0x0098427B
};
struct cInsRetF31
{
	void *it;
	bool ok;
	cInsRetF31() {}
};
struct cMapF31
{
	cInsRetF31 insert(const cPairF31 &v);   // 0x009844AB
};

class cGZWinKeyAcceleratorF31 : public cIGZUnknown
{
public:
	cGZWinKeyAcceleratorF31();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool RegisterAcceleratorMsg(uint32_t keyCode, const cGZMessage &msg);
	virtual bool RegisterAccelerator(uint32_t keyCode, uint32_t messageID);
	virtual bool UnregisterAccelerator(uint32_t keyCode);
	virtual bool IsAcceleratorPresent(uint32_t keyCode, bool includeModifiers, bool includeKeyUp);
	virtual bool TestKey(uint32_t keyCode, uint32_t modifiers, bool keyDown, cGZMessage &out);
	virtual bool TestKeyID(uint32_t keyCode, uint32_t modifiers, bool keyDown, uint32_t &messageID);
	virtual bool TestMsg(const cGZMessage &input, cGZMessage &out);
	virtual bool TestMsgID(const cGZMessage &input, uint32_t &messageID);
	virtual uint32_t GetKeysForAccelerator(uint32_t messageID, uint32_t *outKeys, uint32_t &len);
	virtual bool ProcessAccelerator(const cGZMessage &data);
	virtual ~cGZWinKeyAcceleratorF31();

	void SelfDestroy();   // 0x009D5D10

protected:
	uint32_t refCount;     // +4
	bool initialized;      // +8
	std::map<uint32_t, cGZMessage> accel;   // +0xC
	cIGZMsgSrvF31 *service;   // +0x18
};

typedef cRZSysServPtrGame<cIGZMsgSrvF31, 0xC1085722, 0x64063387> MsgSrvPtrF31;

#pragma code_seg(".text$009D5CEB")
bool cGZWinKeyAcceleratorF31::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0xE2C1B3C4)
		goto ok;
	if (iid == 1)
	{
ok:
		*outPtr = this;
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
