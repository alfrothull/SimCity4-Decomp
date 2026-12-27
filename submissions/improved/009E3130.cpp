// flags: eh
// std::num_get<char>::do_get(..., bool&): reads a bool as a number, or as the names true and false of
// the locale. (stl/_num_get.c)
// The template is instantiated from the project's STLport headers, through a facet made in an
// implicit instantiation.
// The library's own objects keep STLport's stock allocator setting, not the one of the game's code
// (reconstruction/include/stl/_site_config.h).
#include <stl/_config.h>
#undef _STLP_USE_NEWALLOC
#include <string>
#include <stl/_locale.h>
#include <stl/_ctype.h>
#include <stl/_numpunct.h>
#include <stl/_istream.h>
#include <stl/_num_get.h>

// @place 009E3130 ?do_get@?$num_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHAA_N@Z
template <class Facet>
void* MakeFacet() { return new Facet(0); }
template void* MakeFacet<std::num_get<char, std::istreambuf_iterator<char, std::char_traits<char> > > >();
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E3130
