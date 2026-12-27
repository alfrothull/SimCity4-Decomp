// flags: eh
// std::_Locale_impl::make_classic_locale: constructs the classic "C" locale and its facets for char and
// wchar_t in static storage. (STLport 4.5.3/4.6.0, src/locale_impl.cpp.)
#include <string>
#include <stl/_locale.h>
#include <stl/_ctype.h>
#include <stl/_codecvt.h>
#include <stl/_collate.h>
#include <stl/_numpunct.h>
#include <stl/_num_get.h>
#include <stl/_num_put.h>
#include <stl/_time_facets.h>
#include <stl/_monetary.h>
#include <stl/_messages_facets.h>
#include <stl/_istream.h>

// std::string whose constructor is the copy at 0x00408000. It needs a name of its own because the project
// already binds std::string's constructor to another copy, 0x00934104.
struct LibraryString : std::string
{
    LibraryString(const char* text, const std::allocator<char>& alloc = std::allocator<char>());
};

_STLP_BEGIN_NAMESPACE

// (the library's private class, src/locale_impl.h)
class _Locale_impl
{
public:
    _Locale_impl(const char* s);
    virtual ~_Locale_impl();
    virtual void incr();
    virtual void decr();

    static _Locale_impl* make_classic_locale();

    locale::facet** facets;
    size_t _M_size;
    LibraryString name;
};
inline _Locale_impl::_Locale_impl(const char* s) : name(s) {}

template <class T>
union FacetBuffer
{
    char bytes[sizeof(T)];
    double align;
};

// The storage of the classic locale and its facets.
extern FacetBuffer<_Locale_impl> g_classicLocale;
extern locale::facet* g_classicFacets[];
extern _Messages g_nullMessages;
extern FacetBuffer<ctype<char> > g_ctypeChar;
extern FacetBuffer<collate<char> > g_collateChar;
extern FacetBuffer<codecvt<char, char, mbstate_t> > g_codecvtChar;
extern FacetBuffer<numpunct<char> > g_numpunctChar;
extern FacetBuffer<num_get<char, istreambuf_iterator<char, char_traits<char> > > > g_numGetChar;
extern FacetBuffer<num_put<char, ostreambuf_iterator<char, char_traits<char> > > > g_numPutChar;
extern FacetBuffer<time_get<char, istreambuf_iterator<char, char_traits<char> > > > g_timeGetChar;
extern FacetBuffer<time_put<char, ostreambuf_iterator<char, char_traits<char> > > > g_timePutChar;
extern FacetBuffer<moneypunct<char, true> > g_moneypunctIntlChar;
extern FacetBuffer<moneypunct<char, false> > g_moneypunctChar;
extern FacetBuffer<money_get<char, istreambuf_iterator<char, char_traits<char> > > > g_moneyGetChar;
extern FacetBuffer<money_put<char, ostreambuf_iterator<char, char_traits<char> > > > g_moneyPutChar;
extern FacetBuffer<messages<char> > g_messagesChar;
extern FacetBuffer<ctype<wchar_t> > g_ctypeWchar;
extern FacetBuffer<collate<wchar_t> > g_collateWchar;
extern FacetBuffer<codecvt<wchar_t, char, mbstate_t> > g_codecvtWchar;
extern FacetBuffer<numpunct<wchar_t> > g_numpunctWchar;
extern FacetBuffer<num_get<wchar_t, istreambuf_iterator<wchar_t, char_traits<wchar_t> > > > g_numGetWchar;
extern FacetBuffer<num_put<wchar_t, ostreambuf_iterator<wchar_t, char_traits<wchar_t> > > > g_numPutWchar;
extern FacetBuffer<time_get<wchar_t, istreambuf_iterator<wchar_t, char_traits<wchar_t> > > > g_timeGetWchar;
extern FacetBuffer<time_put<wchar_t, ostreambuf_iterator<wchar_t, char_traits<wchar_t> > > > g_timePutWchar;
extern FacetBuffer<moneypunct<wchar_t, true> > g_moneypunctIntlWchar;
extern FacetBuffer<moneypunct<wchar_t, false> > g_moneypunctWchar;
extern FacetBuffer<money_get<wchar_t, istreambuf_iterator<wchar_t, char_traits<wchar_t> > > > g_moneyGetWchar;
extern FacetBuffer<money_put<wchar_t, ostreambuf_iterator<wchar_t, char_traits<wchar_t> > > > g_moneyPutWchar;
extern FacetBuffer<messages<wchar_t> > g_messagesWchar;

#pragma code_seg(".text$009E54C0")
_Locale_impl* _Locale_impl::make_classic_locale()
{
    _Locale_impl* classic = (_Locale_impl*)&g_classicLocale;

    new (classic) _Locale_impl("C");

    classic->facets = g_classicFacets;
    classic->_M_size = locale::id::_S_max;

    new (&g_ctypeChar) ctype<char>(0, false, 1);
    new (&g_collateChar) collate<char>(1);
    new (&g_codecvtChar) codecvt<char, char, mbstate_t>(1);
    new (&g_numpunctChar) numpunct<char>(1);
    new (&g_numGetChar) num_get<char, istreambuf_iterator<char, char_traits<char> > >(1);
    new (&g_numPutChar) num_put<char, ostreambuf_iterator<char, char_traits<char> > >(1);
    new (&g_timeGetChar) time_get<char, istreambuf_iterator<char, char_traits<char> > >(1);
    new (&g_timePutChar) time_put<char, ostreambuf_iterator<char, char_traits<char> > >(1);
    new (&g_moneypunctIntlChar) moneypunct<char, true>(1);
    new (&g_moneypunctChar) moneypunct<char, false>(1);
    new (&g_moneyGetChar) money_get<char, istreambuf_iterator<char, char_traits<char> > >(1);
    new (&g_moneyPutChar) money_put<char, ostreambuf_iterator<char, char_traits<char> > >(1);
    new (&g_messagesChar) messages<char>(&g_nullMessages);

    new (&g_ctypeWchar) ctype<wchar_t>(1);
    new (&g_collateWchar) collate<wchar_t>(1);
    new (&g_codecvtWchar) codecvt<wchar_t, char, mbstate_t>(1);
    new (&g_numpunctWchar) numpunct<wchar_t>(1);
    new (&g_numGetWchar) num_get<wchar_t, istreambuf_iterator<wchar_t, char_traits<wchar_t> > >(1);
    new (&g_numPutWchar) num_put<wchar_t, ostreambuf_iterator<wchar_t, char_traits<wchar_t> > >(1);
    new (&g_timeGetWchar) time_get<wchar_t, istreambuf_iterator<wchar_t, char_traits<wchar_t> > >(1);
    new (&g_timePutWchar) time_put<wchar_t, ostreambuf_iterator<wchar_t, char_traits<wchar_t> > >(1);
    new (&g_messagesWchar) messages<wchar_t>(&g_nullMessages);
    new (&g_moneypunctIntlWchar) moneypunct<wchar_t, true>(1);
    new (&g_moneypunctWchar) moneypunct<wchar_t, false>(1);
    new (&g_moneyGetWchar) money_get<wchar_t, istreambuf_iterator<wchar_t, char_traits<wchar_t> > >(1);
    new (&g_moneyPutWchar) money_put<wchar_t, ostreambuf_iterator<wchar_t, char_traits<wchar_t> > >(1);

    return classic;
}
#pragma code_seg()

_STLP_END_NAMESPACE
// submitted: alfrothull; model claude-opus-5-6
