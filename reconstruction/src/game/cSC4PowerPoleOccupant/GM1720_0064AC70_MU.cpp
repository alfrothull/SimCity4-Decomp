//@@block 0064AC70
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
void __cdecl G998_free_0064AC70(void*);
struct G998_Xf_0064AC70 {
    unsigned char a, b; float m[9]; cS3DVector3 t; float s;
    __forceinline G998_Xf_0064AC70() { m[0] = 1.0f; m[3] = 0; m[6] = 0; m[1] = 0; m[4] = 1.0f; m[7] = 0; m[2] = 0; m[5] = 0; m[8] = 1.0f; s = 1.0f; t.x = 0; t.y = 0; t.z = 0; b = 0; a = 0; }
    __forceinline void SetTranslation(const cS3DVector3& v) { t = v; b |= 1; a++; }
};
struct G998_VF_0064AC70 { float* b; float* e; float* c; G998_VF_0064AC70() : b(0), e(0), c(0) {} ~G998_VF_0064AC70() { if (b) G998_free_0064AC70(b); } };
struct G998_Ex_0064AC70 { V4 V1 V1 V1 virtual void* GetProps(); };
struct G998_Sub24_0064AC70 { V4 virtual G998_Ex_0064AC70* GetEx(); };
struct G998_Sub8_0064AC70 { V1 V1 V1 V4 V1 virtual void GetPos(cS3DVector3*); };
struct G998_Model_0064AC70 { V1 V1 virtual void Release(); V1 virtual void SetOcc_0064AC70(void*); V4 virtual void GetXf(G998_Xf_0064AC70*); virtual void SetXf(G998_Xf_0064AC70*); };
void __cdecl G998_GetPropV_0064AC70(void*, unsigned, G998_VF_0064AC70*);
struct G998_PP_0064AC70 {
    char pad_u1[8]; G998_Sub8_0064AC70 m8; char pad_u2[0x18]; G998_Sub24_0064AC70 m24; char pad_0x28[0xbc - 0x28]; G998_Model_0064AC70* mbc;
    void SetModelPosition();
};
#pragma code_seg(".text$0064AC70")
void G998_PP_0064AC70::SetModelPosition()
{
    if (mbc)
    {
        G998_Xf_0064AC70 xf;
        G998_Model_0064AC70* md = mbc;
        md->GetXf(&xf);
        cS3DVector3 pos;
        m8.GetPos(&pos);
        G998_VF_0064AC70 v;
        void* pr = m24.GetEx()->GetProps();
        G998_GetPropV_0064AC70(pr, 0x4835c6a4, &v);
        xf.SetTranslation(pos + *(cS3DVector3*)v.b);
        mbc->SetXf(&xf);
    }
}
#pragma code_seg()
