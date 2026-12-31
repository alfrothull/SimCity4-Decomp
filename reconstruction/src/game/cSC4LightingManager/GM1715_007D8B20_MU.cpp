// 007D8B20: FP1 V3 lerp (sky - c) * k + c; k = 1.0 - g (implicit double->float, an explicit (float) cast moves the fstp)
//@@block 007D8B20
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
extern float g_b4e334_007D8B20;
extern float g_b0dc58_007D8B20;
extern cS3DVector3 g_b0dca4_007D8B20;
__forceinline unsigned char ToB_007D8B20(float f) { float t = f + 49152.0f; unsigned i = *(unsigned*)&t - 0x47400000; return (unsigned char)((unsigned char)i - (unsigned char)(i >> 8)); }
struct cSC4LightingManager_007D8B20 {
    V16 V4 V1 V1 V1 virtual cS3DVector3* Color_007D8B20(cS3DVector3*, const cS3DVector3*);
    char pad_0xad[0x1d0]; bool m1d4;
    void GetTerrainNormalClamped_007D8B20(float, float, cS3DVector3*);
    float ShadowDepth_007D8B20(const cS3DVector3*);
    cS3DVector3* BendShadowedNormal_007D8B20(cS3DVector3*, const cS3DVector3*, float);
    void GetTerrainLighting(const cS3DVector3*, unsigned char*, unsigned char*, unsigned char*);
};
#pragma code_seg(".text$007D8B20")
void cSC4LightingManager_007D8B20::GetTerrainLighting(const cS3DVector3* pos, unsigned char* r, unsigned char* g, unsigned char* b)
{
    cS3DVector3 n;
    n.x = g_b4e334_007D8B20;
    n.y = g_b4e334_007D8B20;
    n.z = g_b4e334_007D8B20;
    float a_59 = pos->x;
    GetTerrainNormalClamped_007D8B20(a_59, pos->z, &n);
    if (m1d4)
    {
        float s = ShadowDepth_007D8B20(pos);
        if (s > 0.0f)
        {
            cS3DVector3 t;
            n = *BendShadowedNormal_007D8B20(&t, &n, s);
        }
    }
    float k = 1.0 - g_b0dc58_007D8B20;
    cS3DVector3 tc;
    const cS3DVector3* c = Color_007D8B20(&tc, &n);
    cS3DVector3 res = (g_b0dca4_007D8B20 - *c) * k + *c;
    *r = ToB_007D8B20(res.x);
    *g = ToB_007D8B20(res.y);
    *b = ToB_007D8B20(res.z);
}
#pragma code_seg()
