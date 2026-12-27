// flags: eh
// std::money_put<wchar_t>::do_put(..., const wstring&): writes a monetary value given as digits, in the
// format of the locale. (stl/_monetary.c)
// The template is instantiated from the project's STLport headers, through a facet made in an
// implicit instantiation.
// STLport turns partial specialization off by itself only for cl 13.00 and older; it is turned off by hand
// here because the original's copy loops go character by character.
#define _STLP_NO_CLASS_PARTIAL_SPECIALIZATION 1
#define _STLP_USE_OLD_HP_ITERATOR_QUERIES 1
// The library's own objects keep STLport's stock allocator setting, not the one of the game's code
// (reconstruction/include/stl/_site_config.h).
#include <stl/_config.h>
#undef _STLP_USE_NEWALLOC
#include <string>
#include <stl/_locale.h>
#include <stl/_ctype.h>
#include <stl/_numpunct.h>
#include <stl/_istream.h>
#include <stl/_num_put.h>
#include <stl/_monetary.h>

// @place 009E3B00 ?do_put@?$money_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MBE?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@_NAAVios_base@2@GABV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@@Z
template <class Facet>
void* MakeFacet() { return new Facet(0); }
template void* MakeFacet<std::money_put<wchar_t, std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > > >();
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E3B00
