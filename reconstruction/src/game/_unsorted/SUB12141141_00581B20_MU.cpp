#include "cS3DVector3.h"
#pragma intrinsic(sqrt)
inline float Dot(const cS3DVector3 &v, const cS3DVector3 &o) { return v.x * o.x + (v.y * o.y + v.z * o.z); }
inline float Len2(const cS3DVector3 &v) { return v.x * v.x + v.y * v.y + v.z * v.z; }
struct Q581_00581B20 { char pad[0x14]; float r; };
// cSC4CameraEffect
struct B581_00581B20 {
    char pad0[0x10];
    Q581_00581B20 *q;
    cS3DVector3 pos;
    char pad1[0x22 - 0x20];
    char flag;
    char F(int t, float *p, int u);
};
// cSC4CameraEffect::SetFloatParams(tParamType, const float*, int)
#pragma code_seg(".text$00581B20")
char B581_00581B20::F(int t, float *p, int u)
{
    if (t != 0xe)
        return 0;
    Q581_00581B20 *qq = q;
    if (qq->r > 0.0f)
    {
        const cS3DVector3 &a = *(const cS3DVector3 *)p;
        const cS3DVector3 &n = *(const cS3DVector3 *)(p + 3);
        cS3DVector3 d = a - pos;
        float k = -Dot(d, n);
        cS3DVector3 r = n * k + d;
        float len = (float)sqrt(Len2(r));
        if (len < qq->r)
            flag = 1;
    }
    return 1;
}
#pragma code_seg()
// submitted: noratheexplora
