// flags: eh
// std::__get_monetary_value for char: reads the digits of a monetary value with its thousands
// separators and fraction. (stl/_monetary.c)
// The template is instantiated from the project's STLport headers, through a facet made in an
// implicit instantiation.
#include <string>
#include <stl/_locale.h>
#include <stl/_ctype.h>
#include <stl/_numpunct.h>
#include <stl/_istream.h>
#include <stl/_num_put.h>
#include <stl/_monetary.h>

// @place 009E7540 ??$__get_monetary_value@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@V?$back_insert_iterator@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@2@D@_STL@@YA_NAAV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@0@V10@V?$back_insert_iterator@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@0@ABV?$ctype@D@0@DHDABV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@0@AA_N@Z
template <class Facet>
void* MakeFacet() { return new Facet(0); }
template void* MakeFacet<std::money_get<char, std::istreambuf_iterator<char, std::char_traits<char> > > >();
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E7540
