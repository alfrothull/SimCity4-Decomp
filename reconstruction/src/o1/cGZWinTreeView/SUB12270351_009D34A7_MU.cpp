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
class cIGZWinFactoryF_009D34A7 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual cIGZWinScrollbar *CreateWin_009D34A7(uint32_t clsid, uint32_t flags, uint32_t a, uint32_t b, uint32_t c) = 0;   // slot 17
};
cIGZWinFactoryF_009D34A7 *RZGetWinFactoryF_009D34A7();   // 0x00913C72

bool F126TextCmp_009D34A7(cLIText *a, cLIText *b);   // 0x009D1708 (in f126_a.cpp)

#pragma code_seg(".text$009D34A7")
int32_t cGZWinF2::AddSlotObj(cIGZBuffer *obj, const cRZRect *r)
{
	if (obj)
	{
		obj->AddRef();
		cRecF2 rec;
		rec.obj = obj;
		rec.rect = *r;
		if (rec.rect.IsEmpty())
			rec.rect.Set(0, 0, obj->Width(), obj->Height());
		if ((uint32_t)rec.rect.Width() > int12C)
			int12C = rec.rect.Width();
		if ((uint32_t)rec.rect.Height() > int128)
			int128 = rec.rect.Height() + 2;
		recs.push_back(rec);
		return recs.size() - 1;
	}
	return -1;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
