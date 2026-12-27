// flags: eh
// std::__match for char streams: finds which of a list of names the input holds. (stl/_time_facets.c)
// The template is instantiated from the project's STLport headers, through a facet made in an
// implicit instantiation.
#include <string>
#include <stl/_locale.h>
#include <stl/_ctype.h>
#include <stl/_numpunct.h>
#include <stl/_istream.h>
#include <stl/_time_facets.h>

// @place 009E12F0 ??$__match@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PBV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@J@_STL@@YAPBV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@0@AAV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@0@0PBV10@1PAJ@Z
template <class Facet>
void* MakeFacet() { return new Facet(""); }
template void* MakeFacet<std::time_get_byname<char, std::istreambuf_iterator<char, std::char_traits<char> > > >();
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E12F0
// cleaner: the real STLport template from the project's headers instead of a hand-written stand-in
