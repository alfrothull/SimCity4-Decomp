// flags: eh
// STLport's __write_formatted_time: writes one strftime conversion of time_put (%a, %B, %d, %x, ...) for t to
// buf and returns the end of the text. modifier '#' selects the long date formats or drops the leading zero.
// (STLport 4.5.3, src/time_facets.cpp.)
#include <stl/_time_facets.h>
#include <stdio.h>

_STLP_BEGIN_NAMESPACE
char* _STLP_CALL __write_integer(char* buf, ios_base::fmtflags flags, long x);

#define __hour12(hour)  (((hour) % 12 == 0) ? (12) : (hour) % 12)

#pragma code_seg(".text$009ECAF0")
char * __write_formatted_time(char* buf, char format, char modifier,
                              const _Time_Info& table, const tm* t) {
  switch(format) {
    case 'a':
      buf = copy(table._M_dayname[t->tm_wday].begin(), table._M_dayname[t->tm_wday].end(), buf);
      break;

    case 'A':
      buf = copy(table._M_dayname[t->tm_wday+7].begin(), table._M_dayname[t->tm_wday+7].end(), buf);
      break;

    case 'b':
      buf = copy(table._M_monthname[t->tm_mon].begin(), table._M_monthname[t->tm_mon].end(), buf);
      break;

    case 'B':
      buf = copy(table._M_monthname[t->tm_mon+12].begin(), table._M_monthname[t->tm_mon+12].end(), buf);
      break;

    case 'c': {
      const char * cp = (modifier != '#') ? table._M_date_time_format.data(): table._M_long_date_time_format.data();
      const char* cp_end = (modifier != '#') ? cp + table._M_date_time_format.size(): cp + table._M_long_date_time_format.size();
      char mod = 0;
      while (cp != cp_end) {
        if (*cp == '%') {
          ++cp; if(*cp == '#') mod = *cp++; else mod = 0;
          buf = __write_formatted_time(buf, *cp++, mod, table, t);
        }
        else
          *buf++ = *cp++;
      }
      return buf;
    }

    case 'd': 
      sprintf(buf, (modifier != '#')?"%.2ld":"%ld", (long)t->tm_mday);
      return ((long)t->tm_mday < 10L && modifier == '#')?buf+1:buf + 2;

    case 'e':
      sprintf(buf, "%2ld", (long)t->tm_mday);
      return buf + 2;

    case 'H':
      sprintf(buf, (modifier != '#')?"%.2ld":"%ld", (long)t->tm_hour);
      return ((long)t->tm_hour < 10L && modifier == '#')?buf+1:buf + 2;

    case 'I':
      sprintf(buf, (modifier != '#')?"%.2ld":"%ld", (long)__hour12(t->tm_hour));
      return ((long)__hour12(t->tm_hour) < 10L && modifier == '#')?buf+1:buf + 2;

    case 'j':
      return __write_integer(buf, 0, (long)((long)t->tm_yday + 1));

    case 'm':
      sprintf(buf, (modifier != '#')?"%.2ld":"%ld", (long)t->tm_mon + 1);
      return ((long)(t->tm_mon + 1) < 10L && modifier == '#')?buf+1:buf + 2;

    case 'M':
      sprintf(buf, (modifier != '#')?"%.2ld":"%ld", (long)t->tm_min);
      return ((long)t->tm_min < 10L && modifier == '#')?buf+1:buf + 2;

    case 'p':
      buf = copy(table._M_am_pm[t->tm_hour/12].begin(), table._M_am_pm[t->tm_hour/12].end(), buf);
      break;

    case 'S': // pad with zeros
       sprintf(buf, (modifier != '#')?"%.2ld":"%ld", (long)t->tm_sec);
       return ((long)t->tm_sec < 10L && modifier == '#')?buf+1:buf + 2;

    case 'U':
      return __write_integer(buf, 0, 
                            long((t->tm_yday - t->tm_wday + 7) / 7));

    case 'w':
      return __write_integer(buf, 0, (long)t->tm_wday);

    case 'W':
      return __write_integer(buf, 0,
                             (long)(t->tm_wday == 0       ?
                              (t->tm_yday + 1) / 7 :
                              (t->tm_yday + 8 - t->tm_wday) / 7));

    case 'x': {
      const char * cp = (modifier != '#') ? table._M_date_format.data(): table._M_long_date_format.data();
      const char* cp_end = (modifier != '#') ? cp + table._M_date_format.size(): cp + table._M_long_date_format.size();
      char mod = 0;
      while (cp != cp_end) {
        if (*cp == '%') {
          ++cp; if(*cp == '#') mod = *cp++; else mod = 0;
          buf = __write_formatted_time(buf, *cp++, mod, table, t);
        }
        else
          *buf++ = *cp++;
      }
      return buf;
    }

    case 'X': {
      const char * cp = table._M_time_format.data();
      const char* cp_end = cp + table._M_time_format.size();
      char mod = 0;
      while (cp != cp_end) {
        if (*cp == '%') {
          ++cp; if(*cp == '#') mod = *cp++; else mod = 0;
          buf = __write_formatted_time(buf, *cp++, mod, table, t);
        }
        else
          *buf++ = *cp++;
      }
      return buf;
    }
    case 'y':
      return __write_integer(buf, 0, (long)((long)(t->tm_year + 1900) % 100));

    case 'Y':
      return __write_integer(buf, 0, (long)((long)t->tm_year + 1900));

    case '%':
      *buf++ = '%';
      return buf;

    default:
      break;
  }
  return buf;
}
#pragma code_seg()

_STLP_END_NAMESPACE
// submitted: alfrothull; model claude-opus-5-6
// improves: 009ECAF0
