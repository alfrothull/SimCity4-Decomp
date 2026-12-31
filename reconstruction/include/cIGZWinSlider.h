#ifndef SC4_CIGZWINSLIDER_H
#define SC4_CIGZWINSLIDER_H
// cIGZWinSlider (IID 0x21325207): 14 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZBuffer;
class cIGZWin;
struct cRZRect;

class cIGZWinSlider : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
	virtual int32_t GetValue() const = 0;
	virtual bool SetValue(int32_t value) = 0;
	virtual void SetMinimumValue(int32_t value) = 0;
	virtual int32_t GetMinimumValue() const = 0;
	virtual void SetMaximumValue(int32_t value) = 0;
	virtual int32_t GetMaximumValue() const = 0;
	virtual void SetDirection(int32_t direction) = 0;   // slot 10
	virtual void GetDirection(int32_t &direction) const = 0;
	virtual bool SetImage(cIGZBuffer *pImageBuffer, const cRZRect &imageArea) = 0;
	virtual bool GetImage(cIGZBuffer *&pImageBuffer, cRZRect &imageArea) = 0;
};

#endif
