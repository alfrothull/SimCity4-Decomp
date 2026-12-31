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
#include "cRZVariant.h"
#include "models/RZSysServPtr.h"

// a width and height
struct cGZWinSize_0099EA70
{
	bool operator==(const cGZWinSize_0099EA70 &other) const;   // 0x00798070
	int32_t width, height;
};
inline bool cGZWinSize_0099EA70::operator==(const cGZWinSize_0099EA70 &other) const   // 0x00798070
{
	return width == other.width && height == other.height;
}

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
};

bool InvalidateChildCallback_0099EA70(cIGZWin *parent, uint32_t id, void *object, void *context);   // 0x0099B9AC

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


#pragma code_seg()

// the fade-out window left behind when a private buffer is released
class cGZFadeTmpWin_0099EA70 : public cGZWin
{
public:
	cGZFadeTmpWin_0099EA70();                 // 0x0099EA30
	void StartFade(cGZWin *target);  // 0x0099CBB0
};

#pragma code_seg(".text$0099EA70")
bool cGZWin::PrivateBuffer(bool value)
{
	bool result = false;
	if (value)
	{
		for (cIGZWin *win = GetParentWin(); win; win = win->GetParentWin())
		{
			if (!win->IsVisible())
			{
				value = false;
				break;
			}
		}
	}
	if (value)
	{
		flags |= 0x10000;
		if (surface)
		{
			cGZWinSize_0099EA70 size;
			size.width = area.Width();
			size.height = area.Height();
			const cRZRect *rect = surface->GetBufferArea();
			cGZWinSize_0099EA70 surfaceSize;
			surfaceSize.width = rect->Width();
			surfaceSize.height = rect->Height();
			if (surfaceSize == size)
			{
				result = true;
				goto finish;
			}
		}
		if (SetSurfaceSize(area.Width(), area.Height()))
		{
			if (GetFlag(0x20000))
				SetSurfaceEffect(true);
			SetArea(area.left, area.top, area.right, area.bottom);
			result = true;
		}
	}
	else if (surface)
	{
		if (surface->IsReady())
		{
			bool fade = false;
			if (GetFlag(0x20) && GetFlag(0x400000))
			{
				cIGZVariant *param = NULL;
				if (GetParam(0xE6E998FE, &param))
				{
					param->Release();
					param = NULL;
				}
				else
					fade = true;
				SetFlag(0x400000, false);
				for (cIGZWin *win = GetParentWin(); win; win = win->GetParentWin())
				{
					if (!win->IsVisible())
					{
						fade = false;
						break;
					}
				}
			}
			if (fade)
			{
				cGZFadeTmpWin_0099EA70 *fadeWin = new cGZFadeTmpWin_0099EA70;
				fadeWin->SetFlag(4, true);
				fadeWin->StartFade(this);
			}
			else
				surface->Shutdown();
		}
		surface->Release();
		surface = NULL;
		result = true;
	}
	else
		result = true;
finish:
	SetBufferToDrawToRecursive();
	UpdateChildVisibility(GetFlag(1));
	InvalidateSelfAndParents();
	return result;
}
#pragma code_seg()
// submitted: noratheexplora
// improves: 0099EA70
// needs-merge-with: src/o1/cGZWin/GZWin.cpp
// submitted: noratheexplora; model Claude Opus 5.6
