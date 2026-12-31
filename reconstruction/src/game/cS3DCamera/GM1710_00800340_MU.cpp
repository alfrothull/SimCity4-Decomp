//@@block 00800340
#include "cS3DVector3.h"
#pragma intrinsic(sqrt)
template <class T> struct W_prmw_00800340 { T v; W_prmw_00800340() {} W_prmw_00800340(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_00800340 &operator=(T x) { v = x; return *this; } };
extern float g_b4e660_00800340;
struct Cam_00800340 {
    char pad_u1[8]; W_prmw_00800340<float> w; W_prmw_00800340<float> h; char pad_0x10[0x28 - 0x10]; unsigned char b28; char pad_u2[3];
    float rot[9]; cS3DVector3 eye; char pad_0x5c[0x160 - 0x5c]; cS3DVector3 target; W_prmw_00800340<unsigned> f16c;
    char pad_0x170[0x180 - 0x170]; W_prmw_00800340<int> mode; W_prmw_00800340<float> f184; W_prmw_00800340<float> f188;
    long UnProject_00800340(cS3DVector3* s, cS3DVector3* out);
    char GetEyeRay(float* sc, cS3DVector3* orig, cS3DVector3* dir);
};
template <class T> inline T *W_addr_00800340(T &r) { return &r; }
#pragma code_seg(".text$00800340")
char Cam_00800340::GetEyeRay(float* sc, cS3DVector3* orig, cS3DVector3* dir)
{
    float sx;
    float l2;
    float sz;
    float *c_59;
    cS3DVector3 *c_455;
    float k;
    cS3DVector3 *c_563;
    if (mode == 2)
    {
        c_59 = *(float* *)&sc;
        float sy;
        sx = c_59[0] / w;
        sx = (float)(sx + sx - 1.0f);
        sy = (h - c_59[1]) / h;
        sy = sy + sy - 1.0f;
        sz = -f184;
        c_455 = orig;
        *orig = eye;
        cS3DVector3 v(rot[0] * sx + rot[1] * sy + rot[2] * sz,
             rot[3] * sx + rot[4] * sy + rot[5] * sz,
             rot[6] * sx + rot[7] * sy + rot[8] * sz);
        c_563 = dir;
        *dir = -v;
        return true;
    }
    cS3DVector3 gp(g_b4e660_00800340, g_b4e660_00800340, g_b4e660_00800340);
    *orig = eye;
    if (!(f16c == b28))
    {
        f16c = b28;
    }
    cS3DVector3 t;
    t = target;
    *dir = t - *orig;
    cS3DVector3 s(sc[0], sc[1], 1.0f);
    UnProject_00800340(&s, (&gp));
    {
        float z = dir->z;
        float y = dir->y;
        float x = dir->x;
        l2 = x * x + y * y + z * z;
        if (l2 > 0.0f)
        {
            k = f188 / (float)sqrt(l2);
            *W_addr_00800340(dir->x) = k * dir->x;
            dir->y = k * dir->y;
            dir->z = k * dir->z;
        }
    }
    cS3DVector3 d = gp - (*orig + *dir);
    *W_addr_00800340(orig->x) = d.x + orig->x;
    *W_addr_00800340(orig->y) = d.y + orig->y;
    orig->z = d.z + orig->z;
    return true;
}
#pragma code_seg()
