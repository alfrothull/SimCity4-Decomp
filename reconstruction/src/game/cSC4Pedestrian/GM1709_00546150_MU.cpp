// 00546150: FP1 V3 + FP5 Normalize + FP11 (1.0f extern), by-value float ctor from extern zero
#include "cS3DVector3.h"
#define VP2(a,b) a##b
#define VP(a,b) VP2(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#pragma intrinsic(sqrt)
extern const float DAT_00b0a00c_00546150;
inline void Normalize(cS3DVector3 &v) { float inv = DAT_00b0a00c_00546150 / v.Length(); v.x *= inv; v.y *= inv; v.z *= inv; }
extern const float DAT_00b228dc_00546150;
struct Ped54_00546150 {
    V64 V16 V16 V4 V4 V1 virtual void Slot105_00546150();
    char pad_0xad[0xa0];
    cS3DVector3 vel;
    bool FUN_00545d60_00546150(cS3DVector3* d, char a);
    bool FUN_00546150(int a);
};
#pragma code_seg(".text$00546150")
bool Ped54_00546150::FUN_00546150(int a)
{
    cS3DVector3 d(DAT_00b228dc_00546150, DAT_00b228dc_00546150, DAT_00b228dc_00546150);
    if (vel.Length() > 0.0f)
    {
        d = vel;
        Normalize(d);
        FUN_00545d60_00546150(&d, a);
    }
    Slot105_00546150();
    return true;
}
#pragma code_seg()
