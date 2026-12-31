//@@block 005CDDA0
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
extern "C" double __cdecl asin(double);
#pragma intrinsic(asin)
struct G4i_Box_005CDDA0 { V4 V4 V1 V1 virtual void GetBounds(cS3DVector3* mn, cS3DVector3* mx); };
struct G4i_Occ_005CDDA0 { V1 V1 V1 virtual G4i_Box_005CDDA0* Get3(); };
struct G4i_Rng_005CDDA0 { unsigned int RandomUint32Uniform(); };
extern G4i_Rng_005CDDA0 g4i_rng_005CDDA0;
extern float g4i_a_005CDDA0[3];
extern float g4i_b_005CDDA0[3];
extern float g4i_c_005CDDA0[3];
struct G4i_CO_005CDDA0 {
    char p0[0x6c]; G4i_Occ_005CDDA0* occ; char p70[0x124 - 0x70]; char crane; char p125[0x178 - 0x125]; float a0, a1;
    void CreateCrane_005CDDA0(float, float, int);
    bool AttemptAddInnerCrane();
};
#pragma code_seg(".text$005CDDA0")
bool G4i_CO_005CDDA0::AttemptAddInnerCrane()
{
    cS3DVector3 mn, mx;
    occ->Get3()->GetBounds((&mn), &mx);
    float w = mx.x - mn.x;
    float d = mx.z - mn.z;
    float len;
    bool wide;
    int side;
    wide = w >= d;
    if (wide)
    {
        len = w;
        side = (g4i_rng_005CDDA0.RandomUint32Uniform() < 0x7fffffff) ? 0 : 2;
    }
    else
    {
        len = d;
        side = (g4i_rng_005CDDA0.RandomUint32Uniform() < 0x7fffffff) ? 1 : 3;
    }
    int i;
    for (i = 0; i < 3; i++)
    {
        if (g4i_a_005CDDA0[i] > 0.0f && g4i_b_005CDDA0[i] + g4i_c_005CDDA0[i] < len)
        {
            break;
        }
    }
    if (i == 3)
    {
        return false;
    }
    float px, pz;
    if (wide)
    {
        float cx = (mx.x - mn.x) * 0.5f + mn.x;
        if (side == 0)
        {
            px = cx - ((g4i_c_005CDDA0[i] + g4i_b_005CDDA0[i]) * 0.5f - g4i_c_005CDDA0[i]);
        }
        else
        {
            px = ((g4i_c_005CDDA0[i] + g4i_b_005CDDA0[i]) * 0.5f - g4i_c_005CDDA0[i]) + cx;
        }
        pz = mn.z + (mx.z - mn.z) * 0.5f;
        float hz = (mx.z - mn.z) * 0.5f;
        if (hz < g4i_b_005CDDA0[i])
        {
            float a = (float)asin(hz / g4i_b_005CDDA0[i]);
            if (side == 0)
            {
                a0 = 6.2831855f - a;
                a1 = a + 6.2831855f;
            }
            else
            {
                a0 = 3.1415927f - a;
                a1 = a + 3.1415927f;
            }
        }
        else
        {
            if (side == 2)
            {
                a0 = 1.5707964f;
                a1 = 4.712389f;
            }
            else
            {
                a0 = 4.712389f;
                a1 = 7.853982f;
            }
        }
    }
    else
    {
        float cz = (mx.z - mn.z) * 0.5f + mn.z;
        if (side == 3)
        {
            pz = cz - ((g4i_c_005CDDA0[i] + g4i_b_005CDDA0[i]) * 0.5f - g4i_c_005CDDA0[i]);
        }
        else
        {
            pz = ((g4i_c_005CDDA0[i] + g4i_b_005CDDA0[i]) * 0.5f - g4i_c_005CDDA0[i]) + cz;
        }
        px = mn.x + (mx.x - mn.x) * 0.5f;
        float hx = (mx.x - mn.x) * 0.5f;
        if (hx < g4i_b_005CDDA0[i])
        {
            float a = (float)asin(hx / g4i_b_005CDDA0[i]);
            if (1 == side)
            {
                a0 = 1.5707964f - a;
                a1 = a + 1.5707964f;
            }
            else
            {
                a0 = 4.712389f - a;
                a1 = a + 4.712389f;
            }
        }
        else
        {
            if (side == 1)
            {
                a0 = 0.0f;
                a1 = 3.1415927f;
            }
            else
            {
                a0 = 3.1415927f;
                a1 = 6.2831855f;
            }
        }
    }
    crane = (char)i;
    CreateCrane_005CDDA0(px, pz, i);
    return true;
}
#pragma code_seg()


// submitted: noratheexplora
