#ifndef SC4_CIGZWINCOMBO_H
#define SC4_CIGZWINCOMBO_H
// cIGZWinCombo (IID 0x412CE496): 42 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZBuffer;
class cIGZFont;
class cIGZString;
class cIGZWin;
class cIGZWinTextEdit;
struct cRZRect;

class cIGZWinCombo : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
	virtual cIGZWinTextEdit *GetLineInput() = 0;
	virtual cIGZWinTextEdit *GetTextEdit() = 0;
	virtual void SetFlag(int32_t) = 0;
	virtual void SetFlags(int32_t) = 0;
	virtual void ClearFlag(int32_t) = 0;
	virtual bool IsFlagSet(int32_t) = 0;
	virtual int32_t GetFlags() = 0;   // slot 10
	virtual void SetFont(cIGZFont *) = 0;
	virtual bool SetFontColor(int32_t, uint32_t) = 0;
	virtual uint32_t GetFontColor(int32_t) const = 0;   // slot 14
	virtual bool GetFontColor(int32_t, uint32_t &) const = 0;   // slot 13
	virtual void ClearFontColor(int32_t) = 0;
	virtual bool SetHighlightColor(uint32_t) = 0;
	virtual bool GetHighlightColor(uint32_t &) const = 0;
	virtual bool SetHighlightFillAlpha(float) = 0;
	virtual bool GetHighlightFillAlpha(float &) const = 0;
	virtual bool GetEditable() const = 0;   // slot 20
	virtual bool SetEditable(bool) = 0;
	virtual bool SetDropDownOutlineColor(uint32_t) = 0;
	virtual bool GetDropDownOutlineColor(uint32_t &) const = 0;
	virtual bool RemoveString(const cIGZString &) = 0;   // slot 25
	virtual bool RemoveString(int32_t) = 0;   // slot 24
	virtual void RemoveAllStrings() = 0;
	virtual bool InsertString(const cIGZString &, int32_t index) = 0;
	virtual bool SetSelection(int32_t index, bool sendChangedNotification) = 0;
	virtual int32_t GetSelection() const = 0;   // slot 30
	virtual bool GetSelection(int32_t &, cIGZString &) const = 0;   // slot 29
	virtual bool GetStringFromIndex(int32_t, cIGZString &) const = 0;
	virtual bool GetIndexFromString(int32_t &, const cIGZString &) const = 0;
	virtual bool SetComboDownArrow(cIGZBuffer *, const cRZRect *) = 0;
	virtual bool GetComboDownArrow(cIGZBuffer *&, cRZRect &) const = 0;
	virtual bool SetComboDownColor(uint32_t) = 0;
	virtual bool GetComboDownColor(uint32_t &) const = 0;
	virtual bool SetBtnGutter(int8_t) = 0;
	virtual bool GetBtnGutter(int8_t &) const = 0;
	virtual bool SetTextGutters(int8_t, int8_t) = 0;
	virtual bool GetTextGutters(int8_t &, int8_t &) const = 0;   // slot 40
	virtual bool GetMinMaxInfo(cRZRect &) = 0;
};

#endif
