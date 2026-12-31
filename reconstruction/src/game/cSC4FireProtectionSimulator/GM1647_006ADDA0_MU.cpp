//@@block 006ADDA0
#include "SC4Point.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4  V1 V1 V1
typedef unsigned int uint;
void rzfree_006ADDA0(void* p);
struct PVec_006ADDA0 { SC4Point<float>* b; SC4Point<float>* e; SC4Point<float>* c; void Insert(SC4Point<float>* pos, const SC4Point<float>* v, char* tag, int a, int d); };
struct Key3_006ADDA0 { uint a, b, c;  };
struct Curve_006ADDA0 {
    char pad_0xad[0x10];
    void Set(PVec_006ADDA0* v);
    char Load(Key3_006ADDA0* k, uint id);
};
struct Props_006ADDA0;
struct Res_006ADDA0 { V1  V1 virtual void Release(); V4 V1 virtual Props_006ADDA0* Get(); };
struct Mgr_006ADDA0 { V1 V1 V1 virtual bool Open(Key3_006ADDA0* k, uint id, Res_006ADDA0** out, bool a, int b); };
extern Mgr_006ADDA0* gMgr_006ADDA0;
void PropF_006ADDA0(Props_006ADDA0* p, uint id, float* out);
void PropF2_006ADDA0(Props_006ADDA0* p, uint id, float* out);
void PropI_006ADDA0(Props_006ADDA0* p, uint id, int* out);
struct Fire_006ADDA0 {
    char pad_u1[0x34];
    int m34, m38;
    char pad_0x3c[0xd4 - 0x3c];
    Curve_006ADDA0 a;
    float e4, e8, ec;
    Curve_006ADDA0 b;
    float m100;
    int m104;
    void ReadTunables();
};
#pragma code_seg(".text$006ADDA0")
void Fire_006ADDA0::ReadTunables()
{
    Res_006ADDA0 *res;
    PVec_006ADDA0 v1;
    PVec_006ADDA0 v2;
    {
        SC4Point<float> pt;
        char tag;
        m34 = 2;
        m38 = 0x32;
        v1.b = 0;
        v1.e = 0;
        v1.c = 0;
        pt.x = 0.0f;
        pt.y = 0.0f;
        v1.Insert(0, &pt, &tag, 1, 1);
        pt.x = 100.0f;
        pt.y = 100.0f;
        if (v1.e != v1.c)
        {
            SC4Point<float>* q = v1.e;
            if (q != 0)
            {
                q->x = 100.0f;
                q->y = 100.0f;
            }
            v1.e++;
        }
        else
        {
            v1.Insert(v1.e, &pt, &tag, 1, 1);
        }
        pt.x = 120.0f;
        pt.y = 110.0f;
        if (v1.e != v1.c)
        {
            SC4Point<float>* q = v1.e;
            if (q != 0)
            {
                q->x = 120.0f;
                q->y = 110.0f;
            }
            v1.e++;
        }
        else
        {
            v1.Insert(v1.e, &pt, &tag, 1, 1);
        }
        (&a)->Set(&v1);
        *(&e4) = 1.2f;
        *(&e8) = 0.5f;
        *(&ec) = 0.9f;
        *(&m100) = 0.8f;
        v2.b = 0;
        v2.e = 0;
        v2.c = 0;
        pt.x = 0.0f;
        pt.y = 20.0f;
        v2.Insert(0, &pt, &tag, 1, 1);
        pt.x = 100.0f;
        pt.y = 100.0f;
        if (v2.e != v2.c)
        {
            SC4Point<float>* q = v2.e;
            if (q != 0)
            {
                q->x = 100.0f;
                q->y = 100.0f;
            }
            v2.e++;
        }
        else
        {
            v2.Insert(v2.e, &pt, &tag, 1, 1);
        }
    }
    Curve_006ADDA0* cb = &b;
    cb->Set(&v2);
    int* p104 = &m104;
    *p104 = 0x3c;
    {
        Key3_006ADDA0 k;
        k.a = 0x6534284a;
        k.b = 0xe7e2c2db;
        k.c = 0x68f5524a;
        if (gMgr_006ADDA0->Open(&k, 0xa52160f5, &res, 0, 0))
        {
            Props_006ADDA0* pr = res->Get();
            cb->Load(&k, 0x29233e98);
            (&a)->Load(&k, 0x29233e8d);
            PropF_006ADDA0(pr, 0x29233e8f, (&e4));
            PropF2_006ADDA0(pr, 0x29233e94, (&e8));
            PropF_006ADDA0(pr, 0x29233e96, (&ec));
            PropF2_006ADDA0(pr, 0x69b425db, (&m100));
            PropI_006ADDA0(pr, 0x29233e95, p104);
            res->Release();
        }
    }
    if (v2.b != 0)
    {
        rzfree_006ADDA0(v2.b);
    }
    if (v1.b != 0)
    {
        rzfree_006ADDA0(v1.b);
    }
}
#pragma code_seg()


