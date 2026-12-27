// flags: eh
// std::__write_integer_backward<long>: writes an integer backwards into a buffer in the base and sign
// format of the stream. (stl/_num_put.c)
// The template is instantiated from the project's STLport headers, through a facet made in an
// implicit instantiation.
#include <string>
#include <stl/_locale.h>
#include <stl/_ctype.h>
#include <stl/_numpunct.h>
#include <stl/_istream.h>
#include <stl/_num_put.h>

// @place 009E0750 ??$__write_integer_backward@J@_STL@@YAPADPADHJ@Z
template <class Facet>
void* MakeFacet() { return new Facet(0); }
template void* MakeFacet<std::num_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > > >();
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E0750
// cleaner: the real STLport template from the project's headers instead of a hand-written stand-in
