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

// ---- small record types of the file browser (names inferred; the original
// builds each string with the game-code copy of cRZString's constructor at
// 0x00578390 and destroys it with the library destructor).

struct cBrowserString
{
	uint8_t data[0x14];
	void Construct();   // 0x00578390
	void Destroy() { reinterpret_cast<cRZString *>(this)->cRZString::~cRZString(); }
};

struct cBrowserEntryA
{
	cBrowserEntryA();    // 0x009A1EE6
	~cBrowserEntryA();   // 0x009A1DB8
	uint32_t a, b, c;
	cBrowserString s1;   // +0xC
	cBrowserString s2;   // +0x20
	cBrowserString s3;   // +0x34
};

struct cBrowserEntryB
{
	cBrowserEntryB();    // 0x009A1F3C
	~cBrowserEntryB();   // 0x009A1F5B
	uint32_t a, b;
	cBrowserString s1;   // +0x8
	cBrowserString s2;   // +0x1C
	cBrowserString s3;   // +0x30
};

struct cBrowserEntryC
{
	cBrowserEntryC();    // 0x009A1F0F
	uint32_t a, b;
	cBrowserString s1;   // +0x8
};

struct cBrowserEntryD
{
	cBrowserEntryD();    // 0x009A1F25
	cBrowserString s1;   // +0x0
	uint32_t a, b, c;    // +0x14
};

#pragma code_seg(".text$009A1EE6")
cBrowserEntryA::cBrowserEntryA()
{
	a = 0;
	b = 0;
	c = 0;
	s1.Construct();
	s2.Construct();
	s3.Construct();
}

#pragma code_seg(".text$009A1DB8")
cBrowserEntryA::~cBrowserEntryA()
{
	s3.Destroy();
	s2.Destroy();
	s1.Destroy();
}

#pragma code_seg(".text$009A1F0F")
cBrowserEntryC::cBrowserEntryC()
{
	a = 0;
	b = 0;
	s1.Construct();
}

#pragma code_seg(".text$009A1F25")
cBrowserEntryD::cBrowserEntryD()
{
	s1.Construct();
	a = 0;
	b = 0;
	c = 0;
}

#pragma code_seg(".text$009A1F3C")
cBrowserEntryB::cBrowserEntryB()
{
	s1.Construct();
	s2.Construct();
	s3.Construct();
}

#pragma code_seg(".text$009A1F5B")
cBrowserEntryB::~cBrowserEntryB()
{
	s3.Destroy();
	s2.Destroy();
	s1.Destroy();
}

#pragma code_seg()
