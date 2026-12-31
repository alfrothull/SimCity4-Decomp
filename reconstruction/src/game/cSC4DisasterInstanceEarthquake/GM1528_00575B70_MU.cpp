//@@block 00575B70
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
struct K8Xf_00575B70 {
    unsigned char f0, f1; float m[9]; float p[3]; float s;
    K8Xf_00575B70() { f1 = 0; f0 = 0; m[0] = 1.0f; m[3] = 0; m[6] = 0; m[1] = 0; m[4] = 1.0f; m[7] = 0; m[2] = 0; m[5] = 0; m[8] = 1.0f; s = 1.0f; p[0] = 0; p[1] = 0; p[2] = 0; } };
struct K8Terr_00575B70 { V4 V4 V4 V1 virtual float Height(float x, float z); };
struct K8Eff_00575B70 { V4 V4 virtual void Apply(K8Xf_00575B70 *t); };
struct K8Pt_00575B70 { float x, z; };
struct K8Dis_00575B70 { char pad_0xad[0x1c]; K8Terr_00575B70 *terr; void Place(K8Eff_00575B70 *e, K8Pt_00575B70 *pt); };
#pragma code_seg(".text$00575B70")
void K8Dis_00575B70::Place(K8Eff_00575B70 *e, K8Pt_00575B70 *pt)
{
    K8Xf_00575B70 t;
    cS3DVector3 v;
    v.x = pt->x;
    v.z = pt->z;
    v.y = terr->Height(v.x, v.z);
    t.p[0] = v.x;
    t.p[1] = v.y;
    t.p[2] = v.z;
    t.f1 |= 1; // KEEP-WORSE: the flags are set before Apply in the original
    t.f0++;
    e->Apply(&t);
}
#pragma code_seg()




