//@@block 0064AA40
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Xf2 { bool f0; bool f1; char pad_0xad[2]; float m[3][3]; float t[3]; float w; };
struct IEff { V1 V1 virtual void Release(); virtual void Start(int a); virtual void Stop(int a); virtual bool IsRunning(); V1 V1 virtual void SetXform(const Xf2* x); };
struct IEffMgr { V4 V1 V1 V1 virtual bool Create(const char* name, IEff** out); };
extern IEffMgr* g_eff_b43d1c;
struct EffRef {
    IEff* p;
    __forceinline IEff** AsPP() { if (p) { IEff* o = p; p = 0; o->Release(); } return &p; }
};
struct cSC4PowerPoleOccupant {
    char pad_0xad0[0xa0]; cS3DVector3 pos; char pad_0xac[0x112 - 0xac]; bool m112; char pad113; EffRef m114;
    void SetDistressed(bool d);
};
#pragma code_seg(".text$0064AA40")
void cSC4PowerPoleOccupant::SetDistressed(bool d)
{
    m112 = d;
    if (d) {
        IEffMgr* mgr;
        if (!m114.p && (mgr = g_eff_b43d1c, mgr->Create("powerpolezap", m114.AsPP()))) {
            Xf2 t;
            t.t[0] = pos.x; t.t[1] = pos.y; t.t[2] = pos.z;
            t.m[0][0] = 1.0f; t.m[1][0] = 0; t.m[2][0] = 0;
            t.m[0][1] = 0; t.m[1][1] = 1.0f; t.m[2][1] = 0;
            t.m[0][2] = 0; t.m[1][2] = 0; t.m[2][2] = 1.0f;
            t.w = 1.0f;
            t.f1 = true; t.f0 = true;
            m114.p->SetXform(&t);
            m114.p->Start(0);
        }
    } else {
        if (m114.p && m114.p->IsRunning()) m114.p->Stop(0);
        if (m114.p) {
            IEff* o = m114.p;
            m114.p = 0;
            o->Release();
        }
    }
}
#pragma code_seg()









