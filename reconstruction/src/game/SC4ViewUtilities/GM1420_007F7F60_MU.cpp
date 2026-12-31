//@@block 007F7F60
#include "cS3DVector3.h"

typedef unsigned int undefined4;
extern const float DAT_00b4e658_007F7F60;
struct V4f_007F7F60 {
    float a, b, c, d;
    inline V4f_007F7F60(float x, float y, float z, float w) : a(x), b(y), c(z), d(w) {}
};
struct P2f_007F7F60 { float x, z; };
char FUN_005d7360_007F7F60(const cS3DVector3*, const cS3DVector3*, const V4f_007F7F60&, cS3DVector3*);
void FUN_005d79d0_007F7F60(const P2f_007F7F60*, int, const P2f_007F7F60*, int, P2f_007F7F60*, int, int*);
void FUN_005d6ba0_007F7F60(const P2f_007F7F60*, int, cS3DVector3*, cS3DVector3*);
struct VU7F_007F7F60 {
    char pad_0xad[0x20];
    float m20, m24;
    char pad_0x28[0xa8 - 0x28];
    cS3DVector3 near_[12];
    char pad_0xad3[0x26c - 0xa8 - 12 * 12];
    cS3DVector3 far_[12];
    void GetFrustumAABBCityClipped(bool, cS3DVector3&, cS3DVector3&);
};
#pragma code_seg(".text$007F7F60")
void VU7F_007F7F60::GetFrustumAABBCityClipped(bool useNear, cS3DVector3& mn, cS3DVector3& mx)
{
    cS3DVector3 hit(DAT_00b4e658_007F7F60);
    cS3DVector3 dir(DAT_00b4e658_007F7F60);
    cS3DVector3* f = near_;
    if (!useNear) f = far_;
    P2f_007F7F60 quad[4];
    quad[0].x = f[3].x;
    quad[0].z = f[3].z;
    quad[1].x = f[0].x;
    quad[1].z = f[0].z;
    dir = f[4] - f[0];
    FUN_005d7360_007F7F60(f, &dir, V4f_007F7F60(0.0f, 1.0f, 0.0f, 0.0f), &hit);
    quad[2].x = hit.x;
    quad[2].z = hit.z;
    dir = f[7] - f[3];
    FUN_005d7360_007F7F60(&f[3], &dir, V4f_007F7F60(0.0f, 1.0f, 0.0f, 0.0f), &hit);
    quad[3].x = hit.x;
    quad[3].z = hit.z;
    P2f_007F7F60 clip[4];
    clip[0].x = 0.0f;
    clip[0].z = 0.0f;
    clip[1].x = 0.0f;
    clip[1].z = m24;
    clip[2].x = m20;
    clip[2].z = m24;
    clip[3].x = m20;
    clip[3].z = 0.0f;
    P2f_007F7F60 out[10];
    int n;
    FUN_005d79d0_007F7F60(quad, 4, clip, 4, out, 10, &n);
    if (n <= 0) {
        mx.z = 0.0f;
        mx.x = 0.0f;
        mn.z = 0.0f;
        mn.x = 0.0f;
    } else {
        FUN_005d6ba0_007F7F60(out, n, &mn, &mx);
        mn.z = mn.y;
        mx.z = mx.y;
    }
    mn.y = 0.0f;
    mx.y = f[3].y;
}
#pragma code_seg()


















