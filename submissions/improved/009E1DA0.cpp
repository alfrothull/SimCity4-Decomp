// flags: eh
// std::__get_integer for char pointers and long double: reads the digits of a monetary value.
// (stl/_num_get.c)
// The template is instantiated from the project's STLport headers, through a facet made in an
// implicit instantiation.
#include <string>
#include <stl/_locale.h>
#include <stl/_ctype.h>
#include <stl/_numpunct.h>
#include <stl/_istream.h>
#include <stl/_num_put.h>
#include <stl/_monetary.h>

// @place 009E1DA0 ??$__get_integer@PADO@_STL@@YA_NAAPAD0HAAOH_NDABV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@0@ABU__false_type@0@@Z
template <class Facet>
void* MakeFacet() { return new Facet(0); }
template void* MakeFacet<std::money_get<char, std::istreambuf_iterator<char, std::char_traits<char> > > >();
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E1DA0
// cleaner: the real STLport template from the project's headers instead of a hand-written stand-in
