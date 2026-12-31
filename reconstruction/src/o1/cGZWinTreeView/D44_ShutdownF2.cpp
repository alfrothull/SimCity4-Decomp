// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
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
class cIGZWinFactoryF : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual cIGZWinScrollbar *CreateWin(uint32_t clsid, uint32_t flags, uint32_t a, uint32_t b, uint32_t c) = 0;   // slot 17
};
cIGZWinFactoryF *RZGetWinFactoryF();   // 0x00913C72

class RbHeadH5
{
public:
	void Clear9D16B0();   // 0x009D16B0
};
#pragma code_seg(".text$009D320F")
bool cGZWinF2::Shutdown()
{
	vec.clear();
	vecF8.clear();
	std::map<int32_t, cItemF2 *>::iterator it = items.begin();
	std::map<int32_t, cItemF2 *>::iterator mend = items.end();
	while (it != mend)
	{
		std::map<int32_t, cItemF2 *>::iterator cur = it;
		++it;
		cItemF2 *p = cur->second;
		if (p)
			delete p;
	}
	((RbHeadH5 *)&items)->Clear9D16B0();
	int32_t n = recs.size();
	for (int32_t i = 0; i < n; i++)
	{
		cRecF2 *r = &recs[i];
		if (r->obj)
			r->obj->Release();
	}
	recs.clear();
	if (defObj)
	{
		defObj->Release();
		defObj = 0;
	}
	if (surf)
	{
		surf->Release();
		surf = 0;
	}
	if (sbA)
	{
		sbA->Release();
		sbA = 0;
	}
	if (sbB)
	{
		sbB->Release();
		sbB = 0;
	}
	return cGZWin::Shutdown();
}

#pragma code_seg()
