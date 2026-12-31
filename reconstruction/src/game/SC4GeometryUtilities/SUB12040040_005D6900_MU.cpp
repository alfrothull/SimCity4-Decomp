//@@block 005D6900
#include "cS3DVector3.h"
#pragma code_seg(".text$005D6900")
void FUN_005d6900_005D6900(cS3DVector3 *pts, int n, cS3DVector3 *mn, cS3DVector3 *mx)
{
    mn->x = pts[0].x; mn->y = pts[0].y; mn->z = pts[0].z;
    mx->x = pts[0].x; mx->y = pts[0].y; mx->z = pts[0].z;
    for (int i = 1; i < n; i++)
    {
        if (mn->x > pts[i].x) mn->x = pts[i].x;
        if (mn->y > pts[i].y) mn->y = pts[i].y;
        if (mn->z > pts[i].z) mn->z = pts[i].z;
        if (mx->x < pts[i].x) mx->x = pts[i].x;
        if (mx->y < pts[i].y) mx->y = pts[i].y;
        if (mx->z < pts[i].z) mx->z = pts[i].z;
    }
}
// submitted: wave22-b; model claude-opus-5-5
// fixes-bug: best draft's remainder loop aliases min to max (param_3 = param_4) and computes the start index from the decremented counter
