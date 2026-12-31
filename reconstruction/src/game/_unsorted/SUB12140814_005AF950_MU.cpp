#include "cS3DVector3.h"

struct E_5AF950_005AF950 { int a; cS3DVector3 b, c; };
#pragma code_seg(".text$005AF950")
E_5AF950_005AF950 *__cdecl CopyBack_5AF950_005AF950(E_5AF950_005AF950 *first, E_5AF950_005AF950 *last, E_5AF950_005AF950 *result)
{
    for (int n = last - first; n > 0; --n)
        *--result = *--last;
    return result;
}
#pragma code_seg()
// submitted: noratheexplora
