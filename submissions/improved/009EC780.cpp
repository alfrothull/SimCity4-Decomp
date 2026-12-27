#include <stl/_config.h>

_STLP_BEGIN_NAMESPACE
// src/num_get.cpp: checks the thousands grouping of a number that was read. [first1, last1) holds the sizes
// of its digit groups in reading order and is compared from its end with the numpunct grouping string
// [first2, last2), whose last value repeats; the leftmost group may be smaller.
#pragma code_seg(".text$009EC780")
bool  _STLP_CALL
__valid_grouping(const char * first1, const char * last1,
                 const char * first2, const char * last2)
{
  if (first1 == last1 || first2 == last2) return true;

  --last1; --last2;

  while (first1 != last1) {
    if (*last1 != *first2)
      return false;
    --last1;
    if (first2 != last2) ++first2;
  }

  return *last1 <= *first2;
}
#pragma code_seg()
_STLP_END_NAMESPACE
// @place 009EC780 ?__valid_grouping@_STL@@YA_NPBD000@Z
// submitted: alfrothull; model claude-opus-5-6
// improves: 009EC780
// cleaner: the real STLport source on the real classes instead of a hand-written stand-in
