// flags: o1
// Tool tip text fitting (Mac symbol name cGZWinToolTip::CopyTipInfo): cuts a text to a width and ends it with
// the localised ellipsis.
#include "cRZString.h"
#include "cIGZFont.h"

// (the string class with the trim member the header does not list)
class cRZTrimString_009D9F56 : public cRZString
{
public:
	void RTrim();   // 0x0090E887
};
class cIGZStringTable_009D9F56 : public cIGZUnknown
{
public:
	virtual void vfn_0xc_009D9F56() = 0;
	virtual void vfn_0x10_009D9F56() = 0;
	virtual void vfn_0x14_009D9F56() = 0;
	virtual void vfn_0x18_009D9F56() = 0;
	virtual void vfn_0x1c_009D9F56() = 0;
	virtual void vfn_0x20_009D9F56() = 0;
	virtual void vfn_0x24_009D9F56() = 0;
	virtual void vfn_0x28_009D9F56() = 0;
	virtual void vfn_0x2c_009D9F56() = 0;
	virtual void vfn_0x30_009D9F56() = 0;
	virtual void vfn_0x34_009D9F56() = 0;
	virtual void vfn_0x38_009D9F56() = 0;
	virtual void vfn_0x3c_009D9F56() = 0;
	virtual void vfn_0x40_009D9F56() = 0;
	virtual void vfn_0x44_009D9F56() = 0;
	virtual void vfn_0x48_009D9F56() = 0;
	virtual void vfn_0x4c_009D9F56() = 0;
	virtual void vfn_0x50_009D9F56() = 0;
	virtual void vfn_0x54_009D9F56() = 0;
	virtual void vfn_0x58_009D9F56() = 0;
	virtual void vfn_0x5c_009D9F56() = 0;
	virtual void vfn_0x60_009D9F56() = 0;
	virtual void vfn_0x64_009D9F56() = 0;
	virtual void vfn_0x68_009D9F56() = 0;
	virtual void vfn_0x6c_009D9F56() = 0;
	virtual void vfn_0x70_009D9F56() = 0;
	virtual void vfn_0x74_009D9F56() = 0;
	virtual void vfn_0x78_009D9F56() = 0;
	virtual void vfn_0x7c_009D9F56() = 0;
	virtual void vfn_0x80_009D9F56() = 0;
	virtual void vfn_0x84_009D9F56() = 0;
	virtual void vfn_0x88_009D9F56() = 0;
	virtual cIGZString *GetString(uint32_t id) = 0;   // +0x8C
};
cIGZStringTable_009D9F56 *RZGetStringTable_009D9F56();   // 0x00913C72

#pragma code_seg(".text$009D9F56")
bool __cdecl NtfFit_009D9F56(cRZString *text, int32_t width, cIGZFont *font)
{
	int32_t count = font->CalculateCharsToFitInWidth(const_cast<char *>(text->c_str()), text->size(), width, 0);
	if (count == 0)
		return false;
	if (count == text->size())
		return false;
	cIGZStringTable_009D9F56 *table = RZGetStringTable_009D9F56();
	cRZString dots_009D9F56("...");
	const cIGZString *ellipsis = 0;
	if (table)
		ellipsis = table->GetString(0x5377BE31);
	if (!ellipsis)
		ellipsis = &dots_009D9F56;
	int32_t ellipsisWidth = font->GetStringWidth(const_cast<char *>(ellipsis->Data()), ellipsis->Strlen());
	if (ellipsisWidth >= width)
	{
		text->erase(0, cRZString::npos);
		return true;
	}
	count = font->CalculateCharsToFitInWidth(const_cast<char *>(text->c_str()), text->size(), width - ellipsisWidth, 0) - 1;
	text->erase(count, cRZString::npos);
	static_cast<cRZTrimString_009D9F56 *>(text)->RTrim();
	text->append(ellipsis->Data(), ellipsis->Strlen());
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// improves: 009D9F56
// submitted: noratheexplora; model Claude Opus 5.6
