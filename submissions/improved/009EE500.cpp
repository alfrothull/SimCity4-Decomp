// @place 009EE500 ??$__format_float@N@_STL@@YAXPADPBDHHNHH_N@Z
// From STLport 4.5.3, src/num_put_float.cpp: formats converted digits as fixed, scientific or general.
#include <string.h>
#include <float.h>
#include <stl/_ios_base.h>

_STLP_BEGIN_NAMESPACE

inline bool _Stl_is_nan_or_inf(double x) { return !_finite(x); }

void __format_nan_or_inf(char* buf, double x, ios_base::fmtflags flags);
void __format_float_scientific(char* buf, const char* bp, int decpt, int sign, bool is_zero,
                               ios_base::fmtflags flags, int precision, bool islong);
void __format_float_fixed(char* buf, const char* bp, int decpt, int sign, bool,
                          ios_base::fmtflags flags, int precision, bool islong);

template <class max_double_type>
void __format_float(char * buf, const char * bp,
                    int decpt, int sign, max_double_type x,
                    ios_base::fmtflags flags,
                    int precision, bool islong)
{
  // Output of infinities and NANs does not depend on the format flags
  if (_Stl_is_nan_or_inf((double)x)) {       // Infinity or NaN
    __format_nan_or_inf(buf, x, flags);
  }
  else {                        // representable number
    switch (flags & ios_base::floatfield) {
    case ios_base::scientific:
      __format_float_scientific(buf, bp, decpt, sign, x == 0.0, flags,
                                precision, islong);
      break;

    case ios_base::fixed:
      __format_float_fixed(buf, bp, decpt, sign, true, flags,
                           precision, islong);
      break;

    default: // g format
      // establish default precision
      if (flags & ios_base::showpoint || precision > 0) {
        if (precision == 0) precision = 1;
      }
      else
        precision = 6;

      // reset exponent if value is zero
      if (x == 0)
        decpt = 1;

      int kk = precision;
      if (!(flags & ios_base::showpoint)) {
        size_t n = strlen(bp);
        if (n < kk)
          kk = (int)n;
        while (kk >= 1 && bp[kk-1] == '0')
          --kk;
      }

      if (decpt < -3 || decpt > precision) {
        precision = kk - 1;
        __format_float_scientific(buf, bp, decpt, sign, x == 0,
                                  flags, precision, islong);
      }
      else {
        precision = kk - decpt;
        __format_float_fixed(buf, bp, decpt, sign, true,
                             flags, precision, islong);
      }
      break;
    } /* switch */
  } /* else */
}

template void __format_float(char*, const char*, int, int, double, ios_base::fmtflags, int, bool);

_STLP_END_NAMESPACE
// submitted: alfrothull; model claude-opus-5-6
// improves: 009EE500
