// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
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

//@DEF_BEGIN
#pragma code_seg()
//@DEF_END






typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720


// (a buffer's drawing access: slot 4)
class cIGZBufferPixels : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;   // slot 4
};


#pragma code_seg(".text$0099D0ED")
bool cGZWin::SetSurfaceSize(int32_t width, int32_t height)
{
    cIGZGraphicSystem *graphics;
    if (width <= 0)
    {
        if (height <= 0)
        {
            if (surface)
            {
                surface->Release();
                surface = NULL;
            }
            return false;
        }
    }
    cSurfaceFactoryPtr factory;
    if (static_cast<cIGZDrawSystem *>(factory))
    {
        if (surface)
        {
            surface->Shutdown();
            surface->Release();
            surface = NULL;
        }
        if (static_cast<cIGZDrawSystem *>(factory)->CreatePrivateBuffer(&surface, width, height, 1))
        {
            return true;
        }
        return false;
    }
    if (!surface)
    {
        graphics = RZGetGraphicSystem();
        if (!graphics)
        {
            return false;
        }
        graphics->CreateBuffer(&surface);
        if (!surface)
        {
            return false;
        }
    }
    else
    {
        surface->Shutdown();
    }
    if (!(surface->Init(width, height, cGZBufferColorType(1))))
    {
        surface->Release();
        surface = NULL;
        return false;
    }
    else
    {
        return true;
    }
}


#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
