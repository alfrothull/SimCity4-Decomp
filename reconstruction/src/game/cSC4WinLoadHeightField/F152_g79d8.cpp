// (game code, /O2) f152: a window class of the game (constructor 0x79D810; name inferred)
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

class cWinG79D810 : public cGZWin
{
public:
	cWinG79D810();
	virtual ~cWinG79D810();
// vtable 00AB7B58: 151 slots
	virtual bool DoMessage(cGZMessage &msg);  // [3] 0079D740
	virtual bool Init();  // [4] 0079D8D0
	virtual bool Shutdown();  // [5] 0079D670
	virtual bool GZPaint();  // [88] 0079D6B0
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);  // [130] 0079D700
protected:
	uint32_t fD8;
	cRZString name;       // +0xDC
};

__forceinline cWinG79D810::~cWinG79D810() {}

#pragma code_seg(".text$0079D810")
cWinG79D810::cWinG79D810()
	: fD8(0)
{
	id = 0xEA9660F3;
}

#pragma code_seg()
