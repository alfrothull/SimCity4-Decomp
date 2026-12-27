// flags: eh
// STLport's _Filebuf_base::_M_open: opens a file by name with the Win32 API.
// (STLport 4.5.3, src/fstream.cpp, _STLP_USE_WIN32_IO branch; there each failure is a "return false".)
#include <stl/_fstream.h>
#include <windows.h>

namespace _SgI {
bool __is_regular_file(_STLP_fd fd);
}

_STLP_BEGIN_NAMESPACE

#pragma code_seg(".text$009E9100")
bool _Filebuf_base::_M_open(const char* name, ios_base::openmode openmode, long permission)
{
    _STLP_fd file_no;

    if (_M_is_open)
        return false;

    DWORD desired_access, share_mode, creation_disposition;
    bool do_truncate = false;

    switch (openmode & (~ios_base::ate & ~ios_base::binary)) {
    case ios_base::out:
    case ios_base::out | ios_base::trunc:
        desired_access = GENERIC_WRITE;
        share_mode = FILE_SHARE_READ | FILE_SHARE_WRITE;
        creation_disposition = OPEN_ALWAYS;
        do_truncate = true;
        break;
    case ios_base::out | ios_base::app:
        desired_access = GENERIC_WRITE;
        share_mode = FILE_SHARE_READ | FILE_SHARE_WRITE;
        creation_disposition = OPEN_ALWAYS;
        break;
    case ios_base::in:
        desired_access = GENERIC_READ;
        share_mode = FILE_SHARE_READ | FILE_SHARE_WRITE;
        creation_disposition = OPEN_EXISTING;
        permission = 0;     // irrelevant unless we're writing
        break;
    case ios_base::in | ios_base::out:
        desired_access = GENERIC_READ | GENERIC_WRITE;
        share_mode = FILE_SHARE_READ | FILE_SHARE_WRITE;
        creation_disposition = OPEN_EXISTING;
        break;
    case ios_base::in | ios_base::out | ios_base::trunc:
        desired_access = GENERIC_READ | GENERIC_WRITE;
        share_mode = FILE_SHARE_READ | FILE_SHARE_WRITE;
        creation_disposition = OPEN_ALWAYS;
        do_truncate = true;
        break;
    default:                // the C++ standard allows only the combinations above
        goto failed;
    }

    file_no = CreateFileA(name, desired_access, share_mode, 0, creation_disposition, permission, 0);
    if (file_no == INVALID_HANDLE_VALUE)
        goto failed;

    if ((do_truncate && SetEndOfFile(file_no) == 0) ||
        ((openmode & ios_base::ate) && SetFilePointer(file_no, 0, NULL, FILE_END) == -1)) {
        CloseHandle(file_no);
failed:
        return false;
    }

    _M_is_open = true;
    _M_file_id = file_no;
    _M_should_close = _M_is_open;
    _M_openmode = openmode;

    if (_M_is_open)
        _M_regular_file = _SgI::__is_regular_file(_M_file_id);

    return _M_is_open;
}
#pragma code_seg()

_STLP_END_NAMESPACE
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E9100
