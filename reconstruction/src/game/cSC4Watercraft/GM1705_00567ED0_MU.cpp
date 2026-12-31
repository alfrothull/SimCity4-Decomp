#include "cS3DVector3.h"

extern "C" double acos(double);
#pragma intrinsic(sqrt, acos)
extern const float DAT_00b0a18c_00567ED0;
inline cS3DVector3 operator*(const cS3DVector3 &v, const cS3DVector3& o) { return cS3DVector3(v.x * o.x, v.y * o.y, v.z * o.z); }
inline void Normalize(cS3DVector3 &v) { float inv = DAT_00b0a18c_00567ED0 / v.Length(); v.x *= inv; v.y *= inv; v.z *= inv; }
struct V567_00567ED0 {
    char pad_0xad[0x58];
    cS3DVector3 v;
    int F(cS3DVector3 a);
    int G_00567ED0(float ax, float ay, float az);
};
#pragma code_seg(".text$00567ED0")
extern const float DAT_00a9da5c_00567ED0;
int V567_00567ED0::F(cS3DVector3 a)
{
    float inv = DAT_00b0a18c_00567ED0 / a.Length();
    a *= inv;
    Normalize(v);
    float d = a.x * v.x + a.y * v.y + a.z * v.z;
    float c;
    if (d < -1.0f) c = -1.0f;
    else if (d > 1.0f) c = 1.0f;
    else c = d;
    float r = acos(c) * DAT_00a9da5c_00567ED0;
    return r < 2.0f;
}
#pragma code_seg()
