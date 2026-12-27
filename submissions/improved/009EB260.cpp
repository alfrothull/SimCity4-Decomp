#include <stl/_config.h>
#include <stl/_streambuf.h>
#include <stl/_algobase.h>

_STLP_BEGIN_NAMESPACE

// streambuf.cpp: put n copies of c into the stream buffer; returns how many were accepted.
#pragma code_seg(".text$009EB260")
streamsize basic_streambuf<char, char_traits<char> >::_M_xsputnc(char c, streamsize n)
{
  streamsize result = 0;
  const int_type eof = traits_type::eof();

  if (n > 0) do {
    if (_FILE_O_avail(_M_put) > 0) {
      size_t chunk = (min) (__STATIC_CAST(size_t,_FILE_O_avail(_M_put)),
                         __STATIC_CAST(size_t,n - result));
      traits_type::assign(_FILE_O_next(_M_put), chunk, c);
      result += chunk;
      _FILE_O_bump(_M_put, (int)chunk);
    }
    else {
      if (this->overflow(traits_type::to_int_type(c)) == eof)
        break;
      ++result;
    }
  } while (result < n);
  return result;
}
#pragma code_seg()
_STLP_END_NAMESPACE
// @place 009EB260 ?_M_xsputnc@?$basic_streambuf@DV?$char_traits@D@_STL@@@_STL@@MAEHDH@Z
// submitted: alfrothull; model claude-opus-5-6
// improves: 009EB260
// cleaner: the real STLport source on the real classes instead of a hand-written stand-in
