// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include "cGZWinF2.h"

template class std::map<int32_t, cItemF2 *>;
template class std::list<int32_t>;
// @place 009DAD98 ?_M_erase@?$_Rb_tree@HU?$pair@$$CBHPAUcItemF2@@@_STL@@U?$_Select1st@U?$pair@$$CBHPAUcItemF2@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHPAUcItemF2@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBHPAUcItemF2@@@_STL@@@2@@Z
// @place 009D7B62 ?insert@?$list@HV?$allocator@H@_STL@@@_STL@@QAE?AU?$_List_iterator@HU?$_Nonconst_traits@H@_STL@@@2@U32@ABH@Z
// @place 009DADC5 ?clear@?$_Rb_tree@HU?$pair@$$CBHPAUcItemF2@@@_STL@@U?$_Select1st@U?$pair@$$CBHPAUcItemF2@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHPAUcItemF2@@@_STL@@@2@@_STL@@QAEXXZ
// @place 009D7BFF ?push_back@?$list@HV?$allocator@H@_STL@@@_STL@@QAEXABH@Z
