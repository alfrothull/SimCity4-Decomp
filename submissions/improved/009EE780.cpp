// @place 009EE780 ?__write_float@_STL@@YAPADPADHHO@Z
// From STLport 4.5.3, src/num_put_float.cpp: converts a long double to text.
#include <stdlib.h>
#include <string.h>
#include <stl/_algobase.h>
#include <stl/_ios_base.h>

_STLP_BEGIN_NAMESPACE

enum { NDIG = 82 };  // size of the conversion buffer
#define MAXECVT 35
#define MAXFCVT 36

template <class max_double_type>
void __format_float(char* buf, const char* bp, int decpt, int sign, max_double_type x,
                    ios_base::fmtflags flags, int precision, bool islong);

inline char* _Stl_qecvtR(long double x, int n, int* pt, int* sign, char* buf) { return _ecvt((double)x, n, pt, sign); }
inline char* _Stl_qfcvtR(long double x, int n, int* pt, int* sign, char* buf) { return _fcvt((double)x, n, pt, sign); }

char* _STLP_CALL
__write_float(char* buf, ios_base::fmtflags flags, int precision, long double x)
{
  char cvtbuf[NDIG+2];
  char * bp;
  int decpt, sign;

  switch (flags & ios_base::floatfield) {
  case ios_base::fixed:
    bp = _Stl_qfcvtR(x, (min) (precision, MAXFCVT), &decpt, &sign, cvtbuf);
    break;
  default:
    // the library source has two calls here, the original code only one
    int ndigit;
    if ((flags & ios_base::floatfield) == ios_base::scientific)
      ndigit = (min) (precision + 1, MAXECVT);
    else
      ndigit = (min) (precision, MAXECVT);
    bp = _Stl_qecvtR(x, ndigit, &decpt, &sign, cvtbuf);
    break;
  }
  __format_float(buf, bp, decpt, sign, x, flags, precision, true);
  return buf + strlen(buf);
}

_STLP_END_NAMESPACE
// submitted: alfrothull; model claude-opus-5-6
// improves: 009EE780
