#include "cS3DVector3.h"
#pragma intrinsic(sqrt)
extern const float DAT_00b0a00c_00545360;
struct N545_00545360 { char pad_0xad[0x40]; cS3DVector3 pos; void F(const cS3DVector3 &in, cS3DVector3 &out); };
#pragma code_seg(".text$00545360")
void N545_00545360::F(const cS3DVector3 &in, cS3DVector3 &out)
{
    cS3DVector3 q(in); q.y = pos.y; cS3DVector3 d = q - pos;
    float len = d.Length();
    if (len <= 1e-05f) {
        out.y = 0.0f; out.x = 0.0f; out.z = 1.0f;
        return;
    }
    float inv = DAT_00b0a00c_00545360 / len; out = d * inv;
}
#pragma code_seg()
