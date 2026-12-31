//@@block 007FBF30
#include "cS3DVector3.h"

struct Mx_007FBF30_007FBF30 {
    float pad[14];
    float m[9];
    cS3DVector3 t;
    float s;
    void Xf(cS3DVector3 *p);
};
#pragma code_seg(".text$007FBF30")
void Mx_007FBF30_007FBF30::Xf(cS3DVector3 *p)
{
    float x = p->x, y = p->y, z = p->z;
    cS3DVector3 r;
    r.x = z * m[2] + y * m[1] + x * m[0];
    r.y = z * m[5] + y * m[4] + x * m[3];
    r.z = z * m[8] + y * m[7] + x * m[6];
    cS3DVector3 q = r * s;
    q += t;
    p->x = q.x;
    p->y = q.y;
    p->z = q.z;
}
#pragma code_seg()


