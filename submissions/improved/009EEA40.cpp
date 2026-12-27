#include <stl/_config.h>
#include <stdio_streambuf>

// stdio_streambuf.cpp: write c to the C stream; eof() only flushes the pending output.
#pragma code_seg(".text$009EEA40")
namespace _SgI {
stdio_ostreambuf::int_type stdio_ostreambuf::overflow(int_type c)
{
  // Write the existing buffer, without writing any additional character.
  if (c == traits_type::eof()) {
    // Do we have a buffer to write?
    ptrdiff_t unwritten = this->pptr() - this->pbase();
    if (unwritten != 0) {
      _STLP_VENDOR_CSTD::fflush(_M_file);
      // Test if the write succeeded.
      if (this->pptr() - this->pbase() < unwritten)
        return traits_type::not_eof(c);
      else
        return traits_type::eof();
    }

    // We always succeed if we don't have to do anything.
    else
      return traits_type::not_eof(c);
  }

  // Write the character c, and whatever else might be in the buffer.
  else {
    int result = _STLP_VENDOR_CSTD::putc(c, _M_file);
    return result != EOF ? result : traits_type::eof();
  }
}
}
#pragma code_seg()
// @place 009EEA40 ?overflow@stdio_ostreambuf@_SgI@@MAEHH@Z
// submitted: alfrothull; model claude-opus-5-6
// improves: 009EEA40
// cleaner: the real STLport source on the real classes instead of a hand-written stand-in
