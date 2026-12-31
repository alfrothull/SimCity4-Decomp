// flags: o1
// A std::map from an id to a pointer: the instances the framework links.
#include <string>
#include <map>
#include "gzcom.h"

struct cMpValF126;
template class std::map<uint32_t, cMpValF126 *>;
// @place 009DBAF8 ?clear@?$_Rb_tree@IU?$pair@$$CBIPAUcMpValF126@@@_STL@@U?$_Select1st@U?$pair@$$CBIPAUcMpValF126@@@_STL@@@2@U?$less@I@2@V?$allocator@U?$pair@$$CBIPAUcMpValF126@@@_STL@@@2@@_STL@@QAEXXZ
// @place 009DBC16 ??1?$_Rb_tree@IU?$pair@$$CBIPAUcMpValF126@@@_STL@@U?$_Select1st@U?$pair@$$CBIPAUcMpValF126@@@_STL@@@2@U?$less@I@2@V?$allocator@U?$pair@$$CBIPAUcMpValF126@@@_STL@@@2@@_STL@@QAE@XZ
