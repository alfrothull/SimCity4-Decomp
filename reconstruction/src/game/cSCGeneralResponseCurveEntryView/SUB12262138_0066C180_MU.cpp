#include <math.h>
#include <vector>
#include <algorithm>
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"
#include "cRZVariant.h"
#include "cIGZFramework.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWin.h"
#include "cIGZWinText.h"

class cGZWin : public cIGZWin
{
public:
	bool IsInitialized();   // 0x0099BC31
	virtual bool Init();    // 0x0099C2C3
private:
	uint8_t pad_0x04[0xd8 - 4];
};

// the axes of the line graph window (iid 0x02CF2351)
class cIGZWinGraphAxes_0066C180 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0066C180();
	virtual void vfn_0x10_0066C180();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20_0066C180();
	virtual void vfn_0x24(uint32_t color);   // 0x24
	virtual void vfn_0x28_0066C180();
	virtual void vfn_0x2c();
	virtual void vfn_0x30_0066C180();
	virtual void vfn_0x34_0066C180();
	virtual void vfn_0x38_0066C180();
	virtual void SetMinimum(int axis, float value);   // 0x3c
	virtual void SetMaximum(int axis, float value);   // 0x40
	virtual void vfn_0x44_0066C180();
	virtual void vfn_0x48_0066C180(uint32_t color);   // 0x48
	virtual void SetAxisLabel_0066C180(int axis, const cIGZString &label, int unused);   // 0x4c
	virtual void vfn_0x50_0066C180();
	virtual void vfn_0x54_0066C180(int axis, void *font, uint32_t color);   // 0x54
	virtual void vfn_0x58_0066C180(int axis, int value);   // 0x58
	virtual void vfn_0x5c_0066C180(int axis, int value);   // 0x5c
	virtual void SetStep(int axis, float value);   // 0x60
	virtual void vfn_0x64_0066C180();
	virtual void vfn_0x68_0066C180(int axis, int value);   // 0x68
	virtual void vfn_0x6c();
	virtual void vfn_0x70_0066C180();
	virtual void vfn_0x74_0066C180(int axis, void *font, uint32_t color);   // 0x74
	virtual void vfn_0x78_0066C180(int axis, int value);   // 0x78
	virtual void vfn_0x7c_0066C180(uint32_t color);   // 0x7c
	virtual void vfn_0x80_0066C180();
	virtual void vfn_0x84_0066C180();
	virtual void vfn_0x88_0066C180();
	virtual void vfn_0x8c_0066C180();
	virtual void vfn_0x90_0066C180();
	virtual void vfn_0x94_0066C180();
	virtual void vfn_0x98_0066C180();
	virtual void vfn_0x9c_0066C180(void *font, uint32_t flags);   // 0x9c
};
// the plotted points of the line graph window (iid 0x32CF2351)
class cIGZWinGraphPlot_0066C180 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0066C180(void *font, uint32_t flags);   // 0x0c
	virtual void vfn_0x10_0066C180();
	virtual void vfn_0x14(int value);   // 0x14
	virtual void vfn_0x18(int value);   // 0x18
	virtual void vfn_0x1c(int a, int b);   // 0x1c
	virtual void vfn_0x20_0066C180();
	virtual void vfn_0x24(uint32_t color, int index);   // 0x24
	virtual void vfn_0x28_0066C180();
	virtual void vfn_0x2c(int a, int b);   // 0x2c
	virtual void vfn_0x30_0066C180();
	virtual void vfn_0x34_0066C180();
	virtual void vfn_0x38_0066C180();
	virtual void AddPoint(float x, float y, int a, int b);   // 0x3c
	virtual void vfn_0x40_0066C180();
	virtual void vfn_0x44_0066C180();
	virtual void vfn_0x48_0066C180();
	virtual void vfn_0x4c_0066C180();
	virtual void vfn_0x50_0066C180();
	virtual void vfn_0x54_0066C180();
	virtual void vfn_0x58_0066C180();
	virtual void vfn_0x5c_0066C180();
	virtual void vfn_0x60_0066C180();
	virtual void vfn_0x64_0066C180();
	virtual void vfn_0x68_0066C180();
	virtual void vfn_0x6c(int value);   // 0x6c
};
class cISCPropertyEntryView_0066C180
{
public:
	virtual void vfn_0x00_0066C180();
	virtual void vfn_0x04_0066C180();
	virtual void vfn_0x08_0066C180();
	virtual void vfn_0x0c_0066C180();
	virtual void vfn_0x10_0066C180();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void GetValue(cRZVariant *value);   // 0x1c
};
struct cCurvePoint_0066C180 { float x, y; };

class cSCGeneralResponseCurveEntryView_0066C180 : public cGZWin, public cISCPropertyEntryView_0066C180
{
public:
	virtual bool Init();
	bool DoButtonPress_0066C180(int id);
	void SetCurrentPoint_0066C180(float x, float y);   // 0x0066C060
	void UpdateCurveDisplay();                // 0x0066C180
private:
	cRZVariant mValue;                // +0xdc
	uint32_t mTextColor;              // +0xf0
	uint32_t field_0xf4;
	uint32_t field_0xf8;
	uint32_t mPropertyID;             // +0xfc
	uint32_t field_0x100;
	std::vector<cCurvePoint_0066C180> mPoints; // +0x104
};

cIGZFramework *RZGetFramework();   // 0x008793EC

class cGraphicSystemServicePtr_0066C180
{
public:
	cGraphicSystemServicePtr_0066C180() : service(0)
	{
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(0xc416025c, 0x73283c, (void **)&service);
	}
	~cGraphicSystemServicePtr_0066C180();   // 0x004495C0
	cIGZGraphicSystem *operator->() const { return service; }
private:
	cIGZGraphicSystem *service;
};
bool GetPropertyValueString_0066C180(uint32_t propertyID, cRZVariant *value, cIGZString *text);   // 0x00674140

#pragma code_seg(".text$0066C180")
void cSCGeneralResponseCurveEntryView_0066C180::UpdateCurveDisplay()
{
	cIGZWin *win = GetChildWindowFromID(0x26c10a3a);
	if (win)
	{
		cRZString text;
		cRZVariant value;
		GetValue(&value);
		GetPropertyValueString_0066C180(mPropertyID, &value, &text);
		cIGZWinText *textWin;
		win->QueryInterface(0x212cdc1f, (void **)&textWin);
		textWin->SetCaption(text);
		textWin->Release();
	}
	win = GetChildWindowFromID(0x26c10a3d);
	if (win)
	{
		cIGZWinGraphPlot_0066C180 *plot;
		cIGZWinGraphAxes_0066C180 *axes;
		win->QueryInterface(0x32cf2351, (void **)&plot);
		win->QueryInterface(0x2cf2351, (void **)&axes);
		plot->vfn_0x18(-1);
		plot->vfn_0x14(-1);
		plot->vfn_0x2c(1, -1);
		plot->vfn_0x1c(0x2b, -1);
		{
			cGraphicSystemServicePtr_0066C180 graphics;
			plot->vfn_0x24(graphics->ConvertRGBValueToNative(0, 0, 0), -1);
		}
		float minX, minY, maxX, maxY;
		if (mPoints.size() == 0)
		{
			maxY = 1.0f;
			minY = 0.0f;
			minX = 0.0f;
			maxX = 1.0f;
		}
		else
		{
			minX = maxX = mPoints[0].x;
			minY = maxY = mPoints[0].y;
		}
		for (uint32_t i = 1; i < mPoints.size(); ++i)
		{
			maxX = std::max(maxX, mPoints[i].x);
			maxY = std::max(maxY, mPoints[i].y);
			minX = std::min(minX, mPoints[i].x);
			minY = std::min(minY, mPoints[i].y);
		}
		if (maxY == minY)
			maxY = maxY + 1.0f;
		if (maxX == minX)
			maxX = maxX + 1.0f;
		axes->SetStep(1, (maxY - minY) * 0.2f);
		axes->SetStep(0, (maxX - minX) * 0.2f);
		minY = minY > 0.0f ? 0.0f : minY * 1.1f;
		maxY = maxY > 0.0f ? maxY * 1.1f : maxY * 0.9f;
		axes->SetMinimum(0, minX);
		axes->SetMaximum(0, maxX);
		axes->SetMinimum(1, minY);
		axes->SetMaximum(1, maxY);
		for (uint32_t j = 0; j < mPoints.size(); j++)
			plot->AddPoint(mPoints[j].x, mPoints[j].y, -1, -1);
		plot->vfn_0x6c(0);
		plot->Release();
		axes->Release();
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
