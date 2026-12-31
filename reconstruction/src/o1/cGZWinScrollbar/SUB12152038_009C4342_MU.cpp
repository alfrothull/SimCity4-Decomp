// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "cGZWinScrollbar.h"
#include "cIGZDrawContext.h"

#pragma warning(disable: 4716)

template <class T>
class cRZAutoRefCountA_009C4342 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C4342 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

extern const float gFloatMin_009C4342;

#pragma code_seg()

#pragma code_seg(".text$009C4342")
bool cGZWinScrollbar::PaintFlatSB()
{
	int32_t thumbWidth = GetThumbWidth();
	int32_t thumbHeight = GetThumbHeight();
	cRZRect r;
	if (direction == 1)
	{
		member6C->SetColor(GetFillColorRGB());
		r.Set(rect24.left, rect24.top, rect24.left + thumbWidth, rect24.top + thumbHeight);
		member6C->Fill(r);
		int32_t right = rect24.right - thumbWidth;
		member6C->SetColor(~GetFillColorRGB());
		r.Set(rect24.left + thumbWidth, rect24.top, right, rect24.top + thumbHeight);
		member6C->Fill(r);
		member6C->SetColor(GetFillColorRGB());
		r.Set(right, rect24.top, right + thumbWidth, rect24.top + thumbHeight);
		member6C->Fill(r);
	r.Set(thumbLeft + rect24.left, rect24.top, thumbLeft + rect24.left + thumbWidth, rect24.top + thumbHeight);
	member6C->Fill(r);
	}
	else
	{
		member6C->SetColor(GetFillColorRGB());
		r.Set(rect24.left, rect24.top, rect24.left + thumbWidth, rect24.top + thumbHeight);
		member6C->Fill(r);
		int32_t bottom = rect24.bottom - thumbHeight;
		member6C->SetColor(~GetFillColorRGB());
		r.Set(rect24.left, rect24.top + thumbHeight, rect24.left + thumbWidth, bottom);
		member6C->Fill(r);
		member6C->SetColor(GetFillColorRGB());
		r.Set(rect24.left, bottom, rect24.left + thumbWidth, bottom + thumbHeight);
		member6C->Fill(r);
	r.Set(rect24.left, thumbTop + rect24.top, rect24.left + thumbWidth, thumbTop + rect24.top + thumbHeight);
	member6C->Fill(r);
	}
	return true;
}

#pragma code_seg()
// submitted: noratheexplora
// improves: 009C4342
// needs-merge-with: src/o1/cGZWinScrollbar/GZWinScrollbar.cpp
// submitted: noratheexplora
