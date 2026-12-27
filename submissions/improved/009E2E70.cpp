// flags: eh
// std::__copy_digits for char: copies the digits of a number from a stream. (stl/_num_get.c)
// The template is instantiated from the project's STLport headers, through a facet made in an
// implicit instantiation.
#include <string>
#include <stl/_locale.h>
#include <stl/_ctype.h>
#include <stl/_numpunct.h>
#include <stl/_istream.h>
#include <stl/_num_get.h>

// @place 009E2E70 ??$__copy_digits@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@D@_STL@@YA_NAAV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@0@0AAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@0@PBD@Z
template <class Facet>
void* MakeFacet() { return new Facet(0); }
template void* MakeFacet<std::num_get<char, std::istreambuf_iterator<char, std::char_traits<char> > > >();
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E2E70
// cleaner: the real STLport template from the project's headers instead of a hand-written stand-in
