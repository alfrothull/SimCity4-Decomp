#include "cS3DVector2.h"
#pragma code_seg(".text$007CC200")
cS3DVector2* __cdecl Copy_007CC200_007CC200(cS3DVector2* first, cS3DVector2* last, cS3DVector2* result)
{
    for (int n = last - first; n > 0; --n) {
        *result = *first;
        ++first; ++result;
    }
    return result;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
