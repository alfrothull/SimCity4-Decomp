// flags: eh
// std::time_get<char>::do_get_monthname: reads the name of a month, in full or abbreviated.
// (stl/_time_facets.c)
// The template is instantiated from the project's STLport headers, through a facet made in an
// implicit instantiation.
#include <string>
#include <stl/_locale.h>
#include <stl/_ctype.h>
#include <stl/_numpunct.h>
#include <stl/_istream.h>
#include <stl/_time_facets.h>

// @place 009E1450 ?do_get_monthname@?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z
template <class Facet>
void* MakeFacet() { return new Facet(""); }
template void* MakeFacet<std::time_get_byname<char, std::istreambuf_iterator<char, std::char_traits<char> > > >();
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E1450
// cleaner: the real STLport template from the project's headers instead of a hand-written stand-in
