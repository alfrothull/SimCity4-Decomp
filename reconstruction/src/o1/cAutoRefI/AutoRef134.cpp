// flags: o1
// Small framework pieces in 0x997392-0x99A579: cAutoRefI assignment and the
// priority multimap's node creator.
#include <windows.h>
#include <map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZSystemService.h"

template class std::multimap<int32_t, cRZAutoRefCount<cIGZSystemService> >;

class cISndTarget;
template <class T> struct cRefHand
{
	T *p;
	cRefHand &Assign(T *q);   // 0x005447B0
};
class cAutoRefI : public cRefHand<cISndTarget>
{
public:
	cAutoRefI &operator=(const cAutoRefI &o);
};

#pragma code_seg(".text$00997392")
cAutoRefI &cAutoRefI::operator=(const cAutoRefI &o)
{
	if (&o != this)
		Assign(o.p);
	return *this;
}
#pragma code_seg()
// @place 0099A579 ?_M_create_node@?$_Rb_tree@HU?$pair@$$CBHV?$cRZAutoRefCount@VcIGZSystemService@@@@@_STL@@U?$_Select1st@U?$pair@$$CBHV?$cRZAutoRefCount@VcIGZSystemService@@@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHV?$cRZAutoRefCount@VcIGZSystemService@@@@@_STL@@@2@@_STL@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBHV?$cRZAutoRefCount@VcIGZSystemService@@@@@_STL@@@2@ABU?$pair@$$CBHV?$cRZAutoRefCount@VcIGZSystemService@@@@@2@@Z
