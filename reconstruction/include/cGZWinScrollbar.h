#ifndef SC4_CGZWINSCROLLBAR_H
#define SC4_CGZWINSCROLLBAR_H
// cGZWinSlider, a slider with a thumb (cIGZWinSlider, interface id 0x21325207, at +0xD8), and cGZWinScrollbar over it. Names: symbols of the Mac build and the interface ids.
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZWinScrollbar.h"
#include "cIGZWinSlider.h"
#include "cRZTimer.h"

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
	virtual int32_t GetThumbWidth() const;                                                             // 154
	virtual int32_t GetThumbHeight() const;                                                            // 155
	virtual bool SetPercentage(float percentage);                                                // 156
	virtual cIGZWin *AsIGZWin();
	virtual int32_t GetValue() const;
	virtual bool SetValue(int32_t value);
	virtual void SetMinimumValue(int32_t value);
	virtual int32_t GetMinimumValue() const;
	virtual void SetMaximumValue(int32_t value);
	virtual int32_t GetMaximumValue() const;
	virtual void SetDirection(int32_t direction);
	virtual void GetDirection(int32_t &direction) const;
	virtual bool SetImage(cIGZBuffer *image, const cRZRect &area);
	virtual bool GetImage(cIGZBuffer *&image, cRZRect &area);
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
	cIGZBuffer *image;                    // +0x110
	cRZRect imageArea;                         // +0x114
};

class cGZWinScrollbar : public cGZWinSlider, public cIGZWinScrollbar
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
	virtual int32_t GetPrevNextButtonWidth() const;
	virtual int32_t GetPrevNextButtonHeight() const;
	virtual int32_t GetCurrentLine();
	virtual int32_t GetValueOfGivenLine(uint32_t line);
	virtual int32_t GetCurrentPage();
	virtual int32_t GetValueOfGivenPage(uint32_t page);
	virtual cIGZWin *AsIGZWin();
	virtual cIGZWinSlider *AsIGZWinSlider();
	virtual bool SetValue(int32_t value);
	virtual int32_t GetValue() const;
	virtual bool SetMinMax(int32_t min, int32_t max);
	virtual bool GetMinMax(int32_t &min, int32_t &max) const;
	virtual bool SetOrientation(int32_t o);
	virtual int32_t GetOrientation() const;
	virtual bool SetPageSize(int32_t size);
	virtual int32_t GetPageSize() const;
	virtual bool SetLineSize(int32_t size);
	virtual int32_t GetLineSize() const;
	virtual void SetLineAndPageCount(uint32_t lines, uint32_t pages);
	virtual void GetLineAndPageCount(uint32_t &lines, uint32_t &pages) const;
	virtual bool SetImage(cIGZBuffer *image, const cRZRect &area);
	virtual bool ImageSetup(const cRZRect &area, cIGZBuffer *image, int32_t extra);
	virtual bool GetImage(cRZRect &area, cIGZBuffer *&image, int32_t &extra) const;
	virtual bool GetMinMaxInfo(cRZRect &rect) const;
	bool PaintImageSB();   // 0x009C40F4
	bool PaintFlatSB();    // 0x009C4342
protected:
	uint32_t lineCount;    // +0x128
	uint32_t pageCount;    // +0x12C
	cRZTimer timer;      // +0x130
	int32_t hitPart;       // +0x148
	bool pressed;          // +0x14C
};

#endif
