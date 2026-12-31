//@@block 007C5000
#include "cS3DVector3.h"
#pragma intrinsic(sqrt)
extern float DAT_00b4e1f8_007C5000_007C5000;
extern const float DAT_00b0dc20_007C5000_007C5000;
struct G225P_007C5000_007C5000_007C5000 { float x, y; G225P_007C5000_007C5000_007C5000(float a, float b) { x = a; y = b; } };
struct Cam_007C5000_007C5000_007C5000 { bool GetEyeRay(G225P_007C5000_007C5000_007C5000* p, cS3DVector3* org, cS3DVector3* dir); };
struct G225_007C5000_007C5000_007C5000 {
    virtual void V0_007C5000_007C5000(){}
    virtual void V1_007C5000_007C5000(){}
    virtual void V2_007C5000_007C5000(){}
    virtual void V3_007C5000_007C5000(){}
    virtual void V4_007C5000_007C5000(){}
    virtual void V5_007C5000_007C5000(){}
    virtual void V6_007C5000_007C5000(){}
    virtual void V7_007C5000_007C5000(){}
    virtual void V8_007C5000_007C5000(){}
    virtual void V9_007C5000_007C5000(){}
    virtual void V10_007C5000_007C5000(){}
    virtual void V11_007C5000_007C5000(){}
    virtual void V12_007C5000_007C5000(){}
    virtual void V13_007C5000_007C5000(){}
    virtual void V14_007C5000_007C5000(){}
    virtual void V15_007C5000_007C5000(){}
    virtual void V16_007C5000_007C5000(){}
    virtual void V17_007C5000_007C5000(){}
    virtual void V18_007C5000_007C5000(){}
    virtual void V19_007C5000_007C5000(){}
    virtual void V20_007C5000_007C5000(){}
    virtual void V21_007C5000_007C5000(){}
    virtual void V22_007C5000_007C5000(){}
    virtual void V23_007C5000_007C5000(){}
    virtual void V24_007C5000_007C5000(){}
    virtual void V25_007C5000_007C5000(){}
    virtual void V26_007C5000_007C5000(){}
    virtual void V27_007C5000_007C5000(){}
    virtual void V28_007C5000_007C5000(){}
    virtual void V29_007C5000_007C5000(){}
    virtual void V30_007C5000_007C5000(){}
    virtual void V31_007C5000_007C5000(){}
    virtual void V32_007C5000_007C5000(){}
    virtual void V33_007C5000_007C5000(){}
    virtual void V34_007C5000_007C5000(){}
    virtual void V35_007C5000_007C5000(){}
    virtual void V36_007C5000_007C5000(){}
    virtual void V37_007C5000_007C5000(){}
    virtual void V38_007C5000_007C5000(){}
    virtual void V39_007C5000_007C5000(){}
    virtual void V40_007C5000_007C5000(){}
    virtual void V41_007C5000_007C5000(){}
    virtual void V42_007C5000_007C5000(){}
    virtual void V43_007C5000_007C5000(){}
    virtual void V44_007C5000_007C5000(){}
    virtual void V45_007C5000_007C5000(){}
    virtual void V46_007C5000_007C5000(){}
    virtual void V47_007C5000_007C5000(){}
    virtual void V48_007C5000_007C5000(){}
    virtual void V49_007C5000_007C5000(){}
    virtual void V50_007C5000_007C5000(){}
    virtual void V51_007C5000_007C5000(){}
    virtual void V52_007C5000_007C5000(){}
    virtual void V53_007C5000_007C5000(){}
    virtual void V54_007C5000_007C5000(){}
    virtual void V55_007C5000_007C5000(){}
    virtual void V56_007C5000_007C5000(){}
    virtual void V57_007C5000_007C5000(){}
    virtual void V58_007C5000_007C5000(){}
    virtual void V59_007C5000_007C5000(){}
    virtual void V60_007C5000_007C5000(){}
    virtual bool Cb_007C5000_007C5000(cS3DVector3*, cS3DVector3*, int, int, int);
    char pad_0xad[0x82];
    Cam_007C5000_007C5000_007C5000* f88;
    char pad_0x8c[0x198 - 0x8c];
    int f198;
    unsigned char Pick(int px, int py, int a, int b, int c);
};
#pragma code_seg(".text$007C5000")
unsigned char G225_007C5000_007C5000_007C5000::Pick(int px, int py, int a, int b, int c)
{
    bool r = false;
    if (f88 != 0 && f198 != 0)
    {
        cS3DVector3 org(DAT_00b4e1f8_007C5000_007C5000);
        cS3DVector3 dir(DAT_00b4e1f8_007C5000_007C5000);
        G225P_007C5000_007C5000_007C5000 p((float)px, (float)py);
        if (f88->GetEyeRay(&p, &org, &dir))
        {
            float k = DAT_00b0dc20_007C5000_007C5000 / (float)sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            dir.x *= k;
            dir.y *= k;
            dir.z *= k;
            r = Cb_007C5000_007C5000(&org, &dir, a, b, c);
        }
    }
    return r;
}
#pragma code_seg()








// submitted: c3-a; model opus
