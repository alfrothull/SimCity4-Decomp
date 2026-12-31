// flags: o1
// std::list<cRZString>: the instances the framework links.
#include <string>
#include <list>
#include "cRZString.h"

template class std::list<cRZString>;
// @place 009DBC43 ?insert@?$list@VcRZString@@V?$allocator@VcRZString@@@_STL@@@_STL@@QAE?AU?$_List_iterator@VcRZString@@U?$_Nonconst_traits@VcRZString@@@_STL@@@2@U32@ABVcRZString@@@Z
// @place 009DC0AB ?push_back@?$list@VcRZString@@V?$allocator@VcRZString@@@_STL@@@_STL@@QAEXABVcRZString@@@Z
// @place 009DBADD ??0?$_List_base@VcRZString@@V?$allocator@VcRZString@@@_STL@@@_STL@@QAE@ABV?$allocator@VcRZString@@@1@@Z
