#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#pragma intrinsic(sqrt)
struct IV3_0055A8B0 { int x, y, z; };
struct G1002j_Car_0055A8B0;
struct G1002j_Fac_0055A8B0 { V4 V4 V4 V1 V1 V1 virtual G1002j_Car_0055A8B0* Create(int, cS3DVector3*, int, struct IV3_0055A8B0*, int, unsigned char, int); };
struct G1002j_Vec_0055A8B0 { G1002j_Car_0055A8B0** b; G1002j_Car_0055A8B0** e; G1002j_Car_0055A8B0** c; bool empty() const { return b == e; } unsigned size() const { return e - b; } G1002j_Car_0055A8B0*& back() { return *(e - 1); } void push_back(G1002j_Car_0055A8B0* const&); };
struct G1002j_Car_0055A8B0 {
    virtual bool QI(unsigned, void**); virtual void AddRef(); virtual void Release();
    V4 V4 V4 V1 virtual void SetPos(cS3DVector3*, cS3DVector3*); virtual float GetLength();
    V4 V4 V4 virtual void SetFlags(int, int); V16 V1 V1 virtual void SetLeader(G1002j_Car_0055A8B0*);
    V1 V1 virtual void S52(int, int, float, int, int, int, int); V4 V1 V1 virtual int S59_0055A8B0();
    V64 V4 V4 virtual void Set210(int, int, int, int); V16 V16 V1 V1 V1 V4 V1 V1 virtual G1002j_Fac_0055A8B0* GetFactory_0055A8B0();
    char pad_u1[0x54]; cS3DVector3 f58; char pad_0x64[0x84 - 0x64]; int f84; char pad_u2[8]; unsigned char f90;
    char pad_0x91[0x2bc - 0x91]; cS3DVector3 pos; int f2c8; int type; G1002j_Vec_0055A8B0 cars; cS3DVector3 hitch; int f2e8; int f2ec;
    bool AddCarAtEnd();
};
struct G1002j_Ref_0055A8B0 {
    G1002j_Car_0055A8B0* p;
    G1002j_Ref_0055A8B0() : p(0) {}
    ~G1002j_Ref_0055A8B0() { if (p) p->Release(); }
    void** AsPPVoid() { if (p) { G1002j_Car_0055A8B0* t = p; p = 0; t->Release(); } return (void**)&p; }
    G1002j_Car_0055A8B0* operator->() { return p; }
    operator bool() const { return p != 0; }
};
#pragma code_seg(".text$0055A8B0")
bool G1002j_Car_0055A8B0::AddCarAtEnd()
{
    G1002j_Ref_0055A8B0 car;
    G1002j_Car_0055A8B0* last;
    if (cars.empty())
        last = this;
    else
        last = cars.back();
    float len = last->GetLength();
    cS3DVector3 p(last->pos);
    float d = (p - hitch).Length() - len * 0.5f;
    if (d >= len + len)
    {
        G1002j_Fac_0055A8B0* f = GetFactory_0055A8B0();
        if (f)
        {
            int t = type;
            if (t)
            {
                if (t == 0x4203 && cars.e - cars.b == f2c8 - 1)
                    t = 0x421a;
                IV3_0055A8B0 z;
                z.x = 0;
                z.y = 0;
                z.z = 0;
                G1002j_Car_0055A8B0* o = f->Create(t, &hitch, f84, &z, 0, f90, 0);
                if (o)
                {
                    if (!o->QI(0x4a416254, car.AsPPVoid()))
                    {
                        if (car.p) { G1002j_Car_0055A8B0* q = car.p; car.p = 0; if (q) q->Release(); }
                    }
                }
                if (car.p)
                {
                    car->SetFlags(2, 0);
                    car->SetLeader(last);
                    car->SetPos(&hitch, &last->f58);
                    car->Set210(f2e8, f2ec, 0, 1);
                    G1002j_Car_0055A8B0* tmp = car.p;
                    cars.push_back(tmp);
                    car->AddRef();
                    if (S59_0055A8B0() == 0x10)
                        car->S52(0x10, 0, -1.0f, 0, 0, 0, 0);
                }
            }
        }
    }
    return car.p != 0;
}
// submitted: e1-a; model claude-opus-5-5
