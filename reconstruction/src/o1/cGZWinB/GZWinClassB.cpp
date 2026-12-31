// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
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

#include <vector>

// ---- a colour-outlined window (name inferred), laid out as cIGZWinB (+0), cGZWin (+4)
// vtables 0xAE1A28 (interface base), 0xAE1A78 (interface), 0xAE1AC8 (window)
class cIGZFontService : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual void S5() = 0; virtual void S6() = 0; virtual void S7() = 0; virtual void S8() = 0;
	virtual void S9() = 0; virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0;
	virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0;
	virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0; virtual void S20() = 0;
	virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0; virtual void S24() = 0;
	virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0; virtual void S28() = 0;
	virtual void S29() = 0; virtual void S30() = 0;
	virtual void DefaultColor4(int32_t id, int32_t &red, int32_t &green, int32_t &blue) = 0;   // slot 31
	virtual uint32_t DefaultColor1(int32_t id) = 0;   // slot 32
};
cIGZFontService *RZGetFontService();   // 0x00913C72

struct cPoint2 { int32_t x, y; };

// (a 4-byte element with out-of-line copy, assignment and destructor)
struct cItem
{
	cItem(const cItem &other);   // 0x0099D8F3
	cItem &operator=(const cItem &other);   // 0x00427640
	~cItem();   // 0x005650A0
	int32_t value;
};

class cIGZWinB : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void SetStyle(uint32_t style) = 0;   // slot 3
	virtual uint32_t GetStyle() = 0;
	virtual void SetColor(int32_t index, uint8_t red, uint8_t green, uint8_t blue) = 0;
	virtual void GetColor(int32_t index, uint8_t &red, uint8_t &green, uint8_t &blue) = 0;
	virtual uint32_t GetColor0Native() = 0;
	virtual void SetFillColor(uint32_t color) = 0;
	virtual void SetColor1Native(uint32_t color) = 0;
	virtual uint32_t GetColor1Native() = 0;
	virtual uint32_t GetColor2Native() = 0;
	virtual void SetColor2Native(uint32_t color) = 0;
	virtual void Slot13() = 0;
	virtual void AutoSize(bool grow) = 0;
	virtual void GetRect(cRZRect *out) = 0;
	virtual int32_t GetPointCount() = 0;
	virtual bool GetPoints(cPoint2 *out) = 0;
	virtual cIGZWin *AsIGZWin() = 0;
};

class cGZWinB : public cIGZWinB, public cGZWin
{
public:
	cGZWinB();
	virtual bool DoMessage(cGZMessage &msg);   // 0x009CD718 (override; not matched yet)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual void SetFillColor(uint32_t color);
	virtual bool GZPaint();
	virtual ~cGZWinB();
	virtual void SetStyle(uint32_t newStyle);
	virtual uint32_t GetStyle();
	virtual void SetColor(int32_t index, uint8_t red, uint8_t green, uint8_t blue);
	virtual void GetColor(int32_t index, uint8_t &red, uint8_t &green, uint8_t &blue);
	virtual uint32_t GetColor0Native();
	virtual void SetColor1Native(uint32_t color);
	virtual uint32_t GetColor1Native();
	virtual uint32_t GetColor2Native();
	virtual void SetColor2Native(uint32_t color);
	virtual void Slot13();
	virtual void AutoSize(bool grow);
	virtual void GetRect(cRZRect *out);
	virtual int32_t GetPointCount();
	virtual bool GetPoints(cPoint2 *out);
	virtual cIGZWin *AsIGZWin();
	void ResetItems();   // 0x009CBE10
	void BuildItems();   // 0x009CBEEE

protected:
	uint32_t style;        // +0xDC
	uint32_t color1;       // +0xE0 (0xFFrrggbb)
	uint32_t color2;       // +0xE4
	int32_t pointCount;    // +0xE8
	cPoint2 *points;       // +0xEC
	bool built;            // +0xF0
	cRZRect rect;          // +0xF4
	std::vector<cItem> items;   // +0x104
};

#pragma code_seg(".text$009CB247")
bool cGZWinB::QueryInterface(uint32_t iid, void **outPtr)
{
	bool found = (iid == 0xE303E5AE);
	if (found)
	{
		*outPtr = static_cast<cIGZWinB *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009D6090")
uint32_t cGZWinB::AddRef()
{
	return cGZWin::AddRef();
}

#pragma code_seg(".text$009D6098")
uint32_t cGZWinB::Release()
{
	return cGZWin::Release();
}

#pragma code_seg(".text$009CBD01")
void cGZWinB::SetStyle(uint32_t newStyle)
{
	style = newStyle;
}

#pragma code_seg(".text$009CB390")
void cGZWinB::SetColor(int32_t index, uint8_t red, uint8_t green, uint8_t blue)
{
	switch (index)
	{
	case 0:
		cGZWin::SetFillColor(red, green, blue);
		break;
	case 1:
		color1 = (((0xFFFFFF00 | red) << 8 | green) << 8) | blue;
		break;
	case 2:
		color2 = (((0xFFFFFF00 | red) << 8 | green) << 8) | blue;
		break;
	}
}

#pragma code_seg(".text$009CB3FC")
void cGZWinB::GetColor(int32_t index, uint8_t &red, uint8_t &green, uint8_t &blue)
{
	uint8_t *c;
	switch (index)
	{
	case 0:
		cGZWin::GetFillColor(red, green, blue);
		return;
	case 1:
		c = (uint8_t *)&color1;
		break;
	case 2:
		c = (uint8_t *)&color2;
		break;
	default:
		return;
	}
	red = c[2];
	green = c[1];
	blue = c[0];
}

#pragma code_seg(".text$009CB449")
uint32_t cGZWinB::GetColor0Native()
{
	return cGZWin::GetFillColor();
}

#pragma code_seg(".text$009CB451")
void cGZWinB::SetFillColor(uint32_t color)
{
	cGZWin::SetFillColor(color);
}

#pragma code_seg(".text$009CB459")
void cGZWinB::SetColor1Native(uint32_t color)
{
	uint8_t red, green, blue;
	RZGetGraphicSystem()->ConvertNativeValueToRGB(color, red, green, blue);
	SetColor(1, red, green, blue);
}

#pragma code_seg(".text$009CB497")
void cGZWinB::SetColor2Native(uint32_t color)
{
	uint8_t red, green, blue;
	RZGetGraphicSystem()->ConvertNativeValueToRGB(color, red, green, blue);
	SetColor(2, red, green, blue);
}

#pragma code_seg(".text$009CB4D5")
uint32_t cGZWinB::GetColor1Native()
{
	cIGZGraphicSystem *g = RZGetGraphicSystem();
	uint8_t *c = (uint8_t *)&color1;
	return g->ConvertRGBValueToNative(c[2], c[1], c[0]);
}

#pragma code_seg(".text$009CB500")
uint32_t cGZWinB::GetColor2Native()
{
	cIGZGraphicSystem *g = RZGetGraphicSystem();
	uint8_t *c = (uint8_t *)&color2;
	return g->ConvertRGBValueToNative(c[2], c[1], c[0]);
}

#pragma code_seg(".text$009CB269")
void cGZWinB::AutoSize(bool shrink)
{
	int32_t w = rect.right;
	if (!shrink && w < GetW())
		w = GetW();
	if (w < 0)
		w = 0;
	int32_t h = rect.bottom;
	if (!shrink && h < GetH())
		h = GetH();
	if (h < 0)
		h = 0;
	SetSize(w, h);
}

#pragma code_seg(".text$009CB2EE")
void cGZWinB::GetRect(cRZRect *out)
{
	*out = rect;
}

#pragma code_seg(".text$009CB303")
int32_t cGZWinB::GetPointCount()
{
	if (style & 0x10)
		return pointCount;
	return 4;
}

#pragma code_seg(".text$009CB317")
bool cGZWinB::GetPoints(cPoint2 *out)
{
	if (style & 0x10)
	{
		for (int32_t i = 0; i < pointCount; i++)
			out[i] = points[i];
	}
	else
	{
		out[0].x = rect24.left;
		out[0].y = rect24.top;
		out[1].x = rect24.left;
		out[1].y = rect24.bottom;
		out[2].x = rect24.right;
		out[2].y = rect24.bottom;
		out[3].x = rect24.right;
		out[3].y = rect24.top;
	}
	return true;
}

#pragma code_seg(".text$009CBE10")
void cGZWinB::ResetItems()
{
	items.clear();
	built = false;
}

#pragma code_seg(".text$009CC1F8")
void cGZWinB::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	cGZWin::SetArea(left, top, right, bottom);
	ResetItems();
	BuildItems();
}

#pragma code_seg(".text$009CBBFF")
cGZWinB::cGZWinB()
	: style(1), color1(0), color2(0xFFFFFFFF), pointCount(0), points(0), built(false), rect(0, 0, 0, 0)
{
	int32_t r, g, b;
	RZGetFontService()->DefaultColor4(0xA8963FAD, r, g, b);
	SetColor(1, r, g, b);
	RZGetFontService()->DefaultColor4(0x08963FAF, r, g, b);
	SetColor(2, r, g, b);
	RZGetFontService()->DefaultColor4(0x68963F6F, r, g, b);
	SetColor(0, r, g, b);
}

#pragma code_seg(".text$009CBE2C")
cGZWinB::~cGZWinB()
{
	delete points;
	ResetItems();
}
#pragma code_seg()
