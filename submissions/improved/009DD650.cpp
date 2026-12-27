// flags: eh
// STLport's std::string::_M_assign_dispatch<char*>: assigns the range [first, last): overwrites the existing
// characters, then erases the rest or appends what is left of the range. (STLport 4.5.3,
// stlport/stl/_string.h, instantiated by src/dll_main.cpp, which switches global optimization off.)
#include <string>

#pragma optimize("g", off)     // as in the library source
#pragma code_seg(".text$009DD650")
template std::string& std::string::_M_assign_dispatch<char*>(char*, char*, const std::__false_type&);
#pragma code_seg()
// @place 009DD650 ??$_M_assign_dispatch@PAD@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@AAEAAV01@PAD0ABU__false_type@1@@Z
// submitted: alfrothull; model claude-opus-5-6
// improves: 009DD650
