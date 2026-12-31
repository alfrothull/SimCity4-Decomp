//@@block 005D7290
#include "cS3DVector2.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
#pragma code_seg(".text$005D7290")
float FUN_005d7290_005D7290(const cS3DVector2* p, const cS3DVector2* mn, const cS3DVector2* mx)
{
    float cx, cy;
    if (p->x < mn->x)
    {
        if (p->y < mn->y)
        {
            cx = mn->x;
            cy = mn->y;
            goto dist;
        }
        if (p->y > mx->y)
        {
            cx = mn->x;
            cy = mx->y;
            goto dist;
        }
        return mn->x - p->x;
    }
    if (p->x > mx->x)
    {
        if (p->y < mn->y)
        {
            cx = mx->x;
            cy = mn->y;
            goto dist;
        }
        if (p->y > mx->y)
        {
            cx = mx->x;
            cy = mx->y;
            dist:
            float dx = p->x - cx;
            float dy = p->y - cy;
            return (float)sqrt(dy * dy + dx * dx);
        }
        else
        {
            return p->x - mx->x;
        }
    }
    if (p->y < mn->y)
    {
        return mn->y - p->y;
    }
    if (p->y > mx->y)
    {
        return p->y - mx->y;
    }
    return 0.0f;
}
#pragma code_seg()
