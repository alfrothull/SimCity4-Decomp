//@@block 00567AB0
#include "cS3DVector3.h"

struct S_00567AB0_00567AB0 {
    virtual void s0_00567AB0(); virtual void s1(); virtual void s2(); virtual void s3_00567AB0(); virtual void s4_00567AB0(); virtual void s5_00567AB0(); virtual void s6_00567AB0(); virtual void s7_00567AB0(); virtual void s8_00567AB0(); virtual void s9_00567AB0(); virtual void s10_00567AB0(); virtual void s11_00567AB0(); virtual void s12_00567AB0(); virtual void s13_00567AB0(); virtual void s14_00567AB0(); virtual void s15_00567AB0(); virtual void s16_00567AB0();
    virtual float GetT();
    char pad_0x4[0x2f4 - 4];
    cS3DVector3 pos;
    char pad_0x300[0x30c - 0x300];
    cS3DVector3 dir;
    cS3DVector3 F();
};
#pragma code_seg(".text$00567AB0")
cS3DVector3 S_00567AB0_00567AB0::F()
{
    return pos + dir * GetT();
}
#pragma code_seg()



