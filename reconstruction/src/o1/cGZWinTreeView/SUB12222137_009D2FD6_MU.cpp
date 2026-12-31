// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include <math.h>
#include "cGZWinF2.h"

class cIGZWinSlider;

// (the service at 0x00913C72 under a name of its own: slot 17 creates a window by class id)
class cIGZWinFactoryF_009D2FD6 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual cIGZWinScrollbar *CreateWin_009D2FD6(uint32_t clsid, uint32_t flags, uint32_t a, uint32_t b, uint32_t c) = 0;   // slot 17
};
cIGZWinFactoryF_009D2FD6 *RZGetWinFactoryF_009D2FD6();   // 0x00913C72

bool F126TextCmp_009D2FD6(cLIText *a, cLIText *b);   // 0x009D1708 (in f126_a.cpp)

#pragma code_seg(".text$009D2FD6")
void cGZWinF2::LayoutItem(cItemF2 *item, uint32_t *count, int32_t depth, uint32_t *maxWidth)
{
	if (item)
	{
		if (!item->b45 || GetFlagF(2))
		{
			item->f7C = *count;
			item->b47 = true;
			vecF8.push_back(item);
		}
		uint32_t pad = 0;
		if (GetFlagF(4) && int12C > int130)
			pad = (int12C - int130) >> 1;
		uint32_t width = 0;
		if (item->b45)
		{
			if (!GetFlagF(2))
			{
				for (std::list<cItemF2 *>::iterator it = item->kids.begin(); it != item->kids.end(); ++it)
					LayoutItem(*it, count, depth, maxWidth);
				return;
			}
		}
		else
			width = (int130 + int134 + pad) * depth + int130 + int134 + pad;
		// (both arms are the same: the binary still makes the call and tests its result at 0x009D30B2)
		if (GetFlagF(4))
			width += int134 + int12C;
		else
			width += int134 + int12C;
		width += item->obj->MeasureText(&*item->text.begin(), item->text.size()) + 3;
		if (width > *maxWidth)
			*maxWidth = width;
		(*count)++;
		if (item->b44)
		{
			if (!item->b45)
				depth++;
			for (std::list<cItemF2 *>::iterator it = item->kids.begin(); it != item->kids.end(); ++it)
				LayoutItem(*it, count, depth, maxWidth);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
