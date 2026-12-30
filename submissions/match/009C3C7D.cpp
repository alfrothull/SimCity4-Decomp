// flags: o1
// cGZWinSlider (IID 0x21325207 = cIGZWinSlider) and cGZWinScrollbar (IID 0x61325A2D) on the shared window header;
// class text as in GZWinSlider2.cpp and GZWinScrollbar.cpp.
#include "cGZWin.h"

class cIGZSliderImage;

class cIGZWinSlider : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual int32_t GetValue() = 0;
	virtual bool SetValue(int32_t value) = 0;
	virtual void SetMinimumValue(int32_t value) = 0;
	virtual int32_t GetMinimumValue() = 0;
	virtual void SetMaximumValue(int32_t value) = 0;
	virtual int32_t GetMaximumValue() = 0;
	virtual void SetDirection(int32_t direction) = 0;
	virtual void GetDirection(int32_t *direction) = 0;
	virtual bool SetImage(cIGZSliderImage *image, const cRZRect *area) = 0;
	virtual bool GetImage(cIGZSliderImage **image, cRZRect *area) = 0;
};

class cGZWinSlider : public cGZWin, public cIGZWinSlider
{
public:
	cGZWinSlider();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual bool GZPaint();
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZWinSlider();
	virtual bool ConvertCursorPositionToPercentage(float *percentage, int32_t x, int32_t z);   // slot 151
	virtual void CalculateThumbPosition();                                                       // 152
	virtual void CalculateAllMetrics();                                                          // 153
	virtual int32_t GetThumbWidth();                                                             // 154
	virtual int32_t GetThumbHeight();                                                            // 155
	virtual bool SetPercentage(float percentage);                                                // 156
	virtual cIGZWin *AsIGZWin();
	virtual int32_t GetValue();
	virtual bool SetValue(int32_t value);
	virtual void SetMinimumValue(int32_t value);
	virtual int32_t GetMinimumValue();
	virtual void SetMaximumValue(int32_t value);
	virtual int32_t GetMaximumValue();
	virtual void SetDirection(int32_t direction);
	virtual void GetDirection(int32_t *direction);
	virtual bool SetImage(cIGZSliderImage *image, const cRZRect *area);
	virtual bool GetImage(cIGZSliderImage **image, cRZRect *area);
	bool PaintFlat();         // 0x009C3381
	bool PaintImage();        // 0x009C34A3

protected:
	int32_t direction;                         // +0xDC (1 horizontal, 2 vertical)
	int32_t minValue;                          // +0xE0
	int32_t maxValue;                          // +0xE4
	float percentage;                          // +0xE8
	int32_t thumbStart;                        // +0xEC
	int32_t thumbPos;                          // +0xF0
	int32_t thumbEnd;                          // +0xF4
	int32_t thumbExtent;                       // +0xF8
	int32_t thumbLeft, thumbTop, thumbRight, thumbBottom;   // +0xFC
	bool busy;                                 // +0x10C
	cIGZSliderImage *image;                    // +0x110
	cRZRect imageArea;                         // +0x114
};

class cSpinTimer
{
	uint32_t data[6];
};

class cIGZWinScrollbarX : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual cIGZWinSlider *AsIGZWinSlider() = 0;
	virtual bool SetValue(int32_t value) = 0;
	virtual int32_t GetValue() = 0;
	virtual bool SetMinMax(int32_t min, int32_t max) = 0;
	virtual bool GetMinMax(int32_t *min, int32_t *max) = 0;
	virtual bool SetOrientation(int32_t o) = 0;
	virtual int32_t GetOrientation() = 0;
	virtual bool SetPageSize(int32_t size) = 0;
	virtual uint32_t GetPageSize() = 0;
	virtual bool SetLineSize(int32_t size) = 0;
	virtual uint32_t GetLineSize() = 0;
	virtual void SetLineAndPageCount(uint32_t lines, uint32_t pages) = 0;
	virtual void GetLineAndPageCount(uint32_t *lines, uint32_t *pages) = 0;
	virtual bool SetImageX(cIGZSliderImage *image, const cRZRect *area) = 0;
	virtual bool GetImageX(cRZRect *area, cIGZSliderImage **image, int32_t *extra) = 0;
	virtual bool GetMinMaxInfo(cRZRect *rect) = 0;
};

class cGZWinScrollbar : public cGZWinSlider, public cIGZWinScrollbarX
{
public:
	cGZWinScrollbar();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool GZPaint();
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZWinScrollbar();
	virtual void CalculateAllMetrics();
	virtual void MoveLinePrevious();                                   // 157
	virtual void MoveLineNext();
	virtual void MovePagePrevious();
	virtual void MovePageNext();
	virtual bool DoCursorPositionHitTest(int32_t *part, int32_t x, int32_t z);   // 161
	virtual int32_t GetPrevNextButtonWidth();
	virtual int32_t GetPrevNextButtonHeight();
	virtual int32_t GetCurrentLine();
	virtual int32_t GetValueOfGivenLine(uint32_t line);
	virtual int32_t GetCurrentPage();
	virtual int32_t GetValueOfGivenPage(uint32_t page);
	virtual cIGZWin *AsIGZWin();
	virtual cIGZWinSlider *AsIGZWinSlider();
	virtual bool SetValue(int32_t value);
	virtual int32_t GetValue();
	virtual bool SetMinMax(int32_t min, int32_t max);
	virtual bool GetMinMax(int32_t *min, int32_t *max);
	virtual bool SetOrientation(int32_t o);
	virtual int32_t GetOrientation();
	virtual bool SetPageSize(int32_t size);
	virtual uint32_t GetPageSize();
	virtual bool SetLineSize(int32_t size);
	virtual uint32_t GetLineSize();
	virtual void SetLineAndPageCount(uint32_t lines, uint32_t pages);
	virtual void GetLineAndPageCount(uint32_t *lines, uint32_t *pages);
	virtual bool SetImage(cIGZSliderImage *image, const cRZRect *area);
	virtual bool SetImageX(cIGZSliderImage *image, const cRZRect *area);
	virtual bool GetImageX(cRZRect *area, cIGZSliderImage **image, int32_t *extra);
	virtual bool GetMinMaxInfo(cRZRect *rect);
	bool PaintImageSB();   // 0x009C40F4
	bool PaintFlatSB();    // 0x009C4342
protected:
	uint32_t lineCount;    // +0x128
	uint32_t pageCount;    // +0x12C
	cSpinTimer timer;      // +0x130
	int32_t hitPart;       // +0x148
	bool pressed;          // +0x14C
};

// The page the current value stands on: the value's share of the range, scaled to the last page.
#pragma code_seg(".text$009C3C7D")
int32_t cGZWinScrollbar::GetCurrentPage()
{
	int32_t range = maxValue - minValue;
	if (pageCount == 1)
		return 0;
	// codegen-only: the parentheses around the two casts; known only from the bytes
	return (int32_t)(((float)(GetValue() - minValue)) * (float)(pageCount - 1) / ((float)range));
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
