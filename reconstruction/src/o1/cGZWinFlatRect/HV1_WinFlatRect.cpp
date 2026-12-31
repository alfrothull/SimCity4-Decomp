// flags: o1
// cGZWinFlatRect (name inferred from GZIID 0xC2AFA76F, cIGZWinFlatRect): a
// cGZWin filled with its fill colour, with up to four edge lines. Constructor
// 0x009CD842, vtables 0x00AE20A0 (cGZWin) and 0x00AE2050 (cIGZWinFlatRect at
// +0xD8).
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

static const uint32_t GZIID_cIGZWinFlatRect = 0xC2AFA76F;

// (slots 4-7 have cIGZWin's names so that one override serves both)
class cIGZWinFlatRect : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	// (cl numbers overloads in reverse order of declaration)
	virtual void SetFillColor(uint8_t red, uint8_t green, uint8_t blue) = 0;   // slot 5
	virtual void SetFillColor(uint32_t color) = 0;   // slot 4
	virtual void GetFillColor(uint8_t &red, uint8_t &green, uint8_t &blue) = 0;   // slot 7
	virtual uint32_t GetFillColor() = 0;   // slot 6
	virtual void SetEdgeColorNative(uint32_t color) = 0;
	virtual void SetEdgeColorRGB(uint8_t red, uint8_t green, uint8_t blue) = 0;
	virtual void SetEdgeColor(uint32_t edge, uint8_t red, uint8_t green, uint8_t blue) = 0;
	virtual void GetEdgeColor(uint32_t edge, uint8_t &red, uint8_t &green, uint8_t &blue) = 0;
	virtual bool SetEdgeFlags(uint8_t flags) = 0;
	virtual uint32_t GetEdgeFlags() = 0;
	virtual uint32_t GetEdgeFlag(uint8_t flag) = 0;
	virtual void SetEdgeColorsNative(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom) = 0;
	virtual void GetEdgeColorsNative(uint32_t &left, uint32_t &top, uint32_t &right, uint32_t &bottom) = 0;
	virtual bool FitToRect(const cRZRect &bounds) = 0;
	virtual bool SetAnchor(uint8_t anchor) = 0;
	virtual uint32_t GetAnchor() = 0;
};

class cGZWinFlatRect : public cGZWin, public cIGZWinFlatRect
{
public:
	cGZWinFlatRect();
	virtual ~cGZWinFlatRect();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cGZWin::AddRef(); }
	virtual uint32_t Release() { return cGZWin::Release(); }
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool GZPaint();
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);

	virtual cIGZWin *AsIGZWin() { return this; }
	virtual void SetFillColor(uint32_t color);
	virtual void SetFillColor(uint8_t red, uint8_t green, uint8_t blue);
	virtual uint32_t GetFillColor();
	virtual void GetFillColor(uint8_t &red, uint8_t &green, uint8_t &blue);
	virtual void SetEdgeColorNative(uint32_t color);
	virtual void SetEdgeColorRGB(uint8_t red, uint8_t green, uint8_t blue);
	virtual void SetEdgeColor(uint32_t edge, uint8_t red, uint8_t green, uint8_t blue);
	virtual void GetEdgeColor(uint32_t edge, uint8_t &red, uint8_t &green, uint8_t &blue);
	virtual bool SetEdgeFlags(uint8_t flags);
	virtual uint32_t GetEdgeFlags();
	virtual uint32_t GetEdgeFlag(uint8_t flag);
	virtual void SetEdgeColorsNative(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom);
	virtual void GetEdgeColorsNative(uint32_t &left, uint32_t &top, uint32_t &right, uint32_t &bottom);
	virtual bool FitToRect(const cRZRect &bounds);
	virtual bool SetAnchor(uint8_t anchor);
	virtual uint32_t GetAnchor();

protected:
	uint8_t anchor;               // +0xDC
	uint8_t edgeFlags;            // +0xDD (1 left, 2 top, 4 right, 8 bottom, 0x40 no fill)
	uint32_t edgeColors[4];       // +0xE0
};

// (009CD1B2: defined in another integrated source)

#pragma code_seg(".text$009CD1D2")
bool cGZWinFlatRect::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == GZIID_cIGZWinFlatRect)
	{
		*outPtr = static_cast<cIGZWinFlatRect *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009CD1FF")
bool cGZWinFlatRect::GZPaint()
{
	if (!(edgeFlags & 0x40))
	{
		member6C->SetColor(GetFillColorRGB());
		member6C->Fill(rect24);
	}
	if (edgeFlags & 0xBF)
	{
		cRZRect rect = rect24;
		int32_t right = rect.right - 1;
		int32_t bottom = rect.bottom - 1;
		if (edgeFlags & 1)
		{
			member6C->SetColor(edgeColors[0]);
			member6C->Line(rect.left, rect.top, rect.left, bottom);
		}
		if (edgeFlags & 2)
		{
			member6C->SetColor(edgeColors[1]);
			member6C->Line(rect.left, rect.top, right, rect.top);
		}
		if (edgeFlags & 4)
		{
			member6C->SetColor(edgeColors[2]);
			member6C->Line(right, rect.top, right, bottom);
		}
		if (edgeFlags & 8)
		{
			member6C->SetColor(edgeColors[3]);
			member6C->Line(rect.left, bottom, right, bottom);
		}
	}
	return true;
}

#pragma code_seg(".text$009CD300")
bool cGZWinFlatRect::SetEdgeFlags(uint8_t flags)
{
	edgeFlags = flags;
	if (flags & 0x30)
	{
		uint8_t darkRed = 0, darkGreen = 0, darkBlue = 0;
		uint8_t lightRed = 0xFF, lightGreen = 0xFF, lightBlue = 0xFF;
		cIGZWinCtrlMgr *service = RZGetWinCtrlMgr();
		if (service)
		{
			service->DefaultColor(0xA8963FAD, darkRed, darkGreen, darkBlue);
			service->DefaultColor(0x08963FAF, lightRed, lightGreen, lightBlue);
		}
		if (edgeFlags & 0x10)
		{
			SetEdgeColor(0, lightRed, lightGreen, lightBlue);
			SetEdgeColor(1, lightRed, lightGreen, lightBlue);
			SetEdgeColor(2, darkRed, darkGreen, darkBlue);
			SetEdgeColor(3, darkRed, darkGreen, darkBlue);
		}
		else if (edgeFlags & 0x20)
		{
			SetEdgeColor(0, darkRed, darkGreen, darkBlue);
			SetEdgeColor(1, darkRed, darkGreen, darkBlue);
			SetEdgeColor(2, lightRed, lightGreen, lightBlue);
			SetEdgeColor(3, lightRed, lightGreen, lightBlue);
		}
		edgeFlags |= 0xF;
	}
	return true;
}

#pragma code_seg(".text$009CD40A")
uint32_t cGZWinFlatRect::GetEdgeFlags()
{
	return edgeFlags;
}

// (009CD40F: defined in another integrated source)

#pragma code_seg(".text$009CD41F")
void cGZWinFlatRect::SetFillColor(uint32_t color)
{
	cGZWin::SetFillColor(color);
}

#pragma code_seg(".text$009CD424")
void cGZWinFlatRect::SetFillColor(uint8_t red, uint8_t green, uint8_t blue)
{
	cGZWin::SetFillColor(red, green, blue);
}

#pragma code_seg(".text$009CD429")
uint32_t cGZWinFlatRect::GetFillColor()
{
	return cGZWin::GetFillColor();
}

#pragma code_seg(".text$009CD42E")
void cGZWinFlatRect::GetFillColor(uint8_t &red, uint8_t &green, uint8_t &blue)
{
	cGZWin::GetFillColor(red, green, blue);
}

#pragma code_seg(".text$009CD433")
void cGZWinFlatRect::SetEdgeColorNative(uint32_t color)
{
	uint32_t red, green, blue;
	cIGZGraphicSystem *graphics = RZGetGraphicSystem();
	graphics->ConvertNativeValueToRGB(color, (uint8_t &)red, (uint8_t &)green, (uint8_t &)blue);
	SetEdgeColorRGB((uint8_t)red, (uint8_t)green, (uint8_t)blue);
}

#pragma code_seg(".text$009CD46F")
void cGZWinFlatRect::SetEdgeColorRGB(uint8_t red, uint8_t green, uint8_t blue)
{
	uint32_t color = (red << 16) | (green << 8) | blue;
	edgeColors[0] = edgeColors[1] = edgeColors[2] = edgeColors[3] = color;
}

#pragma code_seg(".text$009CD492")
void cGZWinFlatRect::SetEdgeColorsNative(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom)
{
	cIGZGraphicSystem *graphics = RZGetGraphicSystem();
	if (graphics)
	{
		uint8_t red, green, blue;
		graphics->ConvertNativeValueToRGB(left, red, green, blue);
		edgeColors[0] = (red << 16) | (green << 8) | blue;
		graphics->ConvertNativeValueToRGB(top, red, green, blue);
		edgeColors[1] = (red << 16) | (green << 8) | blue;
		graphics->ConvertNativeValueToRGB(right, red, green, blue);
		edgeColors[2] = (red << 16) | (green << 8) | blue;
		graphics->ConvertNativeValueToRGB(bottom, red, green, blue);
		edgeColors[3] = (red << 16) | (green << 8) | blue;
	}
}

#pragma code_seg(".text$009CD563")
void cGZWinFlatRect::GetEdgeColorsNative(uint32_t &left, uint32_t &top, uint32_t &right, uint32_t &bottom)
{
	cIGZGraphicSystem *graphics = RZGetGraphicSystem();
	if (graphics)
	{
		const uint8_t *c = (const uint8_t *)&edgeColors[0];
		left = graphics->ConvertRGBValueToNative(c[2], c[1], c[0]);
		c = (const uint8_t *)&edgeColors[1];
		top = graphics->ConvertRGBValueToNative(c[2], c[1], c[0]);
		c = (const uint8_t *)&edgeColors[2];
		right = graphics->ConvertRGBValueToNative(c[2], c[1], c[0]);
		c = (const uint8_t *)&edgeColors[3];
		bottom = graphics->ConvertRGBValueToNative(c[2], c[1], c[0]);
	}
}

#pragma code_seg(".text$009CD603")
void cGZWinFlatRect::SetEdgeColor(uint32_t edge, uint8_t red, uint8_t green, uint8_t blue)
{
	switch (edge)
	{
	case 0:
		edgeColors[0] = (red << 16) | (green << 8) | blue;
		break;
	case 1:
		edgeColors[1] = (red << 16) | (green << 8) | blue;
		break;
	case 2:
		edgeColors[2] = (red << 16) | (green << 8) | blue;
		break;
	case 3:
		edgeColors[3] = (red << 16) | (green << 8) | blue;
		break;
	}
}

#pragma code_seg(".text$009CD671")
void cGZWinFlatRect::GetEdgeColor(uint32_t edge, uint8_t &red, uint8_t &green, uint8_t &blue)
{
	const uint8_t *c;
	switch (edge)
	{
	case 0:
		c = (const uint8_t *)&edgeColors[0];
		red = c[2];
		green = c[1];
		blue = c[0];
		break;
	case 1:
		c = (const uint8_t *)&edgeColors[1];
		red = c[2];
		green = c[1];
		blue = c[0];
		break;
	case 2:
		c = (const uint8_t *)&edgeColors[2];
		red = c[2];
		green = c[1];
		blue = c[0];
		break;
	case 3:
		c = (const uint8_t *)&edgeColors[3];
		red = c[2];
		green = c[1];
		blue = c[0];
		break;
	}
}

// (009CD6E0: defined in another integrated source)

#pragma code_seg(".text$009CD6EC")
uint32_t cGZWinFlatRect::GetAnchor()
{
	return anchor;
}

#pragma code_seg(".text$009CD718")
bool cGZWinFlatRect::DoMessage(cGZMessage &msg)
{
	if (parent)
	{
		if (msg.type >= 7 && msg.type <= 14)
		{
			msg.data1 += GetL();
			msg.data2 += GetT();
		}
		return parent->DoMessage(msg);
	}
	return false;
}

// (009CD75C: defined in another integrated source)

// (009CD789: defined in another integrated source)

// (009CD842: defined in another integrated source)

#pragma code_seg()
