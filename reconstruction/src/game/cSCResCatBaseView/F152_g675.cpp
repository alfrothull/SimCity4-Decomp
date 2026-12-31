// (game code, /O2) f152: a window class of the game (constructor 0x675AD0; name inferred)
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

class cWinG675AD0 : public cGZWin
{
public:
	cWinG675AD0();
// vtable 00AAE630: 151 slots
	virtual bool QueryInterface(uint32_t iid, void **outPtr);  // [0] 00682050
	virtual uint32_t AddRef();  // [1] 007BE160 cWin687C20Primary::P001
	virtual uint32_t Release();  // [2] 007BE170 cWin687C20Primary::P002
	virtual bool Init();  // [4] 00675B00
	virtual bool Shutdown();  // [5] 00675C80
	virtual bool GZPaint();  // [88] 00675D80
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);  // [130] 00682100
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);  // [131] 00682120
	virtual ~cWinG675AD0();  // [148] 00675DC0
};

#pragma code_seg(".text$00675AD0")
cWinG675AD0::cWinG675AD0()
{
}

#pragma code_seg(".text$00675AF0")
cWinG675AD0::~cWinG675AD0()
{
}

#pragma code_seg()
