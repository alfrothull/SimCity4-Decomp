// 007C2220: two vec3 locals constructed from a float global (B first, then A), clean rewrite of a junk draft
//@@block 007C2220
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern float g_b4e1f8_007C2220;
struct Cam_2220_007C2220 { char GetEyeRay(float *pt, cS3DVector3 *o, cS3DVector3 *d); };
struct S_2220_007C2220 {
    V64 virtual char F64_007C2220(int, int, cS3DVector3 *, cS3DVector3 *, int, int);
    char pad_0x4[0x88 - 4]; Cam_2220_007C2220 *cam;
    char Pick(int a1, int a2, int a3, int a4);
};
#pragma code_seg(".text$007C2220")
char S_2220_007C2220::Pick(int a1, int a2, int a3, int a4)
{
    cS3DVector3 B(g_b4e1f8_007C2220, g_b4e1f8_007C2220, g_b4e1f8_007C2220);
    cS3DVector3 A(g_b4e1f8_007C2220, g_b4e1f8_007C2220, g_b4e1f8_007C2220);
    if (cam) {
        float pt[2];
        pt[0] = (float)a1;
        pt[1] = (float)a2;
        cam->GetEyeRay(pt, &B, &A);
        return F64_007C2220(a1, a2, &B, &A, a3, a4);
    }
    return 0;
}
#pragma code_seg()


