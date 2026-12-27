// flags: eh
// std::basic_ios<wchar_t>::imbue: changes the locale of a stream and of its buffer and caches the
// facets the stream uses. (stl/_ios.c)
// The library's own objects keep STLport's stock allocator setting, not the one of the game's code
// (reconstruction/include/stl/_site_config.h).
#include <stl/_config.h>
#undef _STLP_USE_NEWALLOC
#include <string>
#include <stl/_locale.h>
#include <stl/_ctype.h>
#include <stl/_numpunct.h>
#include <stl/_istream.h>
#include <stl/_ostream.h>

// @place 009E8DA0 ?imbue@?$basic_ios@GV?$char_traits@G@_STL@@@_STL@@QAE?AVlocale@2@ABV32@@Z
template class std::basic_ios<wchar_t, std::char_traits<wchar_t> >;
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E8DA0
