//@@block 00752E80
#include "cS3DVector2.h"

static float DAT_00b0d72c = 0.0625f; extern float DAT_00a84d2c, DAT_00ab4370, DAT_00ab4324_00752E80;
extern int* DAT_00b4c6d8_00752E80;
extern int* DAT_00b4c6d4_00752E80;
extern unsigned DAT_00b4c74c_00752E80;
extern unsigned DAT_00b4c750_00752E80;
void __cdecl FUN_005d7420_00752E80(void*, void*, void*, void*, float*);
__forceinline int RA_00752E80(float f) {
    float t = (f - DAT_00a84d2c) + DAT_00ab4370;
    int r = *(int*)&t - 0x4b400000;
    if (f == (float)(r + 1)) r = r + 1;
    return r;
}
__forceinline int RB_00752E80(float f) {
    float t = (DAT_00a84d2c + f) + DAT_00ab4370;
    int r = *(int*)&t - 0x4b400000;
    if (f == (float)(r - 1)) r = r - 1;
    return r;
}
struct Arg0_00752E80 { char pad_0xad[0x24]; char* cam; };
struct S7_00752E80 {
    char pad_u1[0x8c]; int lo; unsigned hi; int hm; char pad_0x98[0xb0 - 0x98]; unsigned mn; int mx;
    void F(Arg0_00752E80* a);
};
#pragma code_seg(".text$00752E80")
void S7_00752E80::F(Arg0_00752E80* a)
{
    char* cam = a->cam;
    cS3DVector2 org;
    cS3DVector2 dir;
    cS3DVector2 l18;
    cS3DVector2 l10;
    org.x = 0.0f;
    dir.x = 1.0f;
    dir.y = 0.0f;
    lo = RA_00752E80(DAT_00b0d72c * *(float*)(cam + 0x25c));
    if (lo < 0)
    {
        lo = 0;
    }
    hi = RB_00752E80(DAT_00b0d72c * *(float*)(cam + 0x268)) + 1;
    if (hi > DAT_00b4c750_00752E80)
    {
        hi = DAT_00b4c750_00752E80;
    }
    hm = hi - 1;
    int i = lo;
    if (i < (int)hi)
    {
        do
        {
            org.y = (float)i * DAT_00ab4324_00752E80;
            FUN_005d7420_00752E80(&org, &dir, cam + 0x3bc, cam + 0x3c4, &l10.x);
            FUN_005d7420_00752E80(&org, &dir, cam + 0x3cc, cam + 0x3d4, &l18.x);
            if (l10.x < l18.x)
            {
                DAT_00b4c6d8_00752E80[i] = RA_00752E80(DAT_00b0d72c * l10.x);
                DAT_00b4c6d4_00752E80[i] = RB_00752E80(DAT_00b0d72c * l18.x) + 1;
            }
            else
            {
                DAT_00b4c6d8_00752E80[i] = RA_00752E80(DAT_00b0d72c * l18.x);
                DAT_00b4c6d4_00752E80[i] = RB_00752E80(DAT_00b0d72c * l10.x) + 1;
            }
            i++;
        }
        while (i < (int)hi);
    }
    mn = DAT_00b4c74c_00752E80;
    mx = 0;
    for (i = lo; i < (int)hi; i++)
    {
        int v = DAT_00b4c6d8_00752E80[i];
        if (v < 0)
        {
            DAT_00b4c6d8_00752E80[i] = 0;
        }
        else
        {
            if (v > DAT_00b4c74c_00752E80)
            {
                DAT_00b4c6d8_00752E80[i] = DAT_00b4c74c_00752E80;
            }
        }
        int w = DAT_00b4c6d4_00752E80[i];
        if (w > DAT_00b4c74c_00752E80)
        {
            DAT_00b4c6d4_00752E80[i] = DAT_00b4c74c_00752E80;
        }
        else
        {
            if (w < 0)
            {
                DAT_00b4c6d4_00752E80[i] = 0;
            }
        }
        if (DAT_00b4c6d8_00752E80[i] < (int)mn)
        {
            mn = DAT_00b4c6d8_00752E80[i];
        }
        if (DAT_00b4c6d4_00752E80[i] > mx)
        {
            mx = DAT_00b4c6d4_00752E80[i];
        }
    }
    for (i = lo + 1; i < (int)hi; i++)
    {
        int j = i - 1;
        if (DAT_00b4c6d8_00752E80[j] > DAT_00b4c6d8_00752E80[i])
            DAT_00b4c6d8_00752E80[j] = DAT_00b4c6d8_00752E80[i];
        if (DAT_00b4c6d4_00752E80[j] < DAT_00b4c6d4_00752E80[i])
            DAT_00b4c6d4_00752E80[j] = DAT_00b4c6d4_00752E80[i];
    }
}
#pragma code_seg()






// submitted: ploppable-llama; model claude-opus-5-5
