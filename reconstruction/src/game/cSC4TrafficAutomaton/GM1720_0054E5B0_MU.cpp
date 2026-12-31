#include "cS3DVector3.h"
#pragma intrinsic(sqrt)
extern const float DAT_00b0a07c_0054E5B0;
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct C1a_0054E5B0 {
    V16 virtual void SetDir_0054E5B0(int, cS3DVector3*);
    V4 V4 V4 V1 virtual void SetFlag(int, int);
    V64 V4 V1 V1 V1 virtual void Slot102_0054E5B0(int, int);
    char pad_0xad[0x3c]; cS3DVector3 pos; cS3DVector3 target; cS3DVector3 dir;
    void F(const cS3DVector3* p);
};
#pragma code_seg(".text$0054E5B0")
void C1a_0054E5B0::F(const cS3DVector3* p)
{
    SetFlag(4, 0);
    target = *p;
    cS3DVector3 q = pos;
    q.y = target.y;
    cS3DVector3 d = target - q;
    if (d.Length() > 0.0f)
    {
        dir = d * (DAT_00b0a07c_0054E5B0 / d.Length());
        SetDir_0054E5B0(0, &dir);
        return;
    }
    SetFlag(4, 1);
    Slot102_0054E5B0(4, 0);
}
#pragma code_seg()
