#ifndef SC4_CIGZWINSCROLLBAR_H
#define SC4_CIGZWINSCROLLBAR_H
// cIGZWinScrollbar (IID 0x61325A2D): 20 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZBuffer;
class cIGZWin;
class cIGZWinSlider;
struct cRZRect;

class cIGZWinScrollbar : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
	virtual cIGZWinSlider *AsIGZWinSlider() = 0;
	virtual bool SetValue(int32_t value) = 0;
	virtual int32_t GetValue() const = 0;
	virtual bool SetMinMax(int32_t min, int32_t max) = 0;
	virtual bool GetMinMax(int32_t &min, int32_t &max) const = 0;
	virtual bool SetOrientation(int32_t value) = 0;
	virtual int32_t GetOrientation() const = 0;   // slot 10
	virtual bool SetPageSize(int32_t value) = 0;
	virtual int32_t GetPageSize() const = 0;
	virtual bool SetLineSize(int32_t value) = 0;
	virtual int32_t GetLineSize() const = 0;
	virtual void SetLineAndPageCount(uint32_t lineCount, uint32_t pageCount) = 0;
	virtual void GetLineAndPageCount(uint32_t &lineCount, uint32_t &pageCount) const = 0;
	virtual bool ImageSetup(const cRZRect &imageArea, cIGZBuffer *pImageBuffer, int32_t unknown1) = 0;
	virtual bool GetImage(cRZRect &imageArea, cIGZBuffer *&pImageBuffer, int32_t &unknown1) const = 0;
	virtual bool GetMinMaxInfo(cRZRect &rect) const = 0;
};

#endif
