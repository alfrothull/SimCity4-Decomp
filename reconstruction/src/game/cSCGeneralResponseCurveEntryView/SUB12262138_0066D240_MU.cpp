#include <math.h>
#include <vector>
#include <algorithm>
#define SC4_MODEL_RZSTRING_INLINE_CTOR
// codegen-only: string interfaces without a vtable store, the plain form (extra stores per string) was tested in this file
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"
#include "cRZVariant.h"
#include "cIGZFramework.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWin.h"
#include "cIGZWinBtn.h"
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
class cIGZWinGraphAxes_0066D240 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0066D240();
	virtual void vfn_0x10_0066D240();
	virtual void vfn_0x14_0066D240();
	virtual void vfn_0x18_0066D240();
	virtual void vfn_0x1c_0066D240();
	virtual void vfn_0x20_0066D240();
	virtual void AxesCall_0x24(uint32_t color);   // 0x24
	virtual void vfn_0x28_0066D240();
	virtual void vfn_0x2c_0066D240();
	virtual void vfn_0x30_0066D240();
	virtual void vfn_0x34_0066D240();
	virtual void vfn_0x38_0066D240();
	virtual void SetMinimum_0066D240(int axis, float value);   // 0x3c
	virtual void SetMaximum_0066D240(int axis, float value);   // 0x40
	virtual void vfn_0x44_0066D240();
	virtual void AxesCall_0x48(uint32_t color);   // 0x48
	virtual void SetAxisLabel(int axis, const cIGZString &label, int unused);   // 0x4c
	virtual void vfn_0x50_0066D240();
	virtual void AxesCall_0x54(int axis, void *font, uint32_t color);   // 0x54
	virtual void AxesCall_0x58(int axis, int value);   // 0x58
	virtual void AxesCall_0x5c(int axis, int value);   // 0x5c
	virtual void SetStep_0066D240(int axis, float value);   // 0x60
	virtual void vfn_0x64_0066D240();
	virtual void AxesCall_0x68(int axis, int value);   // 0x68
	virtual void vfn_0x6c_0066D240();
	virtual void vfn_0x70_0066D240();
	virtual void AxesCall_0x74(int axis, void *font, uint32_t color);   // 0x74
	virtual void AxesCall_0x78(int axis, int value);   // 0x78
	virtual void AxesCall_0x7c(uint32_t color);   // 0x7c
	virtual void vfn_0x80_0066D240();
	virtual void vfn_0x84_0066D240();
	virtual void vfn_0x88_0066D240();
	virtual void vfn_0x8c_0066D240();
	virtual void vfn_0x90_0066D240();
	virtual void vfn_0x94_0066D240();
	virtual void vfn_0x98_0066D240();
	virtual void AxesCall_0x9c(void *font, uint32_t flags);   // 0x9c
};
// the plotted points of the line graph window (iid 0x32CF2351)
class cIGZWinGraphPlot_0066D240 : public cIGZUnknown
{
public:
	virtual void PlotCall_0x0c(void *font, uint32_t flags);   // 0x0c
	virtual void vfn_0x10_0066D240();
	virtual void PlotCall_0x14(int value);   // 0x14
	virtual void vfn_0x18_0066D240(int value);   // 0x18
	virtual void vfn_0x1c_0066D240(int a, int b);   // 0x1c
	virtual void vfn_0x20_0066D240();
	virtual void vfn_0x24_0066D240(uint32_t color, int index);   // 0x24
	virtual void vfn_0x28_0066D240();
	virtual void vfn_0x2c_0066D240(int a, int b);   // 0x2c
	virtual void vfn_0x30_0066D240();
	virtual void vfn_0x34_0066D240();
	virtual void vfn_0x38_0066D240();
	virtual void AddPoint_0066D240(float x, float y, int a, int b);   // 0x3c
	virtual void vfn_0x40_0066D240();
	virtual void vfn_0x44_0066D240();
	virtual void vfn_0x48_0066D240();
	virtual void vfn_0x4c_0066D240();
	virtual void vfn_0x50_0066D240();
	virtual void vfn_0x54_0066D240();
	virtual void vfn_0x58_0066D240();
	virtual void vfn_0x5c_0066D240();
	virtual void vfn_0x60_0066D240();
	virtual void vfn_0x64_0066D240();
	virtual void vfn_0x68_0066D240();
	virtual void vfn_0x6c_0066D240(int value);   // 0x6c
};
class cISCPropertyEntryView_0066D240
{
public:
	virtual void vfn_0x00_0066D240();
	virtual void vfn_0x04_0066D240();
	virtual void vfn_0x08_0066D240();
	virtual void vfn_0x0c_0066D240();
	virtual void vfn_0x10_0066D240();
	virtual void vfn_0x14_0066D240();
	virtual void vfn_0x18_0066D240();
	virtual void GetValue(cRZVariant *value);   // 0x1c
};
struct cCurvePoint_0066D240 { float x, y; };

class cSCGeneralResponseCurveEntryView_0066D240 : public cGZWin, public cISCPropertyEntryView_0066D240
{
public:
	virtual bool Init();
	bool DoButtonPress_0066D240(int id);
	void SetCurrentPoint_0066D240(float x, float y);   // 0x0066C060
	void UpdateCurveDisplay_0066D240();                // 0x0066C180
private:
	cRZVariant mValue;                // +0xdc
	uint32_t mTextColor;              // +0xf0
	uint32_t field_0xf4;
	uint32_t field_0xf8;
	uint32_t mPropertyID;             // +0xfc
	uint32_t field_0x100;
	std::vector<cCurvePoint_0066D240> mPoints; // +0x104
};

cIGZFramework *RZGetFramework();   // 0x008793EC

class cGraphicSystemServicePtr_0066D240
{
public:
	cGraphicSystemServicePtr_0066D240() : service(0)
	{
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(0xc416025c, 0x73283c, (void **)&service);
	}
	~cGraphicSystemServicePtr_0066D240();   // 0x004495C0
	cIGZGraphicSystem *operator->() const { return service; }
private:
	cIGZGraphicSystem *service;
};
// (only the slot used here)
class cIGZFontService_0066D240 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0066D240();
	virtual void vfn_0x10_0066D240();
	virtual void *GetFont(uint32_t id);   // 0x14
};
cIGZFontService_0066D240 *RZGetFontService_0066D240();   // 0x00913C72

// the line graph window: a window with its axes and its plot, sizes from the
// member offsets and the allocation (0x254 bytes)
class cGraphAxes_0066D240 : public cIGZWinGraphAxes_0066D240
{
	uint8_t pad_0x04[0x154 - 4];
};
class cGraphPlot_0066D240 : public cIGZWinGraphPlot_0066D240
{
	uint8_t pad_0x04[0x28 - 4];
};
class cGZWinLineGraph_0066D240 : public cGZWin, public cGraphAxes_0066D240, public cGraphPlot_0066D240
{
public:
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Shutdown();
	virtual cIGZWinMgr *GetWindowManager();
	virtual bool SetWindowManager(cIGZWinMgr *winMgr);
	virtual cIGZKeyboard *GetKeyboard();
	virtual bool SetKeyboard(cIGZKeyboard *keyboard);
	virtual cIGZWin *GetMainWindow();
	virtual cIGZWin *GetParentWin();
	virtual bool SetParentWin(cIGZWin *win);
	virtual int32_t GetChildCount();
	virtual bool ChildAdd(cIGZWin *win);
	virtual bool ChildRemove(cIGZWin *win);
	virtual bool ChildDelete(cIGZWin *win);
	virtual bool ChildDeleteAbsolute(cIGZWin *win);
	virtual bool ChildDeleteAll();
	virtual bool ChildExists(uint32_t id);
	virtual bool ChildExists(cIGZWin *win);
	virtual bool IsWinInParentChain(cIGZWin *win);
	virtual bool IsWinInChildChain(cIGZWin *win);
	virtual bool PullToFront();
	virtual bool SendToBack();
	virtual bool ChildToFront(uint32_t id);
	virtual bool ChildToFront(cIGZWin *win);
	virtual bool ChildToBack(cIGZWin *win);
	virtual bool ChildStepFront(cIGZWin *win);
	virtual bool ChildStepBack(cIGZWin *win);
	virtual bool MoveRelativeTo(cIGZWin *win, bool above);
	virtual bool ChildMoveRelative(cIGZWin *win, cIGZWin *relativeTo, bool above);
	virtual bool EnumChildren(uint32_t iid, EnumChildrenCallback callback, void *context);
	virtual bool SortChildren(SortChildrenCallback compare, void *context, bool all);
	virtual cIGZWin *GetChildWindowFromID(uint32_t id);
	virtual cIGZWin *GetChildWindowFromIDRecursive(uint32_t id);
	virtual bool GetChildAs(uint32_t id, uint32_t iid, void **outPtr);
	virtual bool GetChildAsRecursive(uint32_t id, uint32_t iid, void **outPtr);
	virtual cIGZWin *GetWindowFromPoint(int32_t x, int32_t y);
	virtual cIGZWin *GetChildWindowFromPoint(int32_t x, int32_t y);
	virtual cIGZWin *GetChildWindowFromCursorPoint(int32_t x, int32_t y);
	virtual int32_t GetW() const;
	virtual int32_t GetH() const;
	virtual int32_t GetL() const;
	virtual int32_t GetT() const;
	virtual int32_t GetR() const;
	virtual int32_t GetB() const;
	virtual void GetArea(cRZRect &rect) const;
	virtual const cRZRect *GetArea() const;
	virtual void GetAreaAbsolute(cRZRect &rect) const;
	virtual const cRZRect *GetAreaAbsolute() const;
	virtual void SetW(int32_t width);
	virtual void SetH(int32_t height);
	virtual void SetSize(int32_t width, int32_t height);
	virtual void SetArea(const cRZRect &rect);
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual void GZWinMoveTo(int32_t x, int32_t y);
	virtual void GZWinOffset(int32_t dx, int32_t dy);
	virtual bool FitRectToWindow(cRZRect &rect, int32_t margin);
	virtual void ScreenToWindowCoordinates(int32_t &x, int32_t &y) const;
	virtual void WindowToScreenCoordinates(int32_t &x, int32_t &y) const;
	virtual bool WindowToWindowCoordinates(cIGZWin *other, int32_t &x, int32_t &y) const;
	virtual bool IsPointInWindowScreenCoordinates(int32_t x, int32_t y);
	virtual uint32_t GetID() const;
	virtual void SetID(uint32_t id);
	virtual uint32_t GetInstanceID() const;
	virtual bool SetInstanceID(uint32_t id);
	virtual bool GetFlag(uint32_t flag) const;
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual void ShowWindow();
	virtual void HideWindow();
	virtual bool IsVisible() const;
	virtual bool IsEnabled() const;
	virtual cIGZString *GetCaption() const;
	virtual cIGZString &SetCaption(const cIGZString &text);
	virtual cIGZWinKeyAccelerator *GetKeyboardAccelerator();
	virtual void SetKeyboardAccelerator(cIGZWinKeyAccelerator *accelerator);
	virtual bool AccelerateKeyboardMsg(const cGZMessage &msg);
	virtual uint32_t GetKeyEquivalent();
	virtual void SetKeyEquivalent(uint32_t value);
	virtual bool CheckKeyEquivalent(uint32_t key, uint32_t modifiers);
	virtual uint32_t MakeKeyEquivalent(uint32_t key, uint32_t modifiers);
	virtual cIGZWin *IsChildKeyEquivalent(uint32_t key, uint32_t modifiers);
	virtual bool ProcessCursorMessage(cGZMessage &msg);
	virtual void UpdateCursor();
	virtual void SetCursor(cIGZCursor *cursor, bool update);
	virtual void SetNotificationTarget(cIGZWin *target);
	virtual cIGZWin *GetNotificationTarget();
	virtual bool GZPaint();
	virtual bool Plot();
	virtual void CalcAbsoluteArea();
	virtual void InvalidateSelf();
	virtual void InvalidateSelfAndParents();
	virtual cIGZDrawContext *GetDrawContext();
	virtual cIGZBuffer *GetBufferToDrawTo();
	virtual void SetBufferToDrawTo();
	virtual void SetBufferToDrawToRecursive();
	virtual void SetAreaToDrawTo();
	virtual void SetAreaToDrawToRecursive();
	virtual const cRZRect *GetAreaToDrawTo();
	virtual bool PrivateBuffer(bool create);
	virtual cIGZBuffer *GetPrivateBuffer();
	virtual bool GetFillColor(cRZColor &color);
	virtual uint32_t GetFillColor();
	virtual void GetFillColor(uint8_t &red, uint8_t &green, uint8_t &blue);
	virtual bool SetFillColor(cRZColor color);
	virtual void SetFillColor(uint32_t nativeColor);
	virtual void SetFillColor(uint8_t red, uint8_t green, uint8_t blue);
	virtual uint32_t MakeFillColor(uint8_t red, uint8_t green, uint8_t blue);
	virtual void SetFadeEffectPeriod(int32_t a, int32_t b);
	virtual void GetFadeEffectPeriod(int32_t &a, int32_t &b);
	virtual void SetShadeColor(cRZColor color);
	virtual void GetShadeColor(cRZColor &color);
	virtual bool GetParam(uint32_t key, cIGZVariant **variant);
	virtual bool SetParam(uint32_t key, cIGZVariant *variant);
	virtual bool EnumParams(EnumParamsCallback callback, void *context);
	virtual bool AddMessageFilter(cIGZWinMessageFilter *filter);
	virtual bool RemoveMessageFilter(cIGZWinMessageFilter *filter);
	virtual void SetSizeFromPoint(const cRZPoint &size);
	virtual void CenterWindowInRect(const cRZRect &rect);
	virtual void CenterWindowInRect(const cRZRect *rect);
	virtual bool IsPointInWindowWindowCoordinates(int32_t x, int32_t y);
	virtual uint32_t IsPointInWindowParentCoordinates(int32_t x, int32_t y);
	virtual bool PlotComposite();
	virtual bool PlotPresent();
	virtual void SetFillColorRGB(uint32_t packed);
	virtual uint32_t GetFillColorRGB();
	virtual uint32_t ConvertPackedRGBToNative(uint32_t packed);
	virtual uint32_t ConvertNativeToPackedRGB(uint32_t color);
	virtual bool GZOnCharacter(uint8_t character);
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnSetFocus(cIGZWin *lostFocus);
	virtual bool GZOnKillFocus(cIGZWin *gainedFocus);
	virtual bool GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags);
	virtual bool GZOnMouseDownR(int32_t x, int32_t y, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t y, uint32_t flags);
	virtual bool GZOnMouseUpR(int32_t x, int32_t y, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t y, uint32_t flags);
	virtual bool GZOnMouseWheel(int32_t x, int32_t y, uint32_t flags, int32_t delta);
	virtual bool GZOnCaptureChanged(cIGZWin *oldCapture, cIGZWin *newCapture);
	virtual bool GZOnMouseEnter(cIGZWin *previous);
	virtual bool GZOnMouseExit(cIGZWin *next);
	virtual bool GZOnCommand(uint32_t command, uint32_t data);
	virtual bool SendMsg(cIGZWin *win, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3);
	virtual bool SendMsg(cIGZWin *win, const cGZMessage &msg);
	virtual bool PostMsg(cIGZWin *win, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3);
	virtual bool PostMsg(cIGZWin *win, const cGZMessage &msg);
	cGZWinLineGraph_0066D240();   // 0x009BA033
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

void CreateButton_0066D240(cIGZWinBtn **button, int x, int y, uint32_t id, const cIGZString &caption);          // 0x0066E9F0
void CreateText_0066D240(cIGZWinText **textWin, const cIGZString &caption, uint32_t color, void *font);         // 0x0066DDB0
void CreateLineInput_0066D240(int x, int y, cIGZWin *parent, uint32_t id, const cIGZString &text, uint32_t textColor);   // 0x0066DF60

#pragma code_seg(".text$0066D240")
bool cSCGeneralResponseCurveEntryView_0066D240::Init()
{
	if (IsInitialized())
		return true;
	SetFlag(0x800, false);
	SetFlag(0x10000, true);
	cGZWin::Init();

	cRZString unusedText;   // the binary allocates and frees it, nothing else
	cIGZVariant &value = mValue;   // its calls go through the vtable
	mPoints.resize(value.GetCount() >> 1);
	float minX, minY, maxX, maxY;   // computed, but not used further
	for (int i = 0, count = value.GetCount(); i < count; i += 2)
	{
		cCurvePoint_0066D240 &point = mPoints[i / 2];
		point.x = value.RefFloat32()[i];
		point.y = value.RefFloat32()[i + 1];
		if (i == 0)
		{
			minX = maxX = point.x;
			minY = maxY = point.y;
		}
		else
		{
			maxX = std::max(maxX, point.x);
			maxY = std::max(maxY, point.y);
			minX = std::min(minX, point.x);
			minY = std::min(minY, point.y);
		}
	}

	cIGZWinBtn *button;
	CreateButton_0066D240(&button, 0, 0, 0x26c10a3b, cRZString("Add/Update"));
	button->AsIGZWin()->GZWinMoveTo(5, 5);
	int x = button->AsIGZWin()->GetW() + 10;
	ChildAdd(button->AsIGZWin());
	button->Release();
	button = 0;
	CreateButton_0066D240(&button, 0, 0, 0x26c10a3c, cRZString("Delete"));
	button->AsIGZWin()->GZWinMoveTo(x, 5);
	ChildAdd(button->AsIGZWin());
	x = x + button->AsIGZWin()->GetW() + 5;
	button->Release();
	button = 0;
	CreateButton_0066D240(&button, 0, 0, 0x26c10a40, cRZString("Previous"));
	button->AsIGZWin()->GZWinMoveTo(x, 5);
	ChildAdd(button->AsIGZWin());
	x = x + button->AsIGZWin()->GetW() + 5;
	button->Release();
	button = 0;
	CreateButton_0066D240(&button, 0, 0, 0x26c10a41, cRZString("Next"));
	button->AsIGZWin()->GZWinMoveTo(x, 5);
	ChildAdd(button->AsIGZWin());
	int y = button->AsIGZWin()->GetH() + 10;
	button->Release();
	button = 0;

	uint32_t white;
	{
		cGraphicSystemServicePtr_0066D240 graphics;
		white = graphics->ConvertRGBValueToNative(0xff, 0xff, 0xff);
	}
	cIGZWinText *label;
	CreateText_0066D240(&label, cRZString("Input:"), white, 0);
	label->AsIGZWin()->GZWinMoveTo(5, y);
	x = label->AsIGZWin()->GetW() + 10;
	int labelHeight = label->AsIGZWin()->GetH();
	ChildAdd(label->AsIGZWin());
	label->Release();
	label = 0;
	CreateLineInput_0066D240(x, y, this, 0x26c10a3e, cRZString(), mTextColor);
	y = labelHeight + y + 5;
	CreateText_0066D240(&label, cRZString("Output:"), white, 0);
	label->AsIGZWin()->GZWinMoveTo(5, y);
	x = label->AsIGZWin()->GetW() + 10;
	ChildAdd(label->AsIGZWin());
	label->Release();
	label = 0;
	CreateLineInput_0066D240(x, y, this, 0x26c10a3f, cRZString(), mTextColor);
	y = labelHeight + y + 5;
	CreateText_0066D240(&label, cRZString(), mTextColor, 0);
	label->AsIGZWin()->SetID(0x26c10a3a);
	label->AsIGZWin()->GZWinMoveTo(5, y);
	label->AsIGZWin()->SetW(GetW() - 10);
	y = y + label->AsIGZWin()->GetH() + 5;
	ChildAdd(label->AsIGZWin());
	label->Release();
	label = 0;

	uint32_t black;
	{
		cGraphicSystemServicePtr_0066D240 graphics;
		black = graphics->ConvertRGBValueToNative(0, 0, 0);
	}
	void *font = RZGetFontService_0066D240()->GetFont(0x68963c4c);
	cGZWinLineGraph_0066D240 *graph = new cGZWinLineGraph_0066D240;
	graph->AddRef();
	graph->SetID(0x26c10a3d);
	graph->SetArea(5, y, GetW() - 5, GetH() - 5);
	graph->SetAxisLabel(0, cRZString("Input"), 0);
	graph->SetAxisLabel(1, cRZString("Output"), 0);
	graph->AxesCall_0x54(0, font, black);
	graph->AxesCall_0x58(1, 1);
	graph->AxesCall_0x5c(0, 1);
	graph->AxesCall_0x78(0, 1);
	graph->AxesCall_0x74(0, font, black);
	graph->AxesCall_0x74(1, font, black);
	graph->AxesCall_0x48(black);
	graph->AxesCall_0x24(black);
	graph->AxesCall_0x7c(black);
	graph->AxesCall_0x68(1, 0);
	graph->AxesCall_0x68(0, 0);
	graph->PlotCall_0x0c(font, 0x80000000);
	graph->AxesCall_0x9c(RZGetFontService_0066D240()->GetFont(0xc8963c5c), 0x80000000);
	graph->PlotCall_0x14(-1);
	ChildAdd(graph);
	graph->Release();
	UpdateCurveDisplay_0066D240();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
