// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over a
// cIGZWin interface of 151 slots. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does; the rest are numbered.
// Overloaded interface methods get distinct names here (MSVC would group
// overloads, which the numbered layout must not do).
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
#include "cRZString.h"
#include "cRZVariant.h"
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

// cIGZString: the GZCOM string interface (method order as in Scion; MSVC lays
// out each overload group in reverse).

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
	virtual bool RegisterAccelerator_009D600F(uint32_t keyCode, const cGZMessage &msg);
	virtual bool RegisterAccelerator(uint32_t keyCode, uint32_t messageID);
	virtual bool UnregisterAccelerator(uint32_t keyCode);
	virtual bool IsAcceleratorPresent(uint32_t keyCode, bool includeModifiers, bool includeKeyUp);
	virtual bool TestForAccelerator_009D5F6B(uint32_t keyCode, uint32_t modifiers, bool keyDown, cGZMessage &out);
	virtual bool TestForAccelerator_009D5E1A(uint32_t keyCode, uint32_t modifiers, bool keyDown, uint32_t &messageID);
	virtual bool TestForAccelerator_009D5D44(const cGZMessage &input, cGZMessage &out);
	virtual bool TestForAccelerator_009D5DE4(const cGZMessage &input, uint32_t &messageID);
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

#pragma code_seg(".text$009D5FD2")
cGZWinKeyAcceleratorF31::cGZWinKeyAcceleratorF31() : refCount(0), initialized(false), accel(), service(0)
{
}

#pragma code_seg(".text$009D5D10")
void cGZWinKeyAcceleratorF31::SelfDestroy()
{
	Shutdown();
	delete this;
}

#pragma code_seg(".text$009D5D73")
uint32_t cGZWinKeyAcceleratorF31::Release()
{
	if (refCount > 1)
		return --refCount;
	SelfDestroy();
	return 0;
}

#pragma code_seg(".text$009D5D23")
bool cGZWinKeyAcceleratorF31::Shutdown()
{
	if (initialized)
	{
		if (service)
		{
			service->Release();
			service = 0;
		}
		initialized = false;
	}
	return true;
}

#pragma code_seg(".text$009D5D88")
bool cGZWinKeyAcceleratorF31::Init()
{
	if (!initialized)
	{
		MsgSrvPtrF31 p;
		service = p;
		if (service)
			service->AddRef();
		initialized = true;
	}
	return true;
}

#pragma code_seg(".text$009D600F")
bool cGZWinKeyAcceleratorF31::RegisterAccelerator_009D600F(uint32_t keyCode, const cGZMessage &msg)
{
	((cMapF31 *)&accel)->insert(cPairF31(keyCode, msg));
	return true;
}

#pragma code_seg(".text$009D5DBD")
bool cGZWinKeyAcceleratorF31::RegisterAccelerator(uint32_t keyCode, uint32_t messageID)
{
	cGZMessage msg;
	msg.type = messageID;
	msg.data1 = 0;
	msg.data2 = 0;
	msg.data3 = 0;
	return RegisterAccelerator_009D600F(keyCode, msg);
}

#pragma code_seg(".text$009D5F41")
bool cGZWinKeyAcceleratorF31::UnregisterAccelerator(uint32_t keyCode)
{
	std::map<uint32_t, cGZMessage>::iterator it = accel.find(keyCode);
	if (it != accel.end())
	{
		accel.erase(it);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D5E9D")
bool cGZWinKeyAcceleratorF31::IsAcceleratorPresent(uint32_t keyCode, bool includeModifiers, bool includeKeyUp)
{
	std::map<uint32_t, cGZMessage>::iterator it = accel.begin();
	std::map<uint32_t, cGZMessage>::iterator end = accel.end();
	while (it != end)
	{
		uint32_t k = it->first;
		if (!includeModifiers)
			k &= 0xFFF8FFFF;
		if (!includeKeyUp)
			k &= 0xEFFFFFFF;
		if (keyCode == k)
			return true;
		++it;
	}
	return false;
}

#pragma code_seg(".text$009D5F6B")
bool cGZWinKeyAcceleratorF31::TestForAccelerator_009D5F6B(uint32_t keyCode, uint32_t modifiers, bool keyDown, cGZMessage &out)
{
	if (keyCode != 0x10 && keyCode != 0x11 && keyCode != 0x12 && modifiers != (uint32_t)-1)
	{
		uint32_t k = ((keyDown ? 0 : 0x1000) | (modifiers & 0xFFFFFF8F)) << 16 | keyCode;
		std::map<uint32_t, cGZMessage>::iterator it = accel.find(k);
		if (it != accel.end())
		{
			out = it->second;
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009D5E1A")
bool cGZWinKeyAcceleratorF31::TestForAccelerator_009D5E1A(uint32_t keyCode, uint32_t modifiers, bool keyDown, uint32_t &messageID)
{
	cGZMessage m = { 0, 0, 0, 0 };
	if (TestForAccelerator_009D5F6B(keyCode, modifiers, keyDown, m))
	{
		messageID = m.type;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D5D44")
bool cGZWinKeyAcceleratorF31::TestForAccelerator_009D5D44(const cGZMessage &input, cGZMessage &out)
{
	if (input.type == 5 || input.type == 6)
		return TestForAccelerator_009D5F6B(input.data1, input.data2, input.type == 5, out);
	return false;
}

#pragma code_seg(".text$009D5DE4")
bool cGZWinKeyAcceleratorF31::TestForAccelerator_009D5DE4(const cGZMessage &input, uint32_t &messageID)
{
	cGZMessage m = { 0, 0, 0, 0 };
	if (TestForAccelerator_009D5D44(input, m))
	{
		messageID = m.type;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D5EDE")
uint32_t cGZWinKeyAcceleratorF31::GetKeysForAccelerator(uint32_t messageID, uint32_t *outKeys, uint32_t &len)
{
	uint32_t cap = len;
	len = 0;
	uint32_t found = 0;
	std::map<uint32_t, cGZMessage>::iterator it = accel.begin();
	while (it != accel.end())
	{
		if (it->second.type == messageID)
		{
			found++;
			if (len < cap)
				outKeys[len++] = it->first;
		}
		++it;
	}
	return found;
}

#pragma code_seg(".text$009D5E56")
bool cGZWinKeyAcceleratorF31::ProcessAccelerator(const cGZMessage &data)
{
	cGZMessage m = { 0, 0, 0, 0 };
	if (TestForAccelerator_009D5D44(data, m))
	{
		if (service)
			service->PostMsg(&m);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D5F33")
cGZWinKeyAcceleratorF31::~cGZWinKeyAcceleratorF31()
{
}

#pragma code_seg()
