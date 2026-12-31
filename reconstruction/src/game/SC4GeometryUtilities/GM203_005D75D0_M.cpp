#include <math.h>
#pragma intrinsic(sqrt)
#include "cS3DVector3.h"
#pragma code_seg(".text$005D75D0")
float __cdecl G203F_005D75D0(const cS3DVector3* a, const cS3DVector3* b, const cS3DVector3* c) {
    cS3DVector3 u, w, r;
    u.x = a->x - b->x; u.y = a->y - b->y; u.z = a->z - b->z;
    w.x = c->x - b->x; w.y = c->y - b->y; w.z = c->z - b->z;
    r.x = w.z * u.y - w.y * u.z;
    r.y = w.x * u.z - w.z * u.x;
    r.z = w.y * u.x - w.x * u.y;
    return (float)sqrt(r.x*r.x + r.y*r.y + r.z*r.z);
}
#pragma code_seg()
