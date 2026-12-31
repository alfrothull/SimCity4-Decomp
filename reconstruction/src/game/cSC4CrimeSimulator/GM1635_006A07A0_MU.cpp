//@@block 006A07A0
#include <vector>
#include "SC4Point.h"
#define PQ_(a,b) a##b
#define PQ(a,b) PQ_(a,b)
#define P1 virtual void PQ(pslot,__COUNTER__)();
#define P4 P1 P1 P1 P1
struct PKey_006A07A0 { unsigned t; unsigned g; unsigned i; };
struct PHolder_006A07A0;
struct PObj_006A07A0 { P1 P1 virtual void Release(); P4 virtual PHolder_006A07A0* Props(); };
struct PRes_006A07A0 { P1 P1 P1 virtual char Find(PKey_006A07A0*, unsigned, PObj_006A07A0**, int, int); };
struct PCurve_006A07A0 {
    char d[0x10];
    void SetData(const std::vector<SC4Point<float> >&);
    char SetData(PKey_006A07A0*, unsigned);
};
char FUN_005fd450_006A07A0(PHolder_006A07A0*, unsigned, int*);
char FUN_005fd4f0_006A07A0(PHolder_006A07A0*, unsigned, float*);
extern PRes_006A07A0* DAT_00b43ca8_006A07A0;
struct CSim_006A07A0 {
    char pad_u1[0xd8];
    int md8;
    PCurve_006A07A0 mdc;
    PCurve_006A07A0 mec[3];
    PCurve_006A07A0 m11c[3];
    PCurve_006A07A0 m14c;
    PCurve_006A07A0 m15c;
    float m16c;
    float m170;
    void ReadTunables();
};
#pragma code_seg(".text$006A07A0")
void CSim_006A07A0::ReadTunables()
{
    md8 = 2;
    m16c = 0.5f;
    m170 = 1.0f;
    PKey_006A07A0 key;
    key.t = 0x6534284a;
    key.g = 0xe7e2c2db;
    key.i = 0xc8e8f6c5;
    PObj_006A07A0* obj;
    if (DAT_00b43ca8_006A07A0->Find(&key, 0xa52160f5, &obj, 0, 0))
    {
        PHolder_006A07A0* props = obj->Props();
        FUN_005fd450_006A07A0(props, 0x47e2c200, &md8);
        mdc.SetData(&key, 0x49a34301);
        FUN_005fd4f0_006A07A0(props, 0x8a0cbaac, &m16c);
        FUN_005fd4f0_006A07A0(props, 0x8a0cbaad, &m170);
        std::vector<SC4Point<float> > v1;
        v1.push_back(SC4Point<float>(0.0f, 0.1f));
        v1.push_back(SC4Point<float>(255.0f, 0.0f));
        std::vector<SC4Point<float> > v2;
        v2.push_back(SC4Point<float>(1.0f, 0.0f));
        v2.push_back(SC4Point<float>(2.0f, 0.1f));
        v2.push_back(SC4Point<float>(5.0f, 0.5f));
        for (int i = 0; i < 3; i++)
        {
            mec[i].SetData(v1);
            mec[i].SetData(&key, 0x8a0cbaa4 + i);
            m11c[i].SetData(v2);
            m11c[i].SetData(&key, 0x8a0cbaa7 + i);
        }
        std::vector<SC4Point<float> > v3;
        v3.push_back(SC4Point<float>(0.0f, 0.0f));
        v3.push_back(SC4Point<float>(1000000.0f, 50000.0f));
        m15c.SetData(v3);
        m15c.SetData(&key, 0x8a0cbaaa);
        std::vector<SC4Point<float> > v4;
        v4.push_back(SC4Point<float>(0.0f, 0.0f));
        v4.push_back(SC4Point<float>(255.0f, 1.0f));
        m14c.SetData(v4);
        m14c.SetData(&key, 0x8a0cbaab);
        obj->Release();
    }
}
#pragma code_seg()























