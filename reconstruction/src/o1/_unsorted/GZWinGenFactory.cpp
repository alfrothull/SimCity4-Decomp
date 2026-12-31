// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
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

#pragma warning(disable: 4716)

// ---- cGZWinGen (CLSID 0x4386D516, interface cIGZWinGen = 0x5386D516 at +0xD8):
// only its factory and constructor are here.

class cGenExtra
{
public:
	cGenExtra();   // 0x0092E6C9
	void *a, *b, *c;
};

class cIGZWinGen : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual void Slot04() = 0;
	virtual void Slot05() = 0;
	virtual bool SetWinGenFlag(int32_t flag, bool value) = 0;
	virtual void Slot07() = 0;
	virtual void Slot08() = 0;
	virtual void Slot09() = 0;
	virtual void Slot10() = 0;
	virtual void Slot11() = 0;
	virtual void Slot12() = 0;
	virtual void Slot13() = 0;
	virtual void Slot14() = 0;
	virtual void Slot15() = 0;
	virtual void Slot16() = 0;
	virtual void Slot17() = 0;
	virtual void Slot18() = 0;
	virtual void Slot19() = 0;
	virtual void Slot20() = 0;
	virtual void Slot21() = 0;
	virtual void Slot22() = 0;
	virtual void Slot23() = 0;
	virtual void Slot24() = 0;
	virtual void Slot25() = 0;
	virtual void Slot26() = 0;
	virtual void Slot27() = 0;
	virtual void Slot28() = 0;
	virtual void Slot29() = 0;
	virtual void Slot30() = 0;
	virtual void Slot31() = 0;
	virtual void Slot32() = 0;
	virtual void Slot33() = 0;
	virtual void Slot34() = 0;
};

class cGZWinGen : public cGZWin, public cIGZWinGen
{
public:
	cGZWinGen();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual bool IsPointInWindowScreenCoordinates(int32_t x, int32_t y);
	virtual cIGZString &SetCaption(cIGZString const &text);
	virtual void SetCursor(cIGZCursor *cursor, bool update);
	virtual bool GZPaint();
	virtual bool IsPointInWindowWindowCoordinates(int32_t x, int32_t y);
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnCommand(uint32_t command, uint32_t data);
	virtual ~cGZWinGen();
	virtual void V151();
	virtual cIGZWin *AsIGZWin();
	virtual void Slot04();
	virtual void Slot05();
	virtual bool SetWinGenFlag(int32_t flag, bool value);
	virtual void Slot07();
	virtual void Slot08();
	virtual void Slot09();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual void Slot22();
	virtual void Slot23();
	virtual void Slot24();
	virtual void Slot25();
	virtual void Slot26();
	virtual void Slot27();
	virtual void Slot28();
	virtual void Slot29();
	virtual void Slot30();
	virtual void Slot31();
	virtual void Slot32();
	virtual void Slot33();
	virtual void Slot34();
protected:
	uint32_t m0DC, m0E0, m0E4, m0E8, m0EC, m0F0;   // +0xDC
	uint32_t m0F4;
	uint32_t m0F8;
	uint8_t gap0FC[0x10];
	uint32_t m10C, m110;
	uint8_t b114, b115;
	uint32_t m118;
	cGenExtra extra;   // +0x11C
};

#pragma code_seg(".text$0099B74D")
cIGZUnknown *CreateClass4386D516()
{
	return static_cast<cIGZWinGen *>(new cGZWinGen);
}
#pragma code_seg()
