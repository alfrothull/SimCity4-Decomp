//@@block 007D9820
#include "cS3DVector3.h"

struct F5VecV_007D9820 { cS3DVector3 *b; cS3DVector3 *e; __forceinline unsigned size() const { return e - b; } };
struct F5VecF_007D9820 { float *b; float *e; __forceinline unsigned size() const { return e - b; } };
__forceinline int F5Floor_007D9820(float x)
{
    float t = (x - 0.5f) + 12582912.0f;
    int i = *(int *)&t - 0x4b400000;
    if (x == (float)(i + 1))
        i = i + 1;
    return i;
}
__forceinline cS3DVector3 F5Interp_007D9820(const F5VecV_007D9820 &v, float u)
{
    unsigned n = v.size() - 1;
    if (n == 0)
        return v.b[0];
    float f = (float)n * u;
    unsigned i = F5Floor_007D9820(f);
    float frac = f - (float)i;
    if (frac > 0.0f)
        return v.b[i] * (1.0f - frac) + v.b[i + 1] * frac;
    return v.b[i];
}
__forceinline float F5InterpF_007D9820(const F5VecF_007D9820 &v, float u)
{
    unsigned n = v.size() - 1;
    if (n == 0)
        return v.b[0];
    float f = (float)n * u;
    unsigned i = F5Floor_007D9820(f);
    float frac = f - (float)i;
    if (frac > 0.0f)
        return (v.b[i + 1] - v.b[i]) * frac + v.b[i];
    return v.b[i];
}
struct F5Img_007D9820 { cS3DVector3 Sample(float u, float v); };
struct F5Opt_007D9820 { char p0[0x39c]; unsigned char b39c; };
struct F5App_007D9820 { char p0[0xc]; F5Opt_007D9820 *opt; };
extern F5App_007D9820 *DAT_00b43cc4_007D9820;
extern cS3DVector3 DAT_00b4e338_007D9820;
extern const float DAT_00b0dc50_007D9820;
struct F5Obj_007D9820 {
    char p0[0x1c];
    float t;                 // 1c
    unsigned count;          // 20
    char p24[4];
    F5VecV_007D9820 va;               // 28
    char p30[4];
    F5VecF_007D9820 vf;               // 34
    char p3c[4];
    F5VecV_007D9820 vb;               // 40
    char p48[0x70 - 0x48];
    cS3DVector3 scaled;              // 70
    char p7c[0x8c - 0x7c];
    cS3DVector3 out;                 // 8c
    cS3DVector3 posA;                // 98
    char pa4[0xcc - 0xa4];
    F5Img_007D9820 *imgA;             // cc
    F5Img_007D9820 *imgB;             // d0
    char pd4[0x164 - 0xd4];
    float f164;              // 164
    cS3DVector3 posB;                // 168
    char p174[4];
    unsigned char b178;      // 178
    char p179[3];
    cS3DVector3 target;              // 17c
    float blend;             // 188
    void Update();
};
#pragma code_seg(".text$007D9820")
void F5Obj_007D9820::Update()
{
    float u = 0.041666668f * t;
    float v = ((float)count + 0.5f) * 0.083333336f;
    if (imgA)
    {
        posA = imgA->Sample(u, v);
    }
    else
    {
        posA = F5Interp_007D9820(va, u);
    }
    if (DAT_00b43cc4_007D9820->opt->b39c)
    {
        posB = DAT_00b4e338_007D9820;
        f164 = 0.0f;
    }
    else
    {
        if (imgB)
        {
            posB = imgB->Sample(u, v);
            f164 = F5InterpF_007D9820(vf, u);
        }
        else
        {
            posB = F5Interp_007D9820(vb, u);
            f164 = F5InterpF_007D9820(vf, u);
        }
    }
    if (b178)
    {
        float blendA = blend;
        out = (target - posA) * blendA + posA;
        float blendB = blend;
        posB = (target - posB) * blendB + posB;
    }
    else
    {
        out = posA;
    }
    scaled = cS3DVector3(DAT_00b0dc50_007D9820 * out.x, DAT_00b0dc50_007D9820 * out.y, DAT_00b0dc50_007D9820 * out.z);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
