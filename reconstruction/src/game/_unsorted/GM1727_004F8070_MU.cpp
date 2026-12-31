//@@block 004F8070
#include "cS3DVector3.h"
#pragma intrinsic(sqrt)
extern int DAT_00b21af0_004F8070;
extern float DAT_00b21af0f_004F8070;
struct G194L_004F8070_004F8070 { char pad_0xad[0xc]; cS3DVector3 p; };
G194L_004F8070_004F8070 *__stdcall FUN_004e8490_004F8070();
struct G194I_004F8070_004F8070 {
    virtual void v0_004F8070(); virtual void v1_004F8070(); virtual void v2_004F8070(); virtual void v3();
    virtual unsigned S10(int a);
};
struct G194_004F8070_004F8070 {
    char pad_0xad0[0x10];
    G194I_004F8070_004F8070 *w;
    char pad_0x14[0x38 - 0x14];
    float lim;
    char pad_0x3c[0x50 - 0x3c];
    int f50;
    void GetPos_004F8030_004F8070(cS3DVector3 *v);
    bool M();
};
#pragma code_seg(".text$004F8070")
bool G194_004F8070_004F8070::M()
{
    unsigned id = w->S10(0x39);
    if (f50 == 0 && id != 0x7dcded2d && id != 0xa63a543)
    {
        cS3DVector3 v(DAT_00b21af0f_004F8070);
        GetPos_004F8030_004F8070(&v);
        cS3DVector3 lp_004F8070(FUN_004e8490_004F8070()->p);
        cS3DVector3 d = lp_004F8070 - v;
        return d.Length() >= lim;
    }
    return 0;
}
#pragma code_seg()




