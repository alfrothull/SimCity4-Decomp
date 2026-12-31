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
class cIGZWinFactoryF_009D3F7B : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual cIGZWinScrollbar *CreateWin_009D3F7B(uint32_t clsid, uint32_t flags, uint32_t a, uint32_t b, uint32_t c) = 0;   // slot 17
};
cIGZWinFactoryF_009D3F7B *RZGetWinFactoryF_009D3F7B();   // 0x00913C72

#pragma code_seg(".text$009D3F7B")
bool cGZWinF2::SetSlotObj(int32_t index, cIGZBuffer *obj, const cRZRect *rect)
{
	if (index >= 0 && index < 4)
	{
		if ((uint32_t)index >= recs.size())
			recs.resize(index + 1);
		if (obj)
			obj->AddRef();
		if (recs[index].obj)
			recs[index].obj->Release();
		recs[index].obj = obj;
		recs[index].rect = *rect;
		if (obj && recs[index].rect.IsEmpty())
		{
			recs[index].rect.Set(0, 0, obj->Width(), obj->Height());
		}
		if ((uint32_t)recs[index].rect.Width() > int12C)
			int12C = recs[index].rect.Width();
		if ((uint32_t)recs[index].rect.Height() > int128)
			int128 = recs[index].rect.Height() + 2;
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
