//@@block 00510910
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#include <math.h>
#pragma intrinsic(sqrt)
#include "cS3DVector3.h"

struct Chk_00510910 { V16 V4 V1 V1 virtual char Test(unsigned); };
extern float DAT_00b21ba4_00510910;
struct M3_00510910 {
    cS3DVector3 r0, r1, r2;
    __forceinline M3_00510910() : r0(DAT_00b21ba4_00510910, DAT_00b21ba4_00510910, DAT_00b21ba4_00510910), r1(DAT_00b21ba4_00510910, DAT_00b21ba4_00510910, DAT_00b21ba4_00510910), r2(DAT_00b21ba4_00510910, DAT_00b21ba4_00510910, DAT_00b21ba4_00510910) {}
};
struct T3 {
    unsigned char b0; unsigned char b1; unsigned short pad;
    cS3DVector3 r0, r1, r2; cS3DVector3 p; float sc;
    __forceinline T3(const cS3DVector3 &pos) : p(pos.x, pos.y, pos.z)
    {
        r0.x = 1.0f; r1.x = 0.0f; r2.x = 0.0f;
        r0.y = 0.0f; r1.y = 1.0f; r2.y = 0.0f;
        r0.z = 0.0f; r1.z = 0.0f; r2.z = 1.0f;
        sc = 1.0f; b1 = 1; b0 = 1;
    }
    __forceinline void SetRot(const M3_00510910 &m) { r0 = m.r0; r1 = m.r1; r2 = m.r2; b1 |= 4; b0++; }
};
struct E {
    V1 V1 V1 virtual void Start(int);
    V4 virtual void SetT(T3*);
    V1 V1 V1 virtual void SetV(int, void*, int);
    virtual void SetU(int, void*, int);
};
struct Fx_00510910 { V4 V1 V1 V1 virtual void Make(const char*, E**); };
struct G_00510910 { virtual int Get(); };
struct I3_00510910 { V1 V1 V1 virtual void Start(int); };
struct Ent_00510910 { I3_00510910* a; char pad[0x38]; };
struct EV_00510910 {
    Ent_00510910* start; Ent_00510910* finish; Ent_00510910* eos;
    __forceinline EV_00510910() : start(0), finish(0), eos(0) {}
    void FUN_00510410_00510910();
    __forceinline ~EV_00510910() { FUN_00510410_00510910(); }
};
struct C18_00510910 { V1 virtual void Go(); char FUN_005e7cd0(EV_00510910*); };
void __cdecl FUN_0080bad0_00510910(cS3DVector3*, M3_00510910*);
extern const char* DAT_00b09958_00510910;
extern const char* DAT_00b0995c_00510910;
extern const char* DAT_00b09960_00510910;
extern Fx_00510910* DAT_00b43d1c_00510910;
struct Par_00510910 { char p[0x28]; E* e; };
struct Auto_00510910 {
    V16 V4 V4 V4 V1 V1 virtual void SetFlag(int,int);
    bool Add(Par_00510910* p);
    char pad_0x4[0x40 - 4]; cS3DVector3 pos40; char pad_0x4c[0x58 - 0x4c]; cS3DVector3 dir58;
    char pad_0x64[0x94 - 0x64]; float f94; char pad_0x98[0x110 - 0x98]; G_00510910** g110; G_00510910** g114;
};
#pragma code_seg(".text$00510910")
bool Auto_00510910::Add(Par_00510910* p)
{
    if (g110 != g114)
    {
        const char* nm = DAT_00b09958_00510910;
        Chk_00510910* ck = (Chk_00510910*)((char*)this + 4);
        if (ck->Test(0x4005))
        {
            nm = ck->Test(0x4236) ? DAT_00b09960_00510910 : DAT_00b0995c_00510910;
        }
        E** ef = &p->e;
        DAT_00b43d1c_00510910->Make(nm, ef);
        if (*ef != 0)
        {
            T3 T(pos40);
            M3_00510910 M;
            FUN_0080bad0_00510910(&dir58, &M);
            T.SetRot(M);
            (*ef)->SetT(&T);
            cS3DVector3 v = dir58;
            float l = v.x * v.x + v.y * v.y + v.z * v.z;
            if (l > 0.0f)
            {
                float k = f94 * 1500.0f;
                l = k / (float)sqrt(l);
                v.x *= l;
                v.y *= l;
                v.z *= l;
            }
            (*ef)->SetV(0xf, &v, 3);
            int val = g110[0]->Get();
            (*ef)->SetU(7, &val, 1);
            (*ef)->Start(0);
            SetFlag(0x10000, 1);
            SetFlag(0x2000, 1);
            SetFlag(0x2000000, 1);
            SetFlag(1, 0);
            C18_00510910* c = (C18_00510910*)((char*)this + 0x18c);
            EV_00510910 vec;
            if (c->FUN_005e7cd0(&vec))
            {
                c->Go();
                int n = vec.finish - vec.start;
                for (int i = 0; i < n; ++i)
                {
                    void* pr[2];
                    pr[0] = vec.start[i].a;
                    pr[1] = vec.start[i].pad;
                    vec.start[i].a->Start(0);
                    (*ef)->SetU(0x12, pr, 2);
                }
            }
        }
    }
    return p->e != 0;
}
#pragma code_seg()















