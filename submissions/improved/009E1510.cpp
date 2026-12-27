// flags: eh
// std::time_put<char>::do_put: writes a date or time in the given strftime format. (stl/_time_facets.c)
// The template is instantiated from the project's STLport headers, through a facet made in an
// implicit instantiation.
#include <string>
#include <stl/_locale.h>
#include <stl/_ctype.h>
#include <stl/_numpunct.h>
#include <stl/_istream.h>
#include <stl/_time_facets.h>

// @place 009E1510 ?do_put@?$time_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MBE?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@AAVios_base@2@DPBUtm@@DD@Z
template <class Facet>
void* MakeFacet() { return new Facet(""); }
template void* MakeFacet<std::time_put_byname<char, std::ostreambuf_iterator<char, std::char_traits<char> > > >();
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E1510
// cleaner: the real STLport template from the project's headers instead of a hand-written stand-in
