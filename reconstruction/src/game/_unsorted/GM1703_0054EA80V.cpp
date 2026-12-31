#include "cS3DVector3.h"
#pragma intrinsic(sqrt)
extern const float DAT_00b0a07c_0054EA80;
extern const float DAT_00a9bcd8_54EA80;
struct N54_0054EA80 { char pad_0xad[0x40]; cS3DVector3 pos; void F(const cS3DVector3 &in, cS3DVector3 &out); };
#pragma code_seg(".text$0054EA80")
void N54_0054EA80::F(const cS3DVector3 &in, cS3DVector3 &out)
{
    cS3DVector3 d(in.x - pos.x, in.y - pos.y, in.z - pos.z);
    float len = d.Length();
    if (len <= DAT_00a9bcd8_54EA80) {
        out.y = 0.0f; out.x = 0.0f; out.z = 1.0f;
        return;
    }
    float inv = DAT_00b0a07c_0054EA80 / len; out = d * inv;
}
#pragma code_seg()
