#include <math.h>
#include "cS3DVector3.h"

struct Path_G53D_0053D280 { cS3DVector3 *b; cS3DVector3 *e; int pad; float len; };

#pragma code_seg(".text$0053D280")
void __cdecl F_53D280_0053D280(Path_G53D_0053D280 *p)
{
    float len = 0.0f;
    cS3DVector3 *c = p->b;
    cS3DVector3 *a = c++;
    while (c != p->e)
    {
        len += (*c - *a).Length();
        a = c++;
    }
    p->len = len;

}
#pragma code_seg()
