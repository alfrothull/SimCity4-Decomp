#include <vector>
#include <list>
#include "cRZTimer.h"
struct cSC4Automaton_00605CC0;
extern int DAT_00b43e64_00605CC0;
struct G78_00605CC0_00605CC0 {
	char pad_0xad[0x10];
	std::vector<cSC4Automaton_00605CC0 *> v;
	std::list<int> l;
	cRZTimer sub_00605CC0; char pad_after_sub_00605CC0[0x28 - 0x18];
	int f48, f4c, f50; char pad_0x54[0x68 - 0x54]; int f68, f6c, f70;
	G78_00605CC0_00605CC0();
};
#pragma code_seg(".text$00605CC0")
G78_00605CC0_00605CC0::G78_00605CC0_00605CC0() : sub_00605CC0(4)
{
	f48 = DAT_00b43e64_00605CC0;
	f4c = DAT_00b43e64_00605CC0;
	f50 = DAT_00b43e64_00605CC0;
	f68 = DAT_00b43e64_00605CC0;
	f6c = DAT_00b43e64_00605CC0;
	f70 = DAT_00b43e64_00605CC0;
}
#pragma code_seg()
