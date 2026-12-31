#include <vector>
#include "SC4Point.h"

//@@block 0057E3D0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
typedef unsigned int u32_0057E3D0;
int __cdecl FUN_005fd480_0057E3D0(void*, u32_0057E3D0, void*);
char __cdecl FUN_005ff510_0057E3D0(void*, u32_0057E3D0, void*);
char __cdecl FUN_005fd3c0_0057E3D0(void*, u32_0057E3D0, void*);

struct E20_0057E3D0 { int a[5]; };
struct Curve_0057E3D0 {
    E20_0057E3D0* b; E20_0057E3D0* e; E20_0057E3D0* c;
    char Load(const void* key, u32_0057E3D0 id);
    long Set(std::vector<SC4Point<float> >* v);
    __forceinline int size() { return e - b; }
};
struct IRes_0057E3D0 { V1 V1 virtual void Release(); V4 virtual void* Holder(); };
struct IResMgr_0057E3D0 { V1 V1 V1 virtual bool Get(const void* key, u32_0057E3D0 iid, IRes_0057E3D0** out, int a, int b); };
extern IResMgr_0057E3D0* DAT_00b43ca8_0057E3D0;
struct Key { u32_0057E3D0 a, b, c; };
struct cSC4DisasterInstanceRiot_0057E3D0 {
    char pad_0xad[0x4c];
    int m4c, m50, m54;
    std::vector<unsigned long> m58;
    Curve_0057E3D0 m64;
    int pad70;
    int m74;
    void ReadTuningParameters();
};
#pragma code_seg(".text$0057E3D0")
void cSC4DisasterInstanceRiot_0057E3D0::ReadTuningParameters()
{
    m4c = 6;
    m50 = 0x1e;
    m54 = 3;
    IRes_0057E3D0* res;
    Key key;
    key.a = 0x6534284a;
    key.b = 0x29b6c670;
    key.c = 0x4a38206d;
    m58.clear();
    
    {
        m58.push_back(0);
        m58.push_back(1);
        m58.push_back(0);
        m58.push_back(1);
        m58.push_back(0);
        m58.push_back(0);
    }
    {
        const void* a_168 = &key;
        if (DAT_00b43ca8_0057E3D0->Get(a_168, 0xa52160f5, &res, 0, 0))
        {
            void* h = res->Holder();
            FUN_005fd480_0057E3D0(h, 0xea400620, (&m4c));
            FUN_005fd480_0057E3D0(h, 0xea400621, &m50);
            FUN_005fd480_0057E3D0(h, 0xea400622, &m54);
            FUN_005ff510_0057E3D0(h, 0xea400623, &m58);
            FUN_005fd3c0_0057E3D0(h, 0xca821b8c, &m74);
            (&m64)->Load(&key, 0xea400624);
            if ((&m64)->size() == 0)
            {
                std::vector<SC4Point<float> > pts;
                pts.push_back(SC4Point<float>(0.0f, 0.0f));
                pts.push_back(SC4Point<float>(64.0f, 0.0f));
                pts.push_back(SC4Point<float>(65.0f, 1.0f));
                pts.push_back(SC4Point<float>(255.0f, 3.0f));
                (&m64)->Set(&pts);
            }
            res->Release();
        }
    }
}
#pragma code_seg()


// submitted: wave14-d; model claude-opus-5-5
