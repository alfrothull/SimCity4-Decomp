#include <math.h>
#pragma intrinsic(sin, cos, sqrt, fabs)
#include "cS3DVector3.h"

extern float DAT_00b098f4_004FF840;
inline float LengthSq(const cS3DVector3 &v) { return v.x * v.x + (v.y * v.y + v.z * v.z); }
inline void SetLength(cS3DVector3 &v, float len)
{
        float l2 = LengthSq(v);
        if (l2 > 0.0f) {
            float s = len / (float)sqrt(l2);
            v.x *= s; v.y *= s; v.z *= s;
        }
    }
struct Mx3_004FF840 {
    float m[3][3];
};
struct Xform_004FF840 {
    unsigned char f0, f1;
    Mx3_004FF840 rot;
    cS3DVector3 t;
    float s;
    Xform_004FF840() {
        rot.m[0][0] = 1.0f; rot.m[1][0] = 0.0f; rot.m[2][0] = 0.0f;
        rot.m[0][1] = 0.0f; rot.m[1][1] = 1.0f; rot.m[2][1] = 0.0f;
        rot.m[0][2] = 0.0f; rot.m[1][2] = 0.0f; rot.m[2][2] = 1.0f;
        s = 1.0f;
        t.x = 0.0f; t.y = 0.0f; t.z = 0.0f;
        f1 = 0; f0 = 0;
    }
};
struct Axes_004FF840 { cS3DVector3 a, b; };
struct Phys_f840_004FF840 {
    char pad_0x0[0x24c]; float mass; char pad_0x250[4]; float speed; float maxSpeed;
    char pad_0x25c[0x274 - 0x25c]; float angle;
    void FUN_004fe850_004FF840(cS3DVector3 *, cS3DVector3 *, cS3DVector3 *, Axes_004FF840 *);
    void FUN_004fe050_004FF840(cS3DVector3 *, cS3DVector3 *, Axes_004FF840 *, Xform_004FF840 *, float);
    float FUN_004ff840();
};
#pragma code_seg(".text$004FF840")
float Phys_f840_004FF840::FUN_004ff840()
{
    float a = angle;
    cS3DVector3 dir(0.0f, (float)sin(a), (float)cos(a));
    Axes_004FF840 ax;
    ax.a.x = 1.0f; ax.a.y = 0.0f; ax.a.z = 0.0f;
    ax.b.x = 1.0f; ax.b.y = 1.0f; ax.b.z = 0.0f;
    bool done = false;
    int i = 100;
    cS3DVector3 p = dir * speed;
    do {
        if (--i < 0) break;
        cS3DVector3 force;
        FUN_004fe850_004FF840(&force, &p, &dir, &ax);
        cS3DVector3 acc = force * (DAT_00b098f4_004FF840 / mass);
        cS3DVector3 n = acc * 0.1f + p;
        float len = (float)sqrt(LengthSq(n));
        if (len < 0.0001f)
            SetLength(n, 0.0f);
        else if (len > maxSpeed)
            SetLength(n, maxSpeed);
        if (fabs(n.y - p.y) < 0.05f)
            done = true;
        Xform_004FF840 xf;
        FUN_004fe050_004FF840(&p, &dir, &ax, &xf, 0.1f);
        p = n;
    } while (!done);
    return (float)fabs(p.y / p.z);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-fable-5-2
