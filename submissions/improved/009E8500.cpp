// flags: eh
// std::__get_monetary_value for wchar_t: reads the digits of a monetary value with its thousands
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

// @place 009E8500 ??$__get_monetary_value@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@V?$back_insert_iterator@V?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@@2@G@_STL@@YA_NAAV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@0@V10@V?$back_insert_iterator@V?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@@0@ABV?$ctype@G@0@GHGABV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@0@AA_N@Z
template <class Facet>
void* MakeFacet() { return new Facet(0); }
template void* MakeFacet<std::money_get<wchar_t, std::istreambuf_iterator<wchar_t, std::char_traits<wchar_t> > > >();
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E8500
