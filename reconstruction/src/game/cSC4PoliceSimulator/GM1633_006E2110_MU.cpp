//@@block 006E2110
#include <vector>
#include "SC4Point.h"
#define PQ_(a,b) a##b
#define PQ(a,b) PQ_(a,b)
#define P1 virtual void PQ(pslot,__COUNTER__)();
#define P4 P1 P1 P1 P1
#define P16 P4 P4 P4 P4
struct PKey_006E2110 { unsigned t; unsigned g; unsigned i; };
struct PVal_006E2110 { P4 virtual unsigned Count(); P16 P16 P16 P16 P16 P16 P4 P4 P1 P1 virtual float* Data(); };
struct PProp_006E2110 { P4 P1 virtual PVal_006E2110* Value(); };
struct PHolder_006E2110 { P4 P4 P1 virtual PProp_006E2110* Get(unsigned); };
struct PObj_006E2110 { P1 P1 virtual void Release(); P4 virtual PHolder_006E2110* Props(); };
struct PRes_006E2110 { P1 P1 P1 virtual char Find(PKey_006E2110*, unsigned, PObj_006E2110**, int, int); };
struct PCurve_006E2110 {
    char d[0x10];
    void SetData(const std::vector<SC4Point<float> >&);
    char SetData(PKey_006E2110*, unsigned);
};
char FUN_005fdac0_006E2110(PHolder_006E2110*, unsigned, float*);
char FUN_005fd450_006E2110(PHolder_006E2110*, unsigned, int*);
extern PRes_006E2110* DAT_00b43ca8_006E2110;
struct PSim_006E2110 {
    char pad_u1[0x34];
    int m34;
    int m38;
    char pad_0x3c[0xfc - 0x3c];
    float mfc;
    PCurve_006E2110 m100;
    PCurve_006E2110 m110;
    float m120;
    float m124;
    float m128;
    int m12c;
    float m130;
    PCurve_006E2110 m134;
    int m144;
    PCurve_006E2110 m148;
    float m158;
    float m15c;
    float m160;
    void ReadTunables();
};
#pragma code_seg(".text$006E2110")
void PSim_006E2110::ReadTunables()
{
    m34 = 2;
    m38 = 0x28;
    mfc = 1.1f;
    std::vector<SC4Point<float> > v;
    v.push_back(SC4Point<float>(0.0f, 0.0f));
    v.push_back(SC4Point<float>(100.0f, 100.0f));
    v.push_back(SC4Point<float>(120.0f, 110.0f));
    m100.SetData(v);
    m110.SetData(v);
    m120 = 1.2f;
    m124 = 0.01f;
    m128 = 0.5f;
    m12c = 10;
    m130 = 0.9f;
    m144 = 16;
    {
        std::vector<SC4Point<float> > w;
        w.push_back(SC4Point<float>(0.0f, 20.0f));
        w.push_back(SC4Point<float>(100.0f, 100.0f));
        m134.SetData(w);
    }
    {
        std::vector<SC4Point<float> > w;
        w.push_back(SC4Point<float>(0.0f, 20.0f));
        w.push_back(SC4Point<float>(100.0f, 100.0f));
        m148.SetData(w);
    }
    m160 = 0.5f;
    m158 = 1.0f;
    m15c = 5.0f;
    PKey_006E2110 key;
    key.t = 0x6534284a;
    key.g = 0xe7e2c2db;
    key.i = 0x28dfcf89;
    PObj_006E2110* obj;
    if (DAT_00b43ca8_006E2110->Find(&key, 0xa52160f5, &obj, 0, 0))
    {
        PHolder_006E2110* props = obj->Props();
        FUN_005fdac0_006E2110(props, 0x68ddae92, &mfc);
        m100.SetData(&key, 0x68ddae93);
        m110.SetData(&key, 0x68ddaea0);
        FUN_005fdac0_006E2110(props, 0x68ddae95, &m120);
        FUN_005fdac0_006E2110(props, 0x68ddae97, &m124);
        FUN_005fdac0_006E2110(props, 0x68ddae9a, &m128);
        FUN_005fd450_006E2110(props, 0x68ddae9b, &m12c);
        FUN_005fdac0_006E2110(props, 0x68ddae9c, &m130);
        FUN_005fd450_006E2110(props, 0x68ddae9f, &m144);
        m134.SetData(&key, 0x68ddae9e);
        m148.SetData(&key, 0xea614f63);
        PProp_006E2110* pr = props->Get(0xea614f64);
        if (pr)
        {
            PVal_006E2110* val = pr->Value();
            float* d = val->Data();
            if (val->Count() >= 2)
            {
                m158 = d[0] * 0.01f;
                m15c = d[1] * 0.01f;
            }
        }
        FUN_005fdac0_006E2110(props, 0xea614f65, &m160);
        obj->Release();
    }
}
#pragma code_seg()






















