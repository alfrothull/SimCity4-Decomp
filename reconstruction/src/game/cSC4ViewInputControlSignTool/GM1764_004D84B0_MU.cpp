//@@block 004D84B0
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Ref_004D84B0 {
    virtual char QI(unsigned, Ref_004D84B0**);
    virtual void AddRef();
    virtual void Release();
    virtual Ref_004D84B0* f3();
    V4 V1 virtual void f9(cS3DVector3*);
};
struct AR_004D84B0 { Ref_004D84B0 *p; AR_004D84B0() : p(0) {} ~AR_004D84B0() { if (p) p->Release(); } Ref_004D84B0 **PP() { if (p) { Ref_004D84B0 *t = p; p = 0; t->Release(); } return &p; } };
struct Filt_004D84B0 { void* v0; void* v1; int x; void FUN_005ea080(); };
struct View_004D84B0 {
    V16 V16 V16 V4 V4 V4 virtual char f60(int,int,cS3DVector3*,int,int);
    V4 virtual char f65(int,int,Ref_004D84B0*,Ref_004D84B0**);
};
extern View_004D84B0* DAT_00b43dd0_004D84B0;
extern float DAT_00b21920_004D84B0;
extern void* DAT_00a9293c_004D84B0;
extern void* DAT_00a92924_004D84B0;
void* __cdecl FUN_005e55e0_004D84B0(unsigned);
struct Tool_004D84B0 {
    char pad_u1[0x2c];
    int state;
    Ref_004D84B0* sel;
    int ox, oy;
    void FUN_004d7fc0_004D84B0(Ref_004D84B0*);
    char OnMouseMove(int,int,int);
};
#pragma code_seg(".text$004D84B0")
char Tool_004D84B0::OnMouseMove(int a1, int a2, int a3)
{
    if (state == 1 && sel != 0)
    {
        state = 2;
    }
    if (state == 2 && DAT_00b43dd0_004D84B0 != 0)
    {
        cS3DVector3 pos(DAT_00b21920_004D84B0, DAT_00b21920_004D84B0, DAT_00b21920_004D84B0);
        if (DAT_00b43dd0_004D84B0->f60(ox + a1, oy + a2, &pos, 0, 1))
        {
            if (sel != 0)
            {
                sel->f3()->f9(&pos);
            }
        }
    }
    if (state == 0)
    {
        View_004D84B0* v = DAT_00b43dd0_004D84B0;
        Filt_004D84B0* f = (Filt_004D84B0*)FUN_005e55e0_004D84B0(0xc);
        Ref_004D84B0* flt;
        if (f != 0)
        {
            f->FUN_005ea080();
            f->v0 = &DAT_00a9293c_004D84B0;
            f->v1 = &DAT_00a92924_004D84B0;
            flt = (Ref_004D84B0*)f;
        }
        else
            flt = 0;
        if (flt)
            flt->AddRef();
        Ref_004D84B0* out = 0;
        if (v->f65(a1, a2, flt, &out))
        {
            if (out && out->f3())
            {
                AR_004D84B0 iface;
                Ref_004D84B0* obj = out->f3();
                if (obj->QI(0x4b44fbe2, iface.PP()))
                    FUN_004d7fc0_004D84B0(iface.p);
            }
        }
        else
            FUN_004d7fc0_004D84B0(0);
        if (out)
            out->Release();
        if (flt)
            flt->Release();
    }
    return 1;
}
#pragma code_seg()


