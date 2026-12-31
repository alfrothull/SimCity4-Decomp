// (game code, /O2) f152: a window class of the game (constructor 0x794430; name inferred)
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

class cIGZFont_00794430;

// The three colours are native colours; 0xFFFFFF01 (-255) means "not set", Init (00794AA0) then picks the default.
class cSC4WinResizableOutline_00794430 : public cGZWin
{
public:
	cSC4WinResizableOutline_00794430();
	virtual bool Init();   // [4] 00794AA0
	virtual bool Shutdown();   // [5] 007941F0
	virtual bool GZPaint();   // [88] 00794BF0
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);   // [134] 00794760
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);   // [136] 00794220
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);   // [138] 007947D0
	virtual ~cSC4WinResizableOutline_00794430();   // [148] 00794490

protected:
	bool flagD8_00794430;   // +0xD8
	bool flagD9_00794430;   // +0xD9
	bool repaintParents_00794430;   // +0xDA
	uint32_t resizeType_00794430;   // +0xDC
	uint32_t color0_00794430;   // +0xE0
	uint32_t color1_00794430;   // +0xE4
	uint32_t color2_00794430;   // +0xE8
	uint32_t cursorType_00794430;   // +0xEC
	cRZPoint lastMouse_00794430;   // +0xF0
	cIGZFont_00794430 *font_00794430;   // +0xF8
};

inline cSC4WinResizableOutline_00794430::~cSC4WinResizableOutline_00794430() {}

#pragma code_seg(".text$00794430")
cSC4WinResizableOutline_00794430::cSC4WinResizableOutline_00794430()
	: flagD8_00794430(true), flagD9_00794430(true), repaintParents_00794430(false), resizeType_00794430(0),
	  color0_00794430(-255), color1_00794430(-255), color2_00794430(-255), cursorType_00794430(0), lastMouse_00794430(0, 0), font_00794430(0)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
