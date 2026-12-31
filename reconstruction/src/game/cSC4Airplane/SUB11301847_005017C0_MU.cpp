//@@block 005017C0
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define AT(T,o) (*(T*)((char*)this+(o)))
extern "C" bool FUN_0090cf63_005017C0(void*);
void* FUN_005e55e0_005017C0(unsigned);
extern void* DAT_00a80810_005017C0[];
extern void* DAT_00a949b8_005017C0[];
extern void* DAT_00a949a0_005017C0[];
extern char DAT_00b09904_005017C0[];
struct Str_005017C0 {
    void** vt; char* p; int a, b, c;
    void FUN_00408480(const char*);
    __forceinline void dtor() { char* q = p; vt = DAT_00a80810_005017C0; if (q) FUN_0090cf63_005017C0(q); }
};
struct IUnk_005017C0 { V1 virtual void AddRef(); virtual void Release(); };
struct RegMap_005017C0 {
    char* FUN_00662840(Str_005017C0*);
    char* end;
};
struct Eff_005017C0 { V1 V1 V1 virtual char* Get(); };
struct Eff2_005017C0 { V16 V1 V1 virtual Eff_005017C0* Get(); };
struct Mdl_005017C0 {
    V1 V1 V1 virtual Eff2_005017C0* GetA();
    V4 V4 V1 virtual void Set(Str_005017C0*, int);
};
struct Base4_005017C0 { V4 V1 virtual char IsInit(); V16 virtual char Has(int); };
struct TexSvc_005017C0 { V4 V1 V1 V1 virtual void Get(const char*, IUnk_005017C0**); };
extern TexSvc_005017C0* DAT_00b43d1c_005017C0;
struct TblE_005017C0 { const char* name; int a, b, c, d; };
extern TblE_005017C0 DAT_00b21b0c_005017C0[];
struct OccF_005017C0 { bool FUN_005ea080(); };
__forceinline void AssignRef_005017C0(IUnk_005017C0** slot, IUnk_005017C0* v) {
    IUnk_005017C0* old = *slot;
    if (v != old) {
        if (v) v->AddRef();
        *slot = v;
        if (old) old->Release();
    }
}
struct Plane_005017C0 {
    V4 V4 V4 V1 V1 virtual void SetPos(void*);
    V4 V4 V4 V4 V4 V1 V1 V1 V1 V1 V1 V1 virtual IUnk_005017C0* MakeFx_005017C0(Str_005017C0*);
    unsigned char Init();
    unsigned FUN_004fa770_005017C0();
    void FUN_004fcca0_005017C0();
    long FUN_004fc910_005017C0();
    float FUN_004ff840_005017C0();
    float FUN_004ffae0_005017C0();
    float FUN_004ffd80_005017C0();
};
#pragma code_seg(".text$005017C0")
unsigned char Plane_005017C0::Init()
{
    void **n;
    Base4_005017C0* b4 = (Base4_005017C0*)((char*)this + 4);
    {
        bool r_18;
        r_18 = 1;
        Str_005017C0 *a_41;
        Str_005017C0 c_86;
        if (!b4->IsInit())
        {
            cS3DVector3 saved;
            Str_005017C0 s;
            FUN_004fa770_005017C0();
            s.FUN_00408480("jetbomb");
            Mdl_005017C0* m = (Mdl_005017C0*)((char*)this + 0x18c);
            Str_005017C0 c_515 = s;
            m->Set(&s, 1);
            s.dtor();
            FUN_004fcca0_005017C0();
            FUN_004fc910_005017C0();
            AT(int, 0x1ec) = 3;
            saved = AT(cS3DVector3, 0x58);
            SetPos(DAT_00b09904_005017C0);
            AT(float, 0x28c) = FUN_004ff840_005017C0();
            AT(float, 0x290) = FUN_004ffae0_005017C0();
            AT(float, 0x294) = FUN_004ffd80_005017C0();
            AT(int, 0x1ec) = 0;
            void* a_159 = &saved;
            SetPos(a_159);
            if (AT(char, 0x348))
            {
                AT(cS3DVector3, 0x40) = AT(cS3DVector3, 0x34c);
            }
            else
            {
                AT(cS3DVector3, 0x34c) = AT(cS3DVector3, 0x40);
            }
            s.FUN_00408480("fx_00_planepropstill");
            Str_005017C0 c_17 = s;
            Str_005017C0* a_258 = &s;
            AssignRef_005017C0(&AT(IUnk_005017C0*, 0x208), MakeFx_005017C0(a_258));
            s.dtor();
            if (AT(IUnk_005017C0*, 0x208) == 0)
            {
                s.FUN_00408480("fx_00_fireplanepropstill");
                IUnk_005017C0** a_318 = &AT(IUnk_005017C0*, 0x208);
                Str_005017C0 c_393 = s;
                AssignRef_005017C0(a_318, MakeFx_005017C0(&s));
                s.dtor();
            }
            c_86 = s;
            s.FUN_00408480("fx_00_planeprop");
            a_41 = &s;
            IUnk_005017C0* a_19 = MakeFx_005017C0(a_41);
            AssignRef_005017C0(&AT(IUnk_005017C0*, 0x20c), a_19);
            s.dtor();
            if (0 == AT(IUnk_005017C0*, 0x20c))
            {
                s.FUN_00408480("fx_00_fireplaneprop");
                AssignRef_005017C0(&AT(IUnk_005017C0*, 0x20c), (MakeFx_005017C0(&s)));
                s.dtor();
            }
            AT(int, 0x218) = 0;
            AT(int, 0x21c) = 0;
            AT(int, 0x220) = 0;
            if (b4->Has(0x4311))
            {
                { Str_005017C0* ps = &s; ps->FUN_00408480("fx_00_skywriting"); }
                Eff2_005017C0* e2 = m->GetA();
                if (e2)
                {
                    Eff_005017C0* e = e2->Get();
                    if (e)
                    {
                        RegMap_005017C0* rm = (RegMap_005017C0*)(e->Get() + 0x18);
                        char* it = rm->FUN_00662840(&s);
                        if (it != rm->end)
                        {
                            int** v = (int**)(it + 0x24);
                            if (v != 0)
                            {
                                int* q = v[0];
                                if (q != v[1])
                                {
                                    AT(int, 0x218) = q[0];
                                    AT(int, 0x21c) = q[1];
                                    AT(int, 0x220) = q[2];
                                }
                            }
                        }
                    }
                }
                AT(int, 0x224) = 0;
                IUnk_005017C0** slot = &AT(IUnk_005017C0*, 0x214);
                TexSvc_005017C0* svc = DAT_00b43d1c_005017C0;
                {
                    IUnk_005017C0* o = *slot;
                    if (o != 0)
                    {
                        *slot = 0;
                        o->Release();
                    }
                }
                svc->Get(DAT_00b21b0c_005017C0[AT(int, 0x224)].name, slot);
            }
            else
            {
                s.FUN_00408480("fx_00_waterdrop");
                AssignRef_005017C0(&AT(IUnk_005017C0*, 0x214), MakeFx_005017C0(&s));
                void** *ps_vt = &s.vt;
                *ps_vt = DAT_00a80810_005017C0;
            }
            if (s.p)
            {
                FUN_0090cf63_005017C0(s.p);
            }
            {
                IUnk_005017C0** slot = &AT(IUnk_005017C0*, 0x210);
                TexSvc_005017C0* svc = DAT_00b43d1c_005017C0;
                IUnk_005017C0* o = *slot;
                if (!o == 0)
                {
                    *slot = 0;
                    o->Release();
                }
                TexSvc_005017C0* c_487 = svc;
                c_487->Get("aircraftindicate", slot);
            }
            n = (void**)FUN_005e55e0_005017C0(0xc);
            IUnk_005017C0* f;
            if (n != 0)
            {
                ((OccF_005017C0*)n)->FUN_005ea080();
                n[0] = DAT_00a949b8_005017C0;
                n[1] = DAT_00a949a0_005017C0;
                f = (IUnk_005017C0*)n;
            }
            else
            {
                f = 0;
            }
            IUnk_005017C0** a_234 = &AT(IUnk_005017C0*, 0x344);
            AssignRef_005017C0(a_234, f);
            r_18 = 1;
        }
        return r_18;
    }
}
#pragma code_seg()






// submitted: wave2-c; model claude-opus-5-5
