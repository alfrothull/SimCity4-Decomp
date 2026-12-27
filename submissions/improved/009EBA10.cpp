// flags: eh
// STLport's ios_base::_S_uninitialize: destroys the eight standard streams when the last ios_base::Init goes
// away. (STLport 4.5.3, src/iostream.cpp.)
#include <stl/_istream.h>
#include <stl/_construct.h>

_STLP_BEGIN_NAMESPACE

extern istream cin;
extern ostream cout;
extern ostream cerr;
extern ostream clog;
extern wistream wcin;
extern wostream wcout;
extern wostream wcerr;
extern wostream wclog;

#pragma code_seg(".text$009EBA10")
void _STLP_CALL ios_base::_S_uninitialize()
{
    // Note that destroying output streambufs flushes the buffers.
    istream* ptr_cin = &cin;
    ostream* ptr_cout = &cout;
    ostream* ptr_cerr = &cerr;
    ostream* ptr_clog = &clog;

    wistream* ptr_wcin = &wcin;
    wostream* ptr_wcout = &wcout;
    wostream* ptr_wcerr = &wcerr;
    wostream* ptr_wclog = &wclog;

    // we don't want any exceptions being thrown here
    ptr_cin->exceptions(0);
    ptr_cout->exceptions(0);
    ptr_cerr->exceptions(0);
    ptr_clog->exceptions(0);

    delete ptr_cin->rdbuf(0);
    delete ptr_cout->rdbuf(0);
    delete ptr_cerr->rdbuf(0);
    delete ptr_clog->rdbuf(0);

    _Destroy(ptr_cin);
    _Destroy(ptr_cout);
    _Destroy(ptr_cerr);
    _Destroy(ptr_clog);

    // we don't want any exceptions being thrown here
    ptr_wcin->exceptions(0);
    ptr_wcout->exceptions(0);
    ptr_wcerr->exceptions(0);
    ptr_wclog->exceptions(0);

    delete ptr_wcin->rdbuf(0);
    delete ptr_wcout->rdbuf(0);
    delete ptr_wcerr->rdbuf(0);
    delete ptr_wclog->rdbuf(0);

    _Destroy(ptr_wcin);
    _Destroy(ptr_wcout);
    _Destroy(ptr_wcerr);
    _Destroy(ptr_wclog);

    if (--_Loc_init::_S_count == 0)
        locale::_S_uninitialize();
}
#pragma code_seg()

_STLP_END_NAMESPACE
// submitted: alfrothull; model claude-opus-5-6
// improves: 009EBA10
