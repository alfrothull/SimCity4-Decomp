#include <math.h>
#include "cS3DVector2.h"

inline bool G149Eq_007352D0_007352D0_007352D0(const cS3DVector2& a, const cS3DVector2& b)
{ return fabs(a.x - b.x) < 0.0001f && fabs(a.y - b.y) < 0.0001f; }
#pragma code_seg(".text$007352D0")
bool G149Ne_007352D0_007352D0_007352D0(const cS3DVector2& a, const cS3DVector2& b)
{
    return !G149Eq_007352D0_007352D0_007352D0(a, b);
}
#pragma code_seg()
