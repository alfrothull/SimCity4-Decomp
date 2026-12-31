#include "cS3DVector3.h"

#pragma intrinsic(sqrt)
extern const float DAT_00b0a18c_00568230;
inline void Normalize(cS3DVector3 &v) { float inv = DAT_00b0a18c_00568230 / v.Length(); v.x *= inv; v.y *= inv; v.z *= inv; }
struct Obj_00568230 { unsigned char cnt; unsigned char fl; char pad_0xad[0x26]; cS3DVector3 pos; };
struct G196W_00568230_00568230 {
    char pad_0xad[0x2dc]; float spd; char pad_0x2e0[0x2f4-0x2e0]; cS3DVector3 pos; char pad_0x300[0x30c-0x300]; cS3DVector3 dir; char pad_0x318[0x354-0x318]; float k;
    void Straight(float dt, Obj_00568230 *obj, cS3DVector3 *out);
};
#pragma code_seg(".text$00568230")
void G196W_00568230_00568230::Straight(float dt, Obj_00568230 *obj, cS3DVector3 *out)
{
    cS3DVector3 n(dir.x, 0.0f, dir.z);
    Normalize(n);
    float dist = k * spd * dt;
    *out = n * dist + pos;
    obj->pos = *out;
    obj->fl |= 1;
    obj->cnt++;
}
#pragma code_seg()
