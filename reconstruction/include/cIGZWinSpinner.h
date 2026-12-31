#ifndef SC4_CIGZWINSPINNER_H
#define SC4_CIGZWINSPINNER_H
// cIGZWinSpinner (IID 0x612CE0C3): 35 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZBuffer;
class cIGZFont;
class cIGZWin;
struct cRZColor;
struct cRZRect;

class cIGZWinSpinner : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
	virtual bool SetSpinnerType(int32_t type) = 0;
	virtual bool GetSpinnerType(int32_t &type) const = 0;
	virtual bool SetSpinnerFlag(int32_t flags, bool enabled) = 0;
	virtual bool GetSpinnerFlag(int32_t flags) const = 0;
	virtual int32_t GetValue() = 0;
	virtual bool SetValue(int32_t value) = 0;
	virtual bool SetMinMax(int32_t min, int32_t max) = 0;   // slot 10
	virtual bool GetMinMax(int32_t &min, int32_t &max) = 0;
	virtual bool SetStepSize(int32_t value) = 0;
	virtual bool GetStepSize(int32_t &value) = 0;
	virtual bool SetImage(cIGZBuffer *imageBuffer, const cRZRect &imageArea) = 0;
	virtual bool SetButtonImage(cIGZBuffer *imageBuffer) = 0;
	virtual bool GetButtonImage(cIGZBuffer *&imageBuffer) = 0;
	virtual bool SetButtonImageArea(const cRZRect &imageArea) = 0;
	virtual bool GetButtonImageArea(cRZRect &imageArea) = 0;
	virtual bool SetFont(cIGZFont *font) = 0;
	virtual bool SetFontStyle(uint32_t style) = 0;   // slot 20
	virtual bool GetFontStyle(uint32_t &style) = 0;
	virtual bool SetFontColor(int32_t index, cRZColor color) = 0;   // slot 23
	virtual bool SetFontColor(int32_t index, uint32_t color) = 0;   // slot 22
	virtual bool GetFontColor(int32_t index, cRZColor &color) = 0;   // slot 25
	virtual bool GetFontColor(int32_t index, uint32_t &color) = 0;   // slot 24
	virtual bool ClearFontColor(int32_t index) = 0;
	virtual bool SetTextAlignment(int32_t value) = 0;
	virtual bool GetTextAlignment(int32_t &value) const = 0;
	virtual bool SetGutters(uint8_t unknown1, uint8_t unknown2) = 0;
	virtual bool GetGutters(uint8_t &unknown1, uint8_t &unknown2) const = 0;   // slot 30
	virtual bool SetOutlineColors(uint32_t outlineLeft, uint32_t outlineTop, uint32_t outlineRight, uint32_t outlineBottom) = 0;
	virtual bool GetOutlineColors(uint32_t &outlineLeft, uint32_t &outlineTop, uint32_t &outlineRight, uint32_t &outlineBottom) = 0;
	virtual bool SetOutlineColor(int32_t index, const cRZColor &color) = 0;
	virtual bool GetOutlineColor(int32_t index, cRZColor &color) = 0;
};

#endif
