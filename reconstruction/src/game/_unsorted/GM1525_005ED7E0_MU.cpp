//@@block 005ED7E0
#include "cS3DVector3.h"

struct C_5ED7E0_005ED7E0 {
    char pad_0xad[0x40];
    cS3DVector3 mn, mx;
    char pad_0x58[0x70 - 0x58];
    cS3DVector3 c;
    float w;
    void Set(const cS3DVector3 &p, float width);
};
#pragma code_seg(".text$005ED7E0")
void C_5ED7E0_005ED7E0::Set(const cS3DVector3 &p, float width)
{
    w = width;
    c = p;
    float h = width * 0.5f;
    mn = cS3DVector3(-h, -0.1f, -h);
    mx = cS3DVector3(h, 0.1f, h);
}
#pragma code_seg()



