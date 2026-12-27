// flags: eh
// STLport's _Init_timeinfo(_Time_Info&): fills the name table of time_get/time_put with the "C" locale's
// day names, month names, AM/PM and formats. (STLport 4.5.3, src/time_facets.cpp.)
#include <stl/_time_facets.h>

// The default "C" names. They are string literals and constant tables in the library source; here the library's
// data object supplies them, and cl 13.10 would replace strlen of a visible literal by its value.
extern "C" const char DAT_00ae5568[14][14];   // default_dayname: "Sun" .. "Sat", "Sunday" .. "Saturday"
extern "C" const char DAT_00ae5630[24][24];   // default_monthname: "Jan" .. "Dec", "January" .. "December"
extern "C" const char DAT_00ae58b4[];         // "AM"
extern "C" const char DAT_00ae58b0[];         // "PM"
extern "C" const char DAT_00ae58a4[];         // "%H:%M:%S"
extern "C" const char DAT_00ae5898[];         // "%m/%d/%y"
extern "C" const char DAT_00ae5880[];         // "%a %b %e %H:%M:%S %Y"

_STLP_BEGIN_NAMESPACE

// Appends a C string to an (empty) string.
inline void copy_cstring(const char* s, string& v)
{
    copy(s, s + strlen(s), back_insert_iterator<string>(v));
}

#pragma code_seg(".text$009ED150")
void _STLP_CALL _Init_timeinfo(_Time_Info& table)
{
    int i;
    for (i = 0; i < 14; ++i)
        copy_cstring(DAT_00ae5568[i], table._M_dayname[i]);
    for (i = 0; i < 24; ++i)
        copy_cstring(DAT_00ae5630[i], table._M_monthname[i]);
    copy_cstring(DAT_00ae58b4, table._M_am_pm[0]);
    copy_cstring(DAT_00ae58b0, table._M_am_pm[1]);
    copy_cstring(DAT_00ae58a4, table._M_time_format);
    copy_cstring(DAT_00ae5898, table._M_date_format);
    copy_cstring(DAT_00ae5880, table._M_date_time_format);
}
#pragma code_seg()

_STLP_END_NAMESPACE
// submitted: alfrothull; model claude-opus-5-6
