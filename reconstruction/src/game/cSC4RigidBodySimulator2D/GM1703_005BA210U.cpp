#include "cS3DVector2.h"

inline cS3DVector2 Perp(const cS3DVector2 &v) { return cS3DVector2(-v.y, v.x); }
struct Body_005BA210 { cS3DVector2 pos; cS3DVector2 mom; float f10[3]; float L; float f20[3]; float mass; float f30[14]; float I; };
#pragma code_seg(".text$005BA210")
void FUN_005ba210_005BA210(cS3DVector2 *o, Body_005BA210 *a, Body_005BA210 *b, cS3DVector2 *p)
{
    cS3DVector2 ra = *p - a->pos;
    cS3DVector2 rb = *p - b->pos;
    cS3DVector2 va = a->mom * (1.0f / a->mass) + Perp(ra) * ((1.0f / a->I) * a->L);
    cS3DVector2 vb = b->mom * (1.0f / b->mass) + Perp(rb) * ((1.0f / b->I) * b->L);
    *o = vb - va;
}
#pragma code_seg()
