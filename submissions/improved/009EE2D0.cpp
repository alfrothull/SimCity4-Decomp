// @place 009EE2D0 ?__format_nan_or_inf@_STL@@YAXPADNH@Z
// From STLport 4.5.3, src/num_put_float.cpp: writes "inf" or "nan" with its sign.
#include <string.h>
#include <float.h>
#include <stl/_ios_base.h>

_STLP_BEGIN_NAMESPACE

inline bool _Stl_is_inf(double x)        {
  int fclass = _fpclass(x);
  return fclass == _FPCLASS_NINF || fclass == _FPCLASS_PINF;
}
inline bool _Stl_is_neg_inf(double x)    { return _fpclass(x) == _FPCLASS_NINF; }
// (plain inline is not expanded here, the original has it expanded)
__forceinline bool _Stl_is_neg_nan(double x)    { return _isnan(x) && _copysign(1., x) < 0 ; }

void __format_nan_or_inf(char * buf, double x,
			 ios_base::fmtflags flags)
{
  static const char* inf[2] = { "inf", "Inf" };
  static const char* nan[2] = { "nan", "NaN" };
  const char** inf_or_nan = 0;
  if (_Stl_is_inf((double)x)) {            // Infinity
    inf_or_nan = inf;
    if (_Stl_is_neg_inf((double)x))
      *buf++ = '-';
    else if (flags & ios_base::showpos)
      *buf++ = '+';
  }
  else {                      // NaN
    inf_or_nan = nan;
    if (_Stl_is_neg_nan((double)x))
      *buf++ = '-';
    else if (flags & ios_base::showpos)
      *buf++ = '+';
  }
  strcpy(buf, flags & ios_base::uppercase ? inf_or_nan[1] : inf_or_nan[0]);
}

_STLP_END_NAMESPACE
// submitted: alfrothull; model claude-opus-5-6
// improves: 009EE2D0
