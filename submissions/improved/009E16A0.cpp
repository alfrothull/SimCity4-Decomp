// flags: eh
// std::time_get<wchar_t>::do_get_weekday: reads the name of a day of the week, in full or abbreviated.
// (stl/_time_facets.c)
// The template is instantiated from the project's STLport headers, through a facet made in an
// implicit instantiation.
#include <string>
#include <stl/_locale.h>
#include <stl/_ctype.h>
#include <stl/_numpunct.h>
#include <stl/_istream.h>
#include <stl/_time_facets.h>

// @place 009E16A0 ?do_get_weekday@?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHPAUtm@@@Z
template <class Facet>
void* MakeFacet() { return new Facet(""); }
template void* MakeFacet<std::time_get_byname<wchar_t, std::istreambuf_iterator<wchar_t, std::char_traits<wchar_t> > > >();
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E16A0
// cleaner: the real STLport template from the project's headers instead of a hand-written stand-in
