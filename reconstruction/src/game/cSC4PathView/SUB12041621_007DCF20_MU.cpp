//@@block 007DCF20
#include "cS3DVector3.h"
#pragma intrinsic(sqrt)
struct cSC4PathView_007DCF20 {
    char pad_0xad[0x10];
    float m10;
    void CalcMiterJoint(const cS3DVector3 &a, const cS3DVector3 &b, const cS3DVector3 &c, cS3DVector3 &o1, cS3DVector3 &o2);
};
#pragma code_seg(".text$007DCF20")
void cSC4PathView_007DCF20::CalcMiterJoint(const cS3DVector3 &a, const cS3DVector3 &b, const cS3DVector3 &c, cS3DVector3 &o1, cS3DVector3 &o2)
{
    float inv;
    cS3DVector3 d1 = b - a;
    cS3DVector3 n1(d1.z, 0.0f, -d1.x);
    inv = 1.0f / (float)sqrt(n1.x * n1.x + n1.z * n1.z);
    n1.x *= inv;
    n1.y *= inv;
    n1.z *= inv;
    cS3DVector3 d2 = c - b;
    cS3DVector3 n2_007DCF20(d2.z, 0.0f, -d2.x);
    float inv2 = 1.0f / (float)sqrt(n2_007DCF20.x * n2_007DCF20.x + n2_007DCF20.z * n2_007DCF20.z);
    n2_007DCF20.x *= inv2;
    n2_007DCF20.y *= inv2;
    n2_007DCF20.z *= inv2;
    cS3DVector3 m = (n2_007DCF20 + n1) * 0.5f;
    float l = m.x * m.x + m.y * m.y + m.z * m.z;
    if (l < 0.0001)
    {
        o1 = n2_007DCF20 + b;
        o2 = b - n2_007DCF20;
        return;
    }
    l = m10 / l;
    m.x *= l;
    m.y *= l;
    m.z *= l;
    o1 = m + b;
    o2 = b - m;
}
#pragma code_seg()
// submitted: draft3-b; model claude-opus-5-5
