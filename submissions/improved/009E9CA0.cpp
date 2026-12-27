// flags: eh
// std::basic_filebuf<wchar_t>::_M_unshift: writes the sequence that returns the encoding to its
// initial state. (stl/_fstream.c)
// The template is instantiated from the project's STLport headers, through a stream buffer made in an
// implicit instantiation.
#include <string>
#include <stl/_fstream.h>

// @place 009E9CA0 ?_M_unshift@?$basic_filebuf@GV?$char_traits@G@_STL@@@_STL@@AAE_NXZ
template <class StreamBuf>
void* MakeStreamBuf() { return new StreamBuf; }
template void* MakeStreamBuf<std::basic_filebuf<wchar_t, std::char_traits<wchar_t> > >();
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E9CA0
