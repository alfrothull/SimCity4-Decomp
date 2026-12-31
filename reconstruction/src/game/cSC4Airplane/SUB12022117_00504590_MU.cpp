//@@block 00504590
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
extern "C" double fabs(double);
#pragma intrinsic(sqrt, fabs)
struct IOcc_00504590 { V4 V1 virtual int Cell(cS3DVector3*); };
extern IOcc_00504590* g_b43d08_00504590;
extern int g_b21c84_00504590;
extern cS3DVector3 g_b09a04_00504590;
struct cSC4Airplane_00504590 {
    V16 V4 V4 V1 virtual void SetDispatchState_00504590(int);
    V4 V1 V1 virtual float GetOpacity_00504590(); virtual void S33(float, int);
    V16 V1 V1 virtual void Set(int, int, float, int, int, int, int); virtual void PopState_00504590();
    V4 V1 virtual int State();
    char pad_0xad[0x3c]; cS3DVector3 m40; cS3DVector3 m4c; char pad_u1[0x194]; int m1ec; char pad_u2[0x38]; bool m228; char pad_u3[3]; float m22c; int m230;
    cS3DVector3 m234; char pad_u4[0xf4]; int m334; cS3DVector3 m338; char pad_u5[8]; cS3DVector3 m34c;
    bool FindFireNearLocation_00504590(cS3DVector3*, cS3DVector3*);
    void ClipToWorld_00504590(cS3DVector3*);
    bool AI_GotoDestination_00504590(cS3DVector3*, float);
    bool AI_Land_00504590(float);
    bool AI_Stop_00504590(float);
    void AI_PursueGoal(float);
};
#pragma code_seg(".text$00504590")
void cSC4Airplane_00504590::AI_PursueGoal(float dt)
{
    float k;
    switch (State())
    {
        case 0x39:
        if (FindFireNearLocation_00504590(&m338, &m4c))
        {
            if (m230 > 0)
            {
                SetDispatchState_00504590(3);
                Set(0x35, 0, -1.0f, 0, 0, 0, 0);
                Set(0x33, 0, -1.0f, 0, 0, 0, 0);
                return;
            }
            goto a4;
        }
        if (m230 <= 0)
        {
            a4:
            SetDispatchState_00504590(4);
            Set(0x32, 0, -1.0f, 0, 0, 0, 0);
            return;
        }
        PopState_00504590();
        SetDispatchState_00504590(3);
        Set(0x32, 0, -1.0f, 0, 0, 0, 0);
        Set(0x35, 0, -1.0f, 0, 0, 0, 0);
        Set(0x33, 0, -1.0f, 0, 0, 0, 0);
        return;
        case 0x33:
        {
            cS3DVector3* q = &m4c;
            ClipToWorld_00504590(q);
            if (((float)fabs(q->x - g_b09a04_00504590.x) < 0.0001f && (float)fabs(q->y - g_b09a04_00504590.y) < 0.0001f && (float)fabs(q->z - g_b09a04_00504590.z) < 0.0001f)
            || AI_GotoDestination_00504590(q, dt))
            {
                PopState_00504590();
            }
            return;
        }
        case 0x35:
        SetDispatchState_00504590(5);
        if (!m228)
        {
            m228 = true;
            m22c = 2.0f;
            m230--;
        }
        if (m22c <= 0.0f)
        {
            m228 = false;
            PopState_00504590();
        }
        return;
        case 0x32:
        if (m334 != 4 && m334 != 0)
        {
            SetDispatchState_00504590(6);
        }
        if (AI_Land_00504590(dt))
        {
            SetDispatchState_00504590(0);
            PopState_00504590();
        }
        return;
        default:
        PopState_00504590();
        case 0:
        if (m1ec > 1)
        {
            Set(0x32, 0, -1.0f, 0, 0, 0, 0);
            return;
        }
        if (m1ec == 1)
        {
            AI_Stop_00504590(dt);
        }
        if (m1ec == 0)
        {
            IOcc_00504590* g = g_b43d08_00504590;
            int a = g->Cell(&m40);
            if (a != g->Cell(&m34c))
            {
                float t = GetOpacity_00504590();
                if (t == 0.0f)
                {
                    m40 = m34c;
                    float z = m234.z, y = m234.y, x = m234.x;
                    float l2 = x * x + y * y + z * z;
                    if (l2 > 0.0f)
                    {
                        k = 0.0f / (float)sqrt(l2);
                        m234.x = k * m234.x;
                        m234.y = k * m234.y;
                        m234.z = k * m234.z;
                    }
                    S33(1.0f, g_b21c84_00504590);
                    return;
                }
                if (t == 1.0f)
                {
                    S33(0.0f, g_b21c84_00504590);
                }
            }
        }
        return;
    }
}
#pragma code_seg()
// submitted: exp-c; model claude-opus-5-5
