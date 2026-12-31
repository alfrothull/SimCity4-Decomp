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

// ---- a colour-outlined window (name inferred), laid out as cIGZWinB_009CBEEE (+0), cGZWin (+4)
// vtables 0xAE1A28 (interface base), 0xAE1A78 (interface), 0xAE1AC8 (window)
class cIGZFontService_009CBEEE : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual void S5_009CBEEE() = 0; virtual void S6_009CBEEE() = 0; virtual void S7_009CBEEE() = 0; virtual void S8() = 0;
	virtual void S9_009CBEEE() = 0; virtual void S10_009CBEEE() = 0; virtual void S11_009CBEEE() = 0; virtual void S12() = 0;
	virtual void S13_009CBEEE() = 0; virtual void S14_009CBEEE() = 0; virtual void S15_009CBEEE() = 0; virtual void S16() = 0;
	virtual void S17_009CBEEE() = 0; virtual void S18() = 0; virtual void S19() = 0; virtual void S20() = 0;
	virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0; virtual void S24() = 0;
	virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0; virtual void S28() = 0;
	virtual void S29() = 0; virtual void S30_009CBEEE() = 0;
	virtual void DefaultColor4_009CBEEE(int32_t id, int32_t &red, int32_t &green, int32_t &blue) = 0;   // slot 31
	virtual uint32_t DefaultColor1_009CBEEE(int32_t id) = 0;   // slot 32
};
cIGZFontService_009CBEEE *RZGetFontService_009CBEEE();   // 0x00913C72

struct cPoint2_009CBEEE { cPoint2_009CBEEE(); int32_t x, y; };   // ctor 0x00441A50

// (a 4-byte element with out-of-line copy, assignment and destructor)
typedef std::list<uint32_t> cItem_009CBEEE;

class cIGZWinB_009CBEEE : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void SetStyle_009CBEEE(uint32_t style) = 0;   // slot 3
	virtual uint32_t GetStyle_009CBEEE() = 0;
	virtual void SetColor(int32_t index, uint8_t red, uint8_t green, uint8_t blue) = 0;
	virtual void GetColor(int32_t index, uint8_t &red, uint8_t &green, uint8_t &blue) = 0;
	virtual uint32_t GetColor0Native_009CBEEE() = 0;
	virtual void SetFillColor(uint32_t color) = 0;
	virtual void SetColor1Native_009CBEEE(uint32_t color) = 0;
	virtual uint32_t GetColor1Native_009CBEEE() = 0;
	virtual uint32_t GetColor2Native_009CBEEE() = 0;
	virtual void SetColor2Native_009CBEEE(uint32_t color) = 0;
	virtual void Slot13() = 0;
	virtual void AutoSize_009CBEEE(bool grow) = 0;
	virtual void GetRect_009CBEEE(cRZRect *out) = 0;
	virtual int32_t GetPointCount_009CBEEE() = 0;
	virtual bool GetPoints_009CBEEE(cPoint2_009CBEEE *out) = 0;
	virtual cIGZWin *AsIGZWin() = 0;
};

class cGZWinB_009CBEEE : public cIGZWinB_009CBEEE, public cGZWin
{
public:
	cGZWinB_009CBEEE();
	virtual bool DoMessage(cGZMessage &msg);   // 0x009CD718 (override; not matched yet)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual void SetFillColor(uint32_t color);
	virtual bool GZPaint();
	virtual ~cGZWinB_009CBEEE();
	virtual void SetStyle_009CBEEE(uint32_t newStyle);
	virtual uint32_t GetStyle_009CBEEE();
	virtual void SetColor(int32_t index, uint8_t red, uint8_t green, uint8_t blue);
	virtual void GetColor(int32_t index, uint8_t &red, uint8_t &green, uint8_t &blue);
	virtual uint32_t GetColor0Native_009CBEEE();
	virtual void SetColor1Native_009CBEEE(uint32_t color);
	virtual uint32_t GetColor1Native_009CBEEE();
	virtual uint32_t GetColor2Native_009CBEEE();
	virtual void SetColor2Native_009CBEEE(uint32_t color);
	virtual void Slot13();
	virtual void AutoSize_009CBEEE(bool grow);
	virtual void GetRect_009CBEEE(cRZRect *out);
	virtual int32_t GetPointCount_009CBEEE();
	virtual bool GetPoints_009CBEEE(cPoint2_009CBEEE *out);
	virtual cIGZWin *AsIGZWin();
	void ResetItems_009CBEEE();   // 0x009CBE10
	void BuildItems();   // 0x009CBEEE
	bool SetPointsImpl_009CBEEE(int32_t n, const cPoint2_009CBEEE *pts, bool autosize, bool shrink);   // 0x009CC050 (slot 13)

protected:
	uint32_t style;        // +0xDC
	uint32_t color1;       // +0xE0 (0xFFrrggbb)
	uint32_t color2;       // +0xE4
	int32_t pointCount;    // +0xE8
	cPoint2_009CBEEE *points;       // +0xEC
	bool built;            // +0xF0
	cRZRect rect;          // +0xF4
	std::vector<cItem_009CBEEE> items;   // +0x104
};

#pragma code_seg(".text$009CBEEE")
void cGZWinB_009CBEEE::BuildItems()
{
	if (built)
		return;
	int32_t h = rect24.bottom - rect24.top;
	if (h == 0)
		return;
	items.resize(h);
	for (int32_t y = 0; y < h; y++)
	{
		for (int32_t i = 0; i < pointCount; i++)
		{
			cPoint2_009CBEEE *p = &points[i];
			cPoint2_009CBEEE *q = (i < pointCount - 1) ? p + 1 : points;
			if (p->y == y && q->y == y)
			{
				int32_t prevY = i > 0 ? p[-1].y : points[pointCount - 1].y;
				int32_t nextY = points[(i + 2) % pointCount].y;
				if ((prevY < y && nextY < y) || (prevY > y && nextY > y))
				{
					if (q->x > p->x)
						items[y].push_back(p->x);
					else
						items[y].push_back(q->x);
				}
			}
			else if (q->y != y)
			{
				if (p->y == y)
					items[y].push_back(p->x);
				else if (!((p->y < y && q->y < y) || (p->y > y && q->y > y)))
					items[y].push_back((y - p->y) * (q->x - p->x) / (q->y - p->y) + p->x);
			}
		}
		items[y].sort();
	}
	built = true;
}

#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
