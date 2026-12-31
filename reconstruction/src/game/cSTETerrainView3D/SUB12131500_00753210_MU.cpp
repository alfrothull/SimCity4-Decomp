//@@block 00753210
#include "cS3DVector2.h"

static float DAT_00b0d72c = 0.0625f; extern float DAT_00a84d2c, DAT_00ab4370, DAT_00ab4324_00753210;
extern int* DAT_00b4c6c8_00753210;
extern int* DAT_00b4c6c4_00753210;
extern unsigned DAT_00b4c74c_00753210;
extern unsigned DAT_00b4c750_00753210;
void __cdecl FUN_005d7420_00753210(void*, void*, void*, void*, float*);
__forceinline int RA_00753210(float f) {
    float t = (f - DAT_00a84d2c) + DAT_00ab4370;
    int r = *(int*)&t - 0x4b400000;
    if (f == (float)(r + 1)) r = r + 1;
    return r;
}
__forceinline int RB_00753210(float f) {
    float t = (DAT_00a84d2c + f) + DAT_00ab4370;
    int r = *(int*)&t - 0x4b400000;
    if (f == (float)(r - 1)) r = r - 1;
    return r;
}
struct Arg1 { char pad_0xad[0x24]; char* cam; };
struct S8 {
    char pad_u1[0xbc]; int lo; unsigned hi; int hm; char pad_0xc8[0xe0 - 0xc8]; unsigned mn; int mx;
    void F(Arg1* a);
};
#pragma code_seg(".text$00753210")
void S8::F(Arg1* a)
{
    char* cam = a->cam;
    cS3DVector2 org;
    cS3DVector2 dir;
    cS3DVector2 l18;
    cS3DVector2 l10;
    org.x = 0.0f;
    dir.x = 1.0f;
    dir.y = 0.0f;
    lo = RA_00753210(DAT_00b0d72c * *(float*)(cam + 0x98));
    if (lo < 0)
    {
        lo = 0;
    }
    hi = RB_00753210(DAT_00b0d72c * *(float*)(cam + 0xa4)) + 1;
    if (hi > DAT_00b4c750_00753210)
    {
        hi = DAT_00b4c750_00753210;
    }
    hm = hi - 1;
    int i = lo;
    if (i < (int)hi)
    {
        do
        {
            org.y = (float)i * DAT_00ab4324_00753210;
            FUN_005d7420_00753210(&org, &dir, cam + 0x208, cam + 0x210, &l10.x);
            FUN_005d7420_00753210(&org, &dir, cam + 0x218, cam + 0x220, &l18.x);
            if (l10.x < l18.x)
            {
                DAT_00b4c6c8_00753210[i] = RA_00753210(DAT_00b0d72c * l10.x);
                DAT_00b4c6c4_00753210[i] = RB_00753210(DAT_00b0d72c * l18.x) + 1;
            }
            else
            {
                DAT_00b4c6c8_00753210[i] = RA_00753210(DAT_00b0d72c * l18.x);
                DAT_00b4c6c4_00753210[i] = RB_00753210(DAT_00b0d72c * l10.x) + 1;
            }
            i++;
        }
        while (i < (int)hi);
    }
    mn = DAT_00b4c74c_00753210;
    mx = 0;
    for (i = lo; i < (int)hi; i++)
    {
        int v = DAT_00b4c6c8_00753210[i];
        if (v < 0)
        {
            DAT_00b4c6c8_00753210[i] = 0;
        }
        else
        {
            if (v > DAT_00b4c74c_00753210)
            {
                DAT_00b4c6c8_00753210[i] = DAT_00b4c74c_00753210;
            }
        }
        int w = DAT_00b4c6c4_00753210[i];
        if (w > DAT_00b4c74c_00753210)
        {
            DAT_00b4c6c4_00753210[i] = DAT_00b4c74c_00753210;
        }
        else
        {
            if (w < 0)
            {
                DAT_00b4c6c4_00753210[i] = 0;
            }
        }
        if (DAT_00b4c6c8_00753210[i] < (int)mn)
        {
            mn = DAT_00b4c6c8_00753210[i];
        }
        if (DAT_00b4c6c4_00753210[i] > mx)
        {
            mx = DAT_00b4c6c4_00753210[i];
        }
    }
    for (i = lo + 1; i < (int)hi; i++)
    {
        int j = i - 1;
        if (DAT_00b4c6c8_00753210[j] > DAT_00b4c6c8_00753210[i])
            DAT_00b4c6c8_00753210[j] = DAT_00b4c6c8_00753210[i];
        if (DAT_00b4c6c4_00753210[j] < DAT_00b4c6c4_00753210[i])
            DAT_00b4c6c4_00753210[j] = DAT_00b4c6c4_00753210[i];
    }
}
// submitted: wave11-a; model claude-opus-5-5
// improves: 00753210
// submitted: ploppable-llama; model claude-opus-5-5
