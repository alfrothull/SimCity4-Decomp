// flags: o1
#include <stl/_fstream.h>

_STLP_BEGIN_NAMESPACE
typedef basic_filebuf<char, char_traits<char> > CharFilebuf;

// STLport's basic_filebuf<char>::overflow (stl/_fstream.c): writes the buffered characters, followed by c,
// to the file through the code conversion facet. codecvt<char, char, mbstate_t>::out takes the state by
// value in STLport 4.5.3 and by reference in the project's 4.6.0 headers, so the copy is written out here.
#pragma code_seg(".text$0092C218")
template <>
CharFilebuf::int_type CharFilebuf::overflow(int_type c)
{
  // Switch to output mode, if necessary.
  if (!_M_in_output_mode)
    if (!_M_switch_to_output_mode())
      return traits_type::eof();

  char* begin = this->_M_int_buf;
  char* end   = this->pptr();
  this->setp(_M_int_buf, _M_int_buf_EOS - 1);

  // Put c at the end of the internal buffer.
  if (!traits_type::eq_int_type(c, traits_type::eof()))
    *end++ = c;

  // For variable-width encodings, output may take more than one pass.
  while (begin != end) {
    const char* next = begin;
    char* externalNext = _M_ext_buf;
    _State_type state = _M_state;
    codecvt_base::result status
      = _M_codecvt->out(state, begin, end, next,
                        _M_ext_buf, _M_ext_buf_EOS, externalNext);
    if (status == _Codecvt::noconv)
      return _M_write(begin, end - begin)
        ? traits_type::not_eof(c)
        : _M_output_error();

    // A constant-width encoding must convert everything to the expected size;
    // a variable-width one must consume at least one character.
    else if (status != _Codecvt::error &&
             ((next == end && (externalNext - _M_ext_buf ==
                               _M_width * (end - begin))) ||
              (!_M_constant_width && next != begin))) {
      ptrdiff_t count = externalNext - _M_ext_buf;
      if (_M_write(_M_ext_buf, count))
        begin += next - begin;
      else
        return _M_output_error();
    }
    else
      return _M_output_error();
  }

  return traits_type::not_eof(c);
}
#pragma code_seg()

_STLP_END_NAMESPACE
// submitted: alfrothull; model claude-opus-5-6
