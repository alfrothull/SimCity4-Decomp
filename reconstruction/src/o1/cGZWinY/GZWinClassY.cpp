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

// ---- a window with a keyboard-accelerator style interface (iid 0xC12E57E2),
// the base of the message box: vtables 0xAE2398 (window), 0xAE25F4 (interface).
class cIGZWinY : public cIGZUnknown
{
public:
	virtual void Post(uint32_t data) = 0;   // slot 3
};

class cGZWinY : public cGZWin, public cIGZWinY
{
public:
	cGZWinY();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool GZOnCharacter(uint8_t character); // 0x0091559A
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers); // 0x0092B33A
	virtual ~cGZWinY();
	virtual void Post(uint32_t data);
};

#pragma code_seg(".text$009DA629")
bool cGZWinY::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0xC12E57E2)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinY *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009DA656")
cGZWinY::~cGZWinY()
{
	cGZWin::Shutdown();
}

#pragma code_seg(".text$009DA676")
bool cGZWinY::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	bool result = false;
	cIGZWin *child = IsChildKeyEquivalent(key, modifiers);
	if (child)
	{
		GetWindowManager()->GZSetFocus(child);
		result = SendMsg(child, 5, key, modifiers, 0);
	}
	return result;
}

#pragma code_seg(".text$009DA6C5")
void cGZWinY::Post(uint32_t data)
{
	GetWindowManager()->GZWinMsgPost(0xF, (uint32_t)(cGZWin *)this, data);
}

#pragma code_seg(".text$009CDB5A")
cGZWinY::cGZWinY()
{
}
#pragma code_seg()
