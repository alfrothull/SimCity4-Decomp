//@@block 00505A40
#include "cS3DVector3.h"

struct S_505A40_00505A40 {
    char pad_0xad[0x40];
    cS3DVector3 pos;
    char pad_0x4c[0x58 - 0x4c];
    cS3DVector3 dir;
    char pad_0x64[0x7c - 0x64];
    float s;
    void F(cS3DVector3 &out);
};
#pragma code_seg(".text$00505A40")
void S_505A40_00505A40::F(cS3DVector3 &out)
{
    out = pos;
    out -= dir * s;

}
#pragma code_seg()



