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

// ---- f152: small window class with five constructor arguments (0x9CFD89;
// class name inferred)
class cWinC152 : public cGZWin
{
public:
	cWinC152(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
// vtable 00AE2C90: 151 slots
	virtual bool Init();  // [4] 009CFDCE
	virtual bool Shutdown();  // [5] 009CFE60
	virtual bool GZPaint();  // [88] 009CFE70
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);  // [136] 009CFEF0
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);  // [138] 009D141A
protected:
	uint32_t f0D8, f0DC, f0E0, f0E4, f0E8;
};

#pragma code_seg(".text$009CFD89")
cWinC152::cWinC152(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
	f0D8 = a;
	f0DC = b;
	f0E0 = c;
	f0E4 = d;
	f0E8 = e;
}

#pragma code_seg()
