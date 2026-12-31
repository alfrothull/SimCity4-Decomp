//@@block 0052F570
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#pragma intrinsic(sqrt)
struct G998_Tw_0052F570 { float GetCurrent(); };
struct G998_T_0052F570 { char d[0x14]; G998_T_0052F570(const cS3DVector3& v); };
struct G998_Pair_0052F570 { int a; void* b; int c[3]; };
struct G998_Tgt_0052F570 { V4 V4 virtual void GetPos(cS3DVector3*); };
struct G998_EV_0052F570;
struct G998_Mg_0052F570 { V1 virtual void AddRef(); virtual void Release(); V4 V4 V4 V1 V1 virtual int Dispatch(G998_EV_0052F570*, const G998_T_0052F570&, G998_Pair_0052F570*, int, int); };
struct G998_Grid_0052F570 { V16 V16 V4 V4 V1 V1 V1 virtual G998_Mg_0052F570* GetMg(); };
extern G998_Grid_0052F570* g998_b43cec_0052F570;
extern float g998_b21c84_0052F570;
extern float g998_b22814_0052F570;
extern unsigned char g998_b21cb8_0052F570;
struct G998_EV_0052F570 {
    V4 V1 V1 V1 virtual void GetPos(cS3DVector3*);
    V4 V1 virtual void SetState_0052F570(int);
    V4 V4 V1 V1 V1 virtual void SetMode_0052F570(int);
    V4 V1 V1 V1 virtual void SetSpd_0052F570(float, float);
    V16 V1 virtual void Go_0052F570(int, int, float, int, int, int, int);
    V16 V16 V1 virtual bool Busy_0052F570();
    char pad_u1[0x3c]; cS3DVector3 m40; char pad_0x4c[0x1b0 - 0x4c]; G998_Tw_0052F570 m1b0; char pad_0x1b1[0x2c4 - 0x1b1]; G998_Tgt_0052F570* m2c4; unsigned char m2c8;
    bool DoTeleportTick(float dt);
};
template <class T> inline T *W_addr_0052F570(T &r) { return &r; }
#pragma code_seg(".text$0052F570")
bool G998_EV_0052F570::DoTeleportTick(float dt)
{
    if (m1b0.GetCurrent() <= 0.6f && !Busy_0052F570())
    {
        SetSpd_0052F570(1.0f, g998_b21c84_0052F570);
        if (m2c4)
        {
        cS3DVector3 a(g998_b22814_0052F570, g998_b22814_0052F570, g998_b22814_0052F570);
        m2c4->GetPos(&a);
        cS3DVector3 b(g998_b22814_0052F570, g998_b22814_0052F570, g998_b22814_0052F570);
        GetPos(&b);
        b -= a;
        if (b.Length() >= (float)(g998_b21cb8_0052F570 << 4))
        {
            SetMode_0052F570(6);
            G998_Mg_0052F570* m = g998_b43cec_0052F570->GetMg();
            if (m)
                m->AddRef();
            if (m)
            {
                G998_Pair_0052F570 pr;
                pr.b = m2c4;
                pr.a = 0;
                if (m->Dispatch(this, G998_T_0052F570(m40), &pr, 2, 2))
                {
                    m2c8 = 0;
                    Go_0052F570(0, 0, -1.0f, 0, 0, 0, 0);
                    goto done;
                }
            }
            SetState_0052F570(0);
        done:
            if (m)
                m->Release();
        }
        else
        {
            SetState_0052F570(0);
            return true;
        }
        }
        else
        {
            SetState_0052F570(0);
            return true;
        }
    }
    return true;
}
#pragma code_seg()
