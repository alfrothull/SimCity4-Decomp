// flags: eh
// std::basic_filebuf<wchar_t>::_M_underflow_aux: refills the empty get area from the file through the code
// conversion facet and returns the first character. (STLport stl/_fstream.c)

#include <stl/_fstream.h>      // not <fstream>: that adds a static initializer

extern "C" __declspec(dllimport) int __stdcall UnmapViewOfFile(const void* address);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

// Visible here, as in the library's own fstream.cpp, so that it is inlined into _M_input_error().
inline void std::_Filebuf_base::_M_unmap(void* base, std::streamoff)
{
    if (base != 0)
        UnmapViewOfFile(base);
    if (_M_view_id != 0)
        CloseHandle(_M_view_id);
    _M_view_id = 0;
}

#pragma code_seg(".text$009EAB50")
template <>
std::wint_t std::basic_filebuf<wchar_t, std::char_traits<wchar_t> >::_M_underflow_aux()
{
    // The state and position at the end of the buffer become those of its beginning.
    _M_state = _M_end_state;

    // Keep external characters that were not converted last time.
    if (_M_ext_buf_end > _M_ext_buf_converted)
        _M_ext_buf_end = std::__copy(_M_ext_buf_converted, _M_ext_buf_end, _M_ext_buf,
                                     std::random_access_iterator_tag(), (ptrdiff_t*)0);
    else
        _M_ext_buf_end = _M_ext_buf;

    for (;;) {
        ptrdiff_t count = _M_base._M_read(_M_ext_buf_end, _M_ext_buf_EOS - _M_ext_buf_end);
        if (count <= 0)
            return traits_type::eof();
        _M_ext_buf_end += count;

        const char* externalNext;
        wchar_t* internalNext;
        _Codecvt::result status = _M_codecvt->in(_M_end_state, _M_ext_buf, _M_ext_buf_end, externalNext,
                                                 _M_int_buf, _M_int_buf_EOS, internalNext);
        if (status == _Codecvt::noconv)
            return std::_Noconv_input<std::char_traits<wchar_t> >::_M_doit(this);
        else if (status == _Codecvt::error ||
                 (internalNext != _M_int_buf && externalNext == _M_ext_buf) ||
                 (_M_constant_width && (internalNext - _M_int_buf) * _M_width != (externalNext - _M_ext_buf)) ||
                 (internalNext == _M_int_buf && externalNext - _M_ext_buf >= _M_max_width))
            return _M_input_error();
        else if (internalNext != _M_int_buf) {
            _M_ext_buf_converted = _M_ext_buf + (externalNext - _M_ext_buf);
            this->setg(_M_int_buf, _M_int_buf, internalNext);
            return traits_type::to_int_type(*_M_int_buf);
        }
        // Not enough external characters for one internal character: read more.
    }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
