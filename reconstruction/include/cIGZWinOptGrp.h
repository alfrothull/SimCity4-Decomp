#ifndef SC4_CIGZWINOPTGRP_H
#define SC4_CIGZWINOPTGRP_H
// cIGZWinOptGrp (IID 0xA1336CC0): 30 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZBuffer;
class cIGZFont;
class cIGZString;
class cIGZWin;
class cIGZWinBtn;
struct cRZRect;

class cIGZWinOptGrp : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
	virtual bool GetOptGrpFlag(int32_t flags) const = 0;
	virtual bool SetOptGrpFlag(int32_t flags, bool enabled) = 0;
	virtual bool SetGutters(uint8_t unknown1, uint8_t unknown2) = 0;
	virtual bool GetGutters(int32_t &unknown1, int32_t &unknown2) const = 0;
	virtual bool SetLabelFont(cIGZFont *pFont) = 0;
	virtual bool SetBtnFont(cIGZFont *pFont) = 0;
	virtual bool SetFontColor(int32_t index, uint32_t color) = 0;   // slot 10
	virtual bool GetFontColor(int32_t index, uint32_t &color) const = 0;
	virtual bool ClearFontColor(int32_t index) = 0;
	virtual uint32_t GetValue() const = 0;
	virtual bool SetValue(uint32_t unknown1) = 0;
	virtual bool OptBtnAdd(uint32_t id, const cIGZString &caption, uint32_t unknown1, cIGZBuffer *imageBuffer, const cRZRect &imageArea) = 0;
	virtual bool OptBtnDelete(uint32_t id) = 0;
	virtual bool OptBtnMoveTo(uint32_t id, int32_t x, int32_t y) = 0;
	virtual bool OptBtnSize(uint32_t id, int32_t width, int32_t height) = 0;
	virtual bool GetOptBtn(uint32_t id, cIGZWinBtn **ppBtn) = 0;
	virtual bool SetBackBMP(cIGZBuffer *buffer) = 0;   // slot 20
	virtual bool SetOutlineColors(uint32_t unknown1, uint32_t unknown2, uint32_t unknown3, uint32_t unknown4) = 0;
	virtual bool GetOutlineColors(uint32_t &unknown1, uint32_t &unknown2, uint32_t &unknown3, uint32_t &unknown4) const = 0;
	virtual bool SetBtnCLSID(uint32_t clsid) = 0;
	virtual bool AutoSize() = 0;
	virtual bool LayoutW(int32_t unknown1) = 0;
	virtual bool LayoutH(int32_t unknown1) = 0;
	virtual bool GetMinMaxInfo(cRZRect &rect) = 0;
	virtual void SetAutoFillType(int32_t type, int32_t unknown2) = 0;
	virtual bool GetAutoFillType(int32_t &type, int32_t &unknown2) const = 0;
};

#endif
