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

// ---- cGZWinBMP (name from the Mac build's symbols and the interface ID
// 0xC12CEA13 = kGZIID_cIGZWinBMP): a window that draws a bitmap. It has a
// second base, cIGZWinBMP, at +0xD8.
void RZDrawBltEdge(cIGZDrawContext *draw, cIGZUnknown *bitmap, cRZRect *src, cRZRect *dst, bool flag);   // 0x008D8800

class cIGZWinBMP : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual void SetBMP(cIGZBuffer *bitmap) = 0;
	virtual bool GetBMP(uint32_t iid, void **outPtr) = 0;
	virtual void SetAlphaBlending(bool enable, float alpha) = 0;
	virtual void GetAlphaBlending(bool *enable, float *alpha) = 0;
	virtual void SetImageArea(const cRZRect *area) = 0;
	virtual void GetImageArea(cRZRect *area) = 0;
	virtual bool GetWinBMPFlag(uint32_t flag) = 0;
	virtual void SetWinBMPFlag(uint32_t flag, bool value) = 0;
};

class cGZWinBMP : public cGZWin, public cIGZWinBMP
{
public:
	cGZWinBMP();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009BC0B8 (override; not matched yet)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool IsPointInWindowScreenCoordinates(int32_t x, int32_t y);
	virtual bool GZPaint();
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZWinBMP();
	virtual cIGZWin *AsIGZWin();
	virtual void SetBMP(cIGZBuffer *bitmap);
	virtual bool GetBMP(uint32_t iid, void **outPtr);
	virtual void SetAlphaBlending(bool enable, float alpha);
	virtual void GetAlphaBlending(bool *enable, float *alpha);
	virtual void SetImageArea(const cRZRect *area);
	virtual void GetImageArea(cRZRect *area);
	virtual bool GetWinBMPFlag(uint32_t flag);
	virtual void SetWinBMPFlag(uint32_t flag, bool value);
	void SetSourceBufferAreaFromWindowArea(const cRZRect *area);

protected:
	cIGZBuffer *bitmap;     // +0xDC
	bool alphaBlending;     // +0xE0
	float alpha;            // +0xE4
	cRZRect imageArea;      // +0xE8
	uint32_t bmpFlags;      // +0xF8
};

#pragma code_seg(".text$009BC06A")
bool cGZWinBMP::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0xC12CEA13)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinBMP *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009BC097")
bool cGZWinBMP::Shutdown()
{
	if (bitmap)
	{
		bitmap->Release();
		bitmap = NULL;
	}
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009BC0BD")
bool cGZWinBMP::GetBMP(uint32_t iid, void **outPtr)
{
	if (bitmap)
		return bitmap->QueryInterface(iid, outPtr);
	return false;
}

#pragma code_seg(".text$009BC0CF")
void cGZWinBMP::SetAlphaBlending(bool enable, float value)
{
	alphaBlending = enable;
	alpha = value;
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009BC0EE")
void cGZWinBMP::GetAlphaBlending(bool *enable, float *value)
{
	*enable = alphaBlending;
	*value = alpha;
}

#pragma code_seg(".text$009BC103")
void cGZWinBMP::SetImageArea(const cRZRect *area)
{
	imageArea = *area;
	if (bitmap)
	{
		if (imageArea.left < 0)
			imageArea.left = 0;
		if (imageArea.top < 0)
			imageArea.top = 0;
		if (imageArea.right > bitmap->Width())
			imageArea.right = bitmap->Width();
		if (imageArea.bottom > bitmap->Height())
			imageArea.bottom = bitmap->Height();
	}
}

#pragma code_seg(".text$009BC15F")
void cGZWinBMP::GetImageArea(cRZRect *area)
{
	*area = imageArea;
}

#pragma code_seg(".text$009BC171")
bool cGZWinBMP::GetWinBMPFlag(uint32_t flag)
{
	return (bmpFlags & flag) != 0;
}

#pragma code_seg(".text$009BC181")
void cGZWinBMP::SetWinBMPFlag(uint32_t flag, bool value)
{
	if (value)
		bmpFlags |= flag;
	else
		bmpFlags &= ~flag;
}

#pragma code_seg(".text$009BC21D")
bool cGZWinBMP::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	return SendMsg(notificationTarget, 5, key, modifiers, 0);
}

#pragma code_seg(".text$009BC237")
bool cGZWinBMP::GZOnKeyUp(uint32_t key, uint32_t modifiers)
{
	return SendMsg(notificationTarget, 6, key, modifiers, 0);
}

#pragma code_seg(".text$009BC251")
bool cGZWinBMP::IsPointInWindowScreenCoordinates(int32_t x, int32_t y)
{
	if (GetWinBMPFlag(4))
		return false;
	return cGZWin::IsPointInWindowScreenCoordinates(x, y);
}

#pragma code_seg(".text$009BC27C")
bool cGZWinBMP::GZOnMouseMove(int32_t x, int32_t z, uint32_t flags)
{
	return SendMsg(notificationTarget, 0xC89155E3, x, z, GetID());
}

#pragma code_seg(".text$009BC2A6")
bool cGZWinBMP::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
	return SendMsg(notificationTarget, 0x68915615, x, z, GetID());
}

#pragma code_seg(".text$009BC2D0")
bool cGZWinBMP::GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags)
{
	return SendMsg(notificationTarget, 0x28916985, x, z, GetID());
}

#pragma code_seg(".text$009BC447")
void cGZWinBMP::SetSourceBufferAreaFromWindowArea(const cRZRect *area)
{
	imageArea.Set(0, 0, area->right - area->left, area->bottom - area->top);
	if (bitmap)
	{
		if (imageArea.right > bitmap->Width())
			imageArea.right = bitmap->Width();
		if (imageArea.bottom > bitmap->Height())
			imageArea.bottom = bitmap->Height();
	}
}

#pragma code_seg(".text$009BC57E")
void cGZWinBMP::SetBMP(cIGZBuffer *newBitmap)
{
	if (newBitmap != bitmap)
	{
		if (newBitmap)
			newBitmap->AddRef();
		if (bitmap)
			bitmap->Release();
		bitmap = newBitmap;
		SetSourceBufferAreaFromWindowArea(GetArea());
		InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009BC52D")
bool cGZWinBMP::Init()
{
	if (IsInitialized())
		return true;
	cRZRect area(0, 0, GetW(), GetH());
	SetSourceBufferAreaFromWindowArea(&area);
	return cGZWin::Init();
}

#pragma code_seg(".text$009BC4BA")
cGZWinBMP::cGZWinBMP()
{
	bitmap = NULL;
	alphaBlending = false;
	alpha = 0.5f;
	imageArea.Set(0, 0, 0, 0);
	bmpFlags = 0x12;
}

#pragma code_seg(".text$009BC2FA")
cGZWinBMP::~cGZWinBMP()
{
	cGZWinBMP::Shutdown();
}

#pragma code_seg(".text$009BC199")
bool cGZWinBMP::DoMessage(cGZMessage &msg)
{
	uint32_t type = msg.type;
	if (type == 5 || type == 6)
		return cGZWin::DoMessage(msg);
	if (type == 7 || type == 0xD || type == 0xA)
		cGZWin::DoMessage(msg);
	if (GetWinBMPFlag(1) && parent)
	{
		if (msg.type >= 7 && msg.type <= 0xE)
		{
			msg.data1 += GetL();
			msg.data2 += GetT();
		}
		return parent->DoMessage(msg);
	}
	return false;
}

#pragma code_seg(".text$009BC325")
bool cGZWinBMP::GZPaint()
{
	if (!(bmpFlags & 2))
	{
		member6C->SetColor(GetFillColorRGB());
		member6C->Fill(rect24);
	}
	if (bitmap)
	{
		cRZRect src;
		if (!GetWinBMPFlag(0x10) && !GetWinBMPFlag(0x20))
			src = *bitmap->GetBufferArea();
		else
			src = imageArea;
		if (!GetWinBMPFlag(8))
		{
			cRZRect dst(rect24.left, rect24.top, rect24.left - src.left + src.right, rect24.top - src.top + src.bottom);
			if (GetWinBMPFlag(0x20))
			{
				dst.left += src.left;
				dst.right += src.left;
				dst.top += src.top;
				dst.bottom += src.top;
			}
			member6C->Blt(bitmap, src, dst);
		}
		else
		{
			src.right /= 3;
			src.bottom /= 3;
			RZDrawBltEdge(member6C, bitmap, &src, &rect24, true);
		}
	}
	return true;
}

#pragma code_seg()
