// flags: o1
// cGZWinF2::UnlinkItem (class name from dec/f53_winf.cpp): stand-in with only
// the members this function touches.
#include <stddef.h>
#include <list>
#include "cGZWinF2.h"

typedef int int32_t;
typedef unsigned int uint32_t;

class cItemF2;

class IH11Pad57
{
public:
	virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3();
	virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7();
	virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11();
	virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15();
	virtual void p16(); virtual void p17(); virtual void p18(); virtual void p19();
	virtual void p20(); virtual void p21(); virtual void p22(); virtual void p23();
	virtual void p24(); virtual void p25(); virtual void p26(); virtual void p27();
	virtual void p28(); virtual void p29(); virtual void p30(); virtual void p31();
	virtual void p32(); virtual void p33(); virtual void p34(); virtual void p35();
	virtual void p36(); virtual void p37(); virtual void p38(); virtual void p39();
	virtual void p40(); virtual void p41(); virtual void p42(); virtual void p43();
	virtual void p44(); virtual void p45(); virtual void p46(); virtual void p47();
	virtual void p48(); virtual void p49(); virtual void p50(); virtual void p51();
	virtual void p52(); virtual void p53(); virtual void p54(); virtual void p55();
	virtual void p56();
	virtual void Call(int32_t id);   // slot 57
};

#pragma code_seg(".text$009D1735")
void cGZWinF2::UnlinkItem(cItemF2 *item)
{
	if (item)
	{
		if (item->kidCount != 0)
		{
			std::list<cItemF2 *> &kids = item->kids;
			std::list<cItemF2 *>::iterator it = kids.begin();
			if (it != kids.end())
			{
				do
				{
					UnlinkItem(*it);
					it = kids.erase(it);
					item->kidCount--;
				} while (it != kids.end());
			}
		}
		if (item->b46)
		{
			reinterpret_cast<IH11Pad57 *>(this)->Call(item->id);
		}
		if (!item->b45)
		{
			item->b4B = true;
		}
	}
}
#pragma code_seg()
