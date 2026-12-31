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

// ---- explicit instantiations of the containers cGZWinF2 uses; hints below
template class std::vector<cRecF2>;
template class std::vector<cItemF2 *>;
template class std::list<cItemF2 *>;
template class std::map<int32_t, cItemF2 *>;
template cItemF2 **std::find<cItemF2 **, cItemF2 *>(cItemF2 **, cItemF2 **, cItemF2 *const &);
// @place 009D0804 ??$uninitialized_fill_n@PAUcRecF2@@IU1@@_STL@@YAPAUcRecF2@@PAU1@IABU1@@Z
// @place 009D003A ??$__copy_backward@PAUcRecF2@@PAU1@H@_STL@@YAPAUcRecF2@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z
// @place 009D0008 ??$__copy@PAUcRecF2@@PAU1@H@_STL@@YAPAUcRecF2@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z
// @place 009D0008 ??$__copy@PBUcRecF2@@PAU1@H@_STL@@YAPAUcRecF2@@PBU1@0PAU1@ABUrandom_access_iterator_tag@0@PAH@Z
// @place 009D0804 ??$find@PAPAUcItemF2@@PAU1@@_STL@@YAPAPAUcItemF2@@PAPAU1@0ABQAU1@@Z
// @place 009D07E7 ??$__copy_backward_ptrs@PAUcRecF2@@PAU1@@_STL@@YAPAUcRecF2@@PAU1@00ABU__false_type@0@@Z
// @place 009D07CA ??$__copy_ptrs@PAUcRecF2@@PAU1@@_STL@@YAPAUcRecF2@@PAU1@00ABU__false_type@0@@Z
// @place 009D07CA ??$__copy_ptrs@PBUcRecF2@@PAU1@@_STL@@YAPAUcRecF2@@PBU1@0PAU1@ABU__false_type@0@@Z
// @place 009D1E59 ?_M_insert@?$_Rb_tree@HU?$pair@$$CBHPAUcItemF2@@@_STL@@U?$_Select1st@U?$pair@$$CBHPAUcItemF2@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHPAUcItemF2@@@_STL@@@2@@_STL@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBHPAUcItemF2@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHPAUcItemF2@@@_STL@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBHPAUcItemF2@@@2@0@Z
// @place 009D1F65 ?erase@?$vector@UcRecF2@@V?$allocator@UcRecF2@@@_STL@@@_STL@@QAEPAUcRecF2@@PAU3@0@Z
// @place 009D2992 ?_M_insert_overflow@?$vector@UcRecF2@@V?$allocator@UcRecF2@@@_STL@@@_STL@@IAEXPAUcRecF2@@ABU3@ABU__false_type@2@I_N@Z
// @place 009D2A50 ?_M_fill_insert@?$vector@UcRecF2@@V?$allocator@UcRecF2@@@_STL@@@_STL@@QAEXPAUcRecF2@@IABU3@@Z
