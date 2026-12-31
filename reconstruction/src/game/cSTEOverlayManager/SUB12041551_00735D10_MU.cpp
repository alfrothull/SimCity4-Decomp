#include "cS3DVector3.h"

struct E48_00735D10 { int a; cS3DVector3 p, q, r; float b, c; };
#pragma code_seg(".text$00735D10")
E48_00735D10* copy48_00735D10(E48_00735D10* first, E48_00735D10* last, E48_00735D10* result)
{
    for (int n = last - first; n > 0; --n) { *result = *first; ++first; ++result; }
    return result;
}
#pragma code_seg()
// submitted: pilot2-e; model claude-opus-5-5
