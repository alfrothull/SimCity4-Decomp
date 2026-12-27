// flags: eh
// std::money_put<char>::do_put(..., const string&): writes a monetary value given as digits, in the
// format of the locale. (stl/_monetary.c)
// The template is instantiated from the project's STLport headers, through a facet made in an
// implicit instantiation.
#include <string>
#include <stl/_locale.h>
#include <stl/_ctype.h>
#include <stl/_numpunct.h>
#include <stl/_istream.h>
#include <stl/_num_put.h>
#include <stl/_monetary.h>

// @place 009E1F20 ?do_put@?$money_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@_NAAVios_base@2@DABV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@@Z
template <class Facet>
void* MakeFacet() { return new Facet(0); }
template void* MakeFacet<std::money_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > > >();
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E1F20
