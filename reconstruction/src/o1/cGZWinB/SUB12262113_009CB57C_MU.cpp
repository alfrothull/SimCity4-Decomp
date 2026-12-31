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

// ---- a colour-outlined window (name inferred), laid out as cIGZWinB_009CB57C (+0), cGZWin (+4)
// vtables 0xAE1A28 (interface base), 0xAE1A78 (interface), 0xAE1AC8 (window)
class cIGZFontService_009CB57C : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual void S5_009CB57C() = 0; virtual void S6_009CB57C() = 0; virtual void S7_009CB57C() = 0; virtual void S8() = 0;
	virtual void S9_009CB57C() = 0; virtual void S10_009CB57C() = 0; virtual void S11_009CB57C() = 0; virtual void S12() = 0;
	virtual void S13_009CB57C() = 0; virtual void S14_009CB57C() = 0; virtual void S15_009CB57C() = 0; virtual void S16() = 0;
	virtual void S17_009CB57C() = 0; virtual void S18() = 0; virtual void S19() = 0; virtual void S20() = 0;
	virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0; virtual void S24() = 0;
	virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0; virtual void S28() = 0;
	virtual void S29() = 0; virtual void S30_009CB57C() = 0;
	virtual void DefaultColor4_009CB57C(int32_t id, int32_t &red, int32_t &green, int32_t &blue) = 0;   // slot 31
	virtual uint32_t DefaultColor1_009CB57C(int32_t id) = 0;   // slot 32
};
cIGZFontService_009CB57C *RZGetFontService_009CB57C();   // 0x00913C72

struct cPoint2_009CB57C { cPoint2_009CB57C(); int32_t x, y; };   // ctor 0x00441A50

// (a 4-byte element with out-of-line copy, assignment and destructor)
typedef std::list<int> cItem_009CB57C;

class cIGZWinB_009CB57C : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void SetStyle_009CB57C(uint32_t style) = 0;   // slot 3
	virtual uint32_t GetStyle_009CB57C() = 0;
	virtual void SetColor(int32_t index, uint8_t red, uint8_t green, uint8_t blue) = 0;
	virtual void GetColor(int32_t index, uint8_t &red, uint8_t &green, uint8_t &blue) = 0;
	virtual uint32_t GetColor0Native_009CB57C() = 0;
	virtual void SetFillColor(uint32_t color) = 0;
	virtual void SetColor1Native_009CB57C(uint32_t color) = 0;
	virtual uint32_t GetColor1Native_009CB57C() = 0;
	virtual uint32_t GetColor2Native_009CB57C() = 0;
	virtual void SetColor2Native_009CB57C(uint32_t color) = 0;
	virtual void Slot13() = 0;
	virtual void AutoSize_009CB57C(bool grow) = 0;
	virtual void GetRect_009CB57C(cRZRect *out) = 0;
	virtual int32_t GetPointCount_009CB57C() = 0;
	virtual bool GetPoints_009CB57C(cPoint2_009CB57C *out) = 0;
	virtual cIGZWin *AsIGZWin() = 0;
};

class cGZWinB_009CB57C : public cIGZWinB_009CB57C, public cGZWin
{
public:
	cGZWinB_009CB57C();
	virtual bool DoMessage(cGZMessage &msg);   // 0x009CD718 (override; not matched yet)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual void SetFillColor(uint32_t color);
	virtual bool GZPaint();
	virtual ~cGZWinB_009CB57C();
	virtual void SetStyle_009CB57C(uint32_t newStyle);
	virtual uint32_t GetStyle_009CB57C();
	virtual void SetColor(int32_t index, uint8_t red, uint8_t green, uint8_t blue);
	virtual void GetColor(int32_t index, uint8_t &red, uint8_t &green, uint8_t &blue);
	virtual uint32_t GetColor0Native_009CB57C();
	virtual void SetColor1Native_009CB57C(uint32_t color);
	virtual uint32_t GetColor1Native_009CB57C();
	virtual uint32_t GetColor2Native_009CB57C();
	virtual void SetColor2Native_009CB57C(uint32_t color);
	virtual void Slot13();
	virtual void AutoSize_009CB57C(bool grow);
	virtual void GetRect_009CB57C(cRZRect *out);
	virtual int32_t GetPointCount_009CB57C();
	virtual bool GetPoints_009CB57C(cPoint2_009CB57C *out);
	virtual cIGZWin *AsIGZWin();
	void ResetItems_009CB57C();   // 0x009CBE10
	void BuildItems_009CB57C();   // 0x009CBEEE
	bool SetPointsImpl_009CB57C(int32_t n, const cPoint2_009CB57C *pts, bool autosize, bool shrink);   // 0x009CC050 (slot 13)

protected:
	uint32_t style;        // +0xDC
	uint32_t color1;       // +0xE0 (0xFFrrggbb)
	uint32_t color2;       // +0xE4
	int32_t pointCount;    // +0xE8
	cPoint2_009CB57C *points;       // +0xEC
	bool built;            // +0xF0
	cRZRect rect;          // +0xF4
	std::vector<cItem_009CB57C> items;   // +0x104
};

#pragma code_seg(".text$009CB57C")
bool cGZWinB_009CB57C::GZPaint()
{
    cRZRect r = rect24;
    if (r.right - r.left == 0 || r.bottom - r.top == 0)
    {
        return true;
    }
    if (style & 0x10)
    {
        if ((style & 0x20) && pointCount >= 3 && built)
        {
            int32_t y = 0;
            if (r.bottom - r.top > 0)
            {
                do
                {
                    member6C->SetColor(GetFillColorRGB());
                    cItem_009CB57C::iterator it = items[y].begin();
                    cItem_009CB57C::iterator last = items[y].end();
                    while (it != last)
                    {
                        int32_t x1 = *it++;
                        if (it == last)
                        {
                            break;
                        }
                        int32_t x2 = *it++;
                        if (x1 != x2)
                        {
                            member6C->Line(x1 + r.left, r.top + y, x2 + r.left, r.top + y);
                        }
                    }
                    y++;
                }
                while (y < r.bottom - r.top);
            }
        }
        if (style & 7)
        {
            for (int32_t i = 0; i < pointCount; i++)
            {
                cPoint2_009CB57C *p = &points[i];
                cPoint2_009CB57C cur = *p;
                cPoint2_009CB57C *q = (i == pointCount - 1) ? points : p + 1;
                cPoint2_009CB57C next = *q;
                bool flag = (next.y > cur.y) || (next.y == cur.y && next.x < cur.x);
                uint32_t light, dark;
                if (style & 2)
                {
                    light = color1;
                    dark = color2;
                }
                else if (style & 4)
                {
                    light = color2;
                    dark = color1;
                }
                else
                {
                    light = dark = color1;
                }
                member6C->SetColor(flag ? light : dark);
                member6C->Line(cur.x + r.left, cur.y + r.top, next.x + r.left, next.y + r.top);
            }
        }
    }
    else
    {
        if (style & 0x20)
        {
            member6C->SetColor(GetFillColorRGB());
            member6C->Fill(r);
        }
        uint32_t light, dark;
        if (style & 2)
        {
            light = color1;
            dark = color2;
        }
        else if (style & 4)
        {
            light = color2;
            dark = color1;
        }
        else
        {
            light = dark = color1;
        }
        r.right--;
        r.bottom--;
        member6C->SetColor(light);
        member6C->Line(r.left, r.top, r.right, r.top);
        member6C->Line(r.left, r.top, r.left, r.bottom);
        if (dark != light)
        {
            member6C->SetColor(dark);
        }
        member6C->Line(r.right, r.top, r.right, r.bottom);
        member6C->Line(r.left, r.bottom, r.right, r.bottom);
    }
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
