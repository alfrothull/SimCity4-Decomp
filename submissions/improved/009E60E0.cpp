// flags: eh
// time_get<char>::do_get_date of the STLport locale library: reads a date in the format of the locale.
// (STLport 4.5.3/4.6.0, stl/_time_facets.c. The iterators' equal() is not inlined in the original, so
// the class is declared here with an external one.)
struct tm;
struct IosBase;

namespace char_facet {

struct InputIterator            // istreambuf_iterator<char>
{
    void* buffer;
    int current;                // the character read ahead and its flags
    bool equal(const InputIterator& other) const;
};

struct TimeInfo                 // the names and formats of the locale
{
    char names[0x1ec];          // day and month names, am/pm and the time format: 41 strings of 12 bytes
    const char* dateFormat;     // the date format string: begin and end
    const char* dateFormatEnd;
};

const char* GetFormattedTime(InputIterator first, InputIterator last, const char* format,
                             const char* formatEnd, const TimeInfo& info, int& error, tm* time);

enum { goodbit = 0, eofbit = 2, failbit = 4 };

struct TimeGet
{
    virtual ~TimeGet();
    int baseData[2];
    TimeInfo info;

    InputIterator do_get_date(InputIterator first, InputIterator last, IosBase&, int& error, tm* time) const;
};

#pragma code_seg(".text$009E60E0")
InputIterator TimeGet::do_get_date(InputIterator first, InputIterator last, IosBase&, int& error,
                                   tm* time) const
{
    const char* format = info.dateFormat;
    const char* formatEnd = info.dateFormatEnd;
    const char* result = GetFormattedTime(first, last, format, formatEnd, info, error, time);

    error = goodbit;
    if (result != formatEnd) {
        error = failbit;
        if (first.equal(last))
            error |= eofbit;
    }
    return first;
}
#pragma code_seg()

}
// submitted: alfrothull; model claude-opus-5-6
// improves: 009E60E0
// cleaner: readable types and names instead of address-suffixed stand-ins
