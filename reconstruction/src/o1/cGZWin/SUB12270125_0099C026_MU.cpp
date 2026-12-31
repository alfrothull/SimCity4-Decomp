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
#include "cIGZVariant.h"
#include "models/RZSysServPtr.h"

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha) = 0;   // slot 3
	virtual bool GetFade_0099C026(uint8_t &red, uint8_t &green, uint8_t &blue, uint8_t &alpha) = 0;   // slot 4
};

//@DEF_BEGIN
#pragma code_seg()
//@DEF_END






typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720


// (a buffer's drawing access)
class cIGZBufferPixels : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0099C026_0099C026() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;     // +0x10
	virtual cIGZDrawContext *BeginDraw_0099C026() = 0;     // +0x14
	virtual void EndDraw_0099C026() = 0;               // +0x18
};


// advances a running fade: the surface's alpha follows the time since the start
#pragma code_seg(".text$0099C026")
void cGZWin::FadeStep()
{
	if ((flags & 0x20) && (flags & 0x10000))
	{
		cIGZVariant *variant = NULL;
		if (GetParam(0xE6E998FD, &variant))
		{
			int32_t period = variant->AsSint32();
			variant->Release();
			variant = NULL;
			if (period)
			{
				if (GetParam(0xE6E998FB, &variant))
				{
					uint8_t target = variant->AsUint8();
					variant->Release();
					variant = NULL;
					if (GetParam(0xE6E998FC, &variant))
					{
						uint32_t start = variant->AsUint32();
						variant->Release();
						variant = NULL;
						uint32_t elapsed = clock() - start;
						double value = elapsed * 255.0 / period + target;
						uint8_t alpha;
						if (value >= 0.0 && value < 256.0)
							alpha = (uint8_t)value;
						else
						{
							GetParam(0xE6E998FD, &variant);
							variant->SetValSint32(0);
							variant->Release();
							alpha = value >= 0.0 ? 255 : 0;
						}
						if ((flags & 0x20) && (flags & 0x10000) && surface)
						{
							cIGZWinSurfaceFade *fade = NULL;
							if (surface->QueryInterface(0x86D72B57, (void **)&fade))
							{
								fade->SetFade(0xFF, 0xFF, 0xFF, alpha);
								fade->Release();
							}
						}
					}
				}
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
