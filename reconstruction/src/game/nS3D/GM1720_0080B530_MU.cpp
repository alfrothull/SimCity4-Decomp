#include <math.h>
#pragma intrinsic(sqrt, fabs)
#include "cS3DMatrix3.h"

extern const float DAT_00b0ec64_0080B530;
inline float Length(const cS3DVector3 &v) { return (float)sqrt(v.y * v.y + (v.x * v.x + v.z * v.z)); }
inline void Normalize(cS3DVector3 &v) { float inv = DAT_00b0ec64_0080B530 / Length(v); v.x *= inv; v.y *= inv; v.z *= inv; }
#pragma code_seg(".text$0080B530")
void AlignYToDir_0080B530(const cS3DVector3* d, cS3DMatrix3* m)
{
    m->SetColumn(1, *d);
    if (fabs(d->x) > fabs(d->z))
    {
        cS3DVector3 a;
        a.x = d->y;
        a.y = -d->x;
        a.z = 0.0f;
        Normalize(a);
        cS3DVector3 c = a.Cross(*d);
        m->SetColumn(2, c);
        m->SetColumn(0, a);
    }
    else
    {
        cS3DVector3 n(0.0f, d->z, -d->y);
        cS3DVector3 a(-n.x, -n.y, -n.z);
        Normalize(a);
        cS3DVector3 c = d->Cross(a);
        m->SetColumn(0, c);
        m->SetColumn(2, a);
    }
}
#pragma code_seg()
