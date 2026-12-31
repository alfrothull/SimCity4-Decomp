#ifndef SC4_CIGZWINBTN_H
#define SC4_CIGZWINBTN_H
// cIGZWinBtn (IID 0x00008810): 51 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 47 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZBuffer;
class cIGZFont;
class cIGZString;
class cIGZWin;
struct cRZColor;
struct cRZRect;

class cIGZWinBtn : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
	virtual bool GetBtnFlag(int32_t flag) const = 0;
	virtual bool SetBtnFlag(int32_t flag, bool value) = 0;
	virtual bool ToggleOn() = 0;
	virtual bool ToggleOff() = 0;
	virtual bool IsOn() const = 0;
	virtual bool SetChecked(bool unknown1) = 0;
	virtual bool IsChecked() const = 0;   // slot 10
	virtual int32_t GetStyle() = 0;
	virtual bool SetStyle(int32_t style, cIGZBuffer *imageBuffer, const cRZRect *imageArea) = 0;
	virtual bool SetButtonStyle(int32_t style) = 0;
	virtual int32_t GetImageW() const = 0;
	virtual int32_t GetImageH() const = 0;
	virtual bool GetImageArea(cRZRect &unknown1) const = 0;
	virtual bool SetBuffer(cIGZBuffer *unknown1) = 0;
	virtual bool GetBuffer(cIGZBuffer *&unknown1) const = 0;
	virtual bool SetFont(cIGZFont *font) = 0;
	virtual bool SetFontStyle(uint32_t style) = 0;   // slot 20
	virtual bool GetFontStyle(uint32_t &style) = 0;
	virtual bool SetFontColor(int32_t unknown1, uint32_t unknown2) = 0;   // slot 23
	virtual bool GetFontColor(int32_t unknown1, uint32_t &unknown2) const = 0;   // slot 25
	virtual bool SetFontColor(int32_t unknown1, cRZColor &unknown2) = 0;   // slot 22
	virtual bool GetFontColor(int32_t unknown1, cRZColor &unknown2) const = 0;   // slot 24
	virtual bool ClearFontColor(int32_t unknown1) = 0;
	virtual bool SetCaptionStyle(int32_t style) = 0;
	virtual bool GetCaptionStyle(int32_t &style) const = 0;
	virtual bool SetGutters(uint8_t unknown1, uint8_t unknown2) = 0;   // slot 30
	virtual bool GetGutters(int32_t &unknown1, int32_t &unknown2) const = 0;   // slot 32
	virtual bool SetGutters(uint8_t unknown1, uint8_t unknown2, uint8_t unknown3, uint8_t unknown4) = 0;   // slot 29
	virtual bool GetGutters(int32_t &unknown1, int32_t &unknown2, int32_t &unknown3, int32_t &unknown4) const = 0;   // slot 31
	virtual bool FitSizeToContent() = 0;
	virtual bool GetMinMaxInfo(cRZRect &info) const = 0;
	virtual bool SetTipText(const cIGZString &tipText) = 0;
	virtual bool GetTipText(cIGZString &tipText) const = 0;
	virtual bool ClearTipText() = 0;
	virtual bool SetTipPlacementType(int32_t unknown1) = 0;
	virtual bool GetTipPlacementType(int32_t &unknown1) const = 0;
	virtual bool SetTipPlacementOffsets(int32_t unknown1, int32_t unknown2) = 0;   // slot 40
	virtual bool GetTipPlacementOffsets(int32_t &unknown1, int32_t &unknown2) const = 0;
	virtual bool SetTipColor(int32_t unknown1, uint8_t unknown2, uint8_t unknown3, uint8_t unknown4) = 0;
	virtual bool GetTipColor(int32_t unknown1, uint8_t &unknown2, uint8_t &unknown3, uint8_t &unknown4) const = 0;
	virtual void Flash(uint32_t unknown1, uint32_t unknown2) = 0;
	virtual bool SetSoundID(int32_t type, uint32_t soundID) = 0;
	virtual uint32_t GetSoundID(int32_t type) const = 0;
	virtual void SetID(uint32_t unknown1) = 0;
	virtual uint32_t GetID() const = 0;
	virtual bool SetCaption(const cIGZString &caption) = 0;
	virtual cIGZString *GetCaption() = 0;   // slot 50
};

#endif
