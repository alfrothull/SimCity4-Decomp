#ifndef SC4_CIGZWINTEXT_H
#define SC4_CIGZWINTEXT_H
// cIGZWinText (IID 0x212CDC1F): 29 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 27, 28 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZFont;
class cIGZString;
class cIGZWin;
struct cRZColor;

class cIGZWinText : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
	virtual bool SetCaption(const cIGZString &caption) = 0;
	virtual bool FitWindowToText(bool unknown1, bool unknown2) = 0;
	virtual bool GetWinTextFlag(int32_t flag) = 0;
	virtual bool SetWinTextFlag(int32_t flag, bool value) = 0;
	virtual bool SetTextColor(uint32_t color) = 0;   // slot 10
	virtual bool GetTextColor(uint32_t &color) = 0;   // slot 13
	virtual bool ClearTextColor() = 0;   // slot 15
	virtual bool SetTextColor(uint32_t index, uint32_t color) = 0;   // slot 9
	virtual bool GetTextColor(uint32_t index, uint32_t &color) = 0;   // slot 12
	virtual bool SetTextColor(uint32_t index, cRZColor color) = 0;   // slot 8
	virtual bool GetTextColor(uint32_t index, cRZColor &color) = 0;   // slot 11
	virtual bool ClearTextColor(uint32_t index) = 0;   // slot 14
	virtual bool SetBackgroundOpaque(bool value) = 0;
	virtual bool IsBackgroundOpaque() = 0;
	virtual bool SetFont(cIGZFont *unknown1) = 0;
	virtual bool SetFontStyle(uint32_t style) = 0;
	virtual bool GetFontStyle(uint32_t &style) = 0;   // slot 20
	virtual bool SetAlignment(uint32_t alignment) = 0;
	virtual bool GetAlignment(uint32_t &alignment) = 0;
	virtual bool SetGutters(int8_t unknown1, int8_t unknown2) = 0;
	virtual bool GetGutters(int8_t &unknown1, int8_t &unknown2) = 0;
	virtual bool SetTextOffsets(int8_t unknown1, int8_t unknown2) = 0;
	virtual bool GetTextOffsets(int8_t &unknown1, int8_t &unknown2) = 0;
	virtual void SetOutlineUse(bool unknown1, uint32_t unknown2) = 0;
	virtual void GetOutlineUse(bool &unknown1, uint32_t &unknown2) = 0;
};

#endif
