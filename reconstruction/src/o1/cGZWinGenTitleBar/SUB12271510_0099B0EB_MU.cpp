// flags: o1
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cRZString.h"
#include "models/RZSysServPtr.h"
#include "cIGZFont.h"

template <int N> struct Idx_0099B0EB {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_0099B0EB<N>) = 0; };
template <> struct Fill<0> {};

// (the service 0x22C2EB1F: slot 0x8C looks up a localised string by id)
class cISvcB_0099B0EB : public Fill<0x1c / 4>
{
public:
	virtual void *m1c_0099B0EB(unsigned id) = 0;
	virtual void s20_0099B0EB(); virtual void s24_0099B0EB(); virtual void s28_0099B0EB(); virtual void s2c_0099B0EB(); virtual void s30_0099B0EB(); virtual void s34_0099B0EB();
	virtual void s38_0099B0EB(); virtual void s3c_0099B0EB(); virtual void s40_0099B0EB(); virtual void s44_0099B0EB(); virtual void s48_0099B0EB(); virtual void s4c_0099B0EB();
	virtual void s50_0099B0EB(); virtual void s54_0099B0EB(); virtual void s58_0099B0EB(); virtual void s5c_0099B0EB(); virtual void s60_0099B0EB(); virtual void s64_0099B0EB();
	virtual void s68_0099B0EB(); virtual void s6c_0099B0EB(); virtual void s70_0099B0EB(); virtual void s74_0099B0EB(); virtual void s78_0099B0EB(); virtual void s7c_0099B0EB();
	virtual void s80_0099B0EB(); virtual void s84_0099B0EB(); virtual void s88_0099B0EB();
	virtual cIGZString *GetString(unsigned id) = 0;   // +0x8C
};

class cGZWinGenTitleBar_0099B0EB : public Fill<0x124 / 4>
{
public:
	virtual const cIGZString &GetCaption() = 0;   // +0x124
	bool calc_display_caption();

	char pad_0x4[0xf8 - 4];
	cIGZFont *font;               // +0xF8
	int pad_0xfc;
	cRZAutoRefCount<cRZString> displayCaption;    // +0x100, released by the destructor (0x00999FB2)
	cRZRect captionArea;          // +0x104
};

#pragma code_seg(".text$0099B0EB")
bool cGZWinGenTitleBar_0099B0EB::calc_display_caption()
{
	displayCaption->Copy(GetCaption());
	if (!font)
	{
		displayCaption->erase(0, (uint32_t)-1);
		return false;
	}
	uint32_t length = displayCaption->size();
	if (length == 0 || length == 1)
		return true;
	int width = captionArea.right - captionArea.left;
	if (width <= 0)
	{
		displayCaption->erase(0, (uint32_t)-1);
		return true;
	}
	uint32_t fit = font->CalculateCharsToFitInWidth(const_cast<char *>(displayCaption->data()), length, width, 0);
	if (fit == 0)
	{
		displayCaption->erase(0, (uint32_t)-1);
		return true;
	}
	if (fit < length)
	{
		cRZSysServPtrGame<cISvcB_0099B0EB, 0x22C2EB1F, 0xC2C2EB0F> strings;
		cRZString dots_0099B0EB("...");
		const cIGZString *ellipsis = 0;
		if (strings)
			ellipsis = strings->GetString(0x5377be31);
		if (!ellipsis)
			ellipsis = &dots_0099B0EB;
		int ellipsisWidth = font->GetStringWidth(const_cast<char *>(ellipsis->Data()), ellipsis->Strlen());
		if (ellipsisWidth >= width)
		{
			displayCaption->erase(0, (uint32_t)-1);
			return true;
		}
		uint32_t keep = font->CalculateCharsToFitInWidth(const_cast<char *>(displayCaption->data()), length, width - ellipsisWidth, 0);
		displayCaption->erase(keep, (uint32_t)-1);
		displayCaption->RTrim();
		displayCaption->append(ellipsis->Data(), ellipsis->Strlen());
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
