//@@block 00533410
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Nd_00533410 { Nd_00533410 *next; Nd_00533410 *prev; };
struct LS_00533410 { Nd_00533410 *head; void FUN_00413fe0(); };
struct V3c_00533410 : cS3DVector3 { __forceinline V3c_00533410(const float &a, const float &b, const float &c) { x = a; y = b; z = c; } };
struct X { V1 V1 virtual void f8(); V4 V4 V4 V1 virtual int f40(); };
struct Cnt { virtual void qi(unsigned, void *); V1 virtual void f8(); V4 V4 virtual X *f2c(); };
struct Ob_00533410 { virtual void qi(unsigned, void *); };
struct Tbl_00533410 { V4 V1 V1 V1 virtual Ob_00533410 *f1c(unsigned); };
struct Mgr_00533410 { V1 virtual void f4(); virtual void f8(); V16 V16 V1 virtual char f90(LS_00533410 *, cS3DVector3 *, cS3DVector3 *, int, int); V4 V4 V1 V1 V1 virtual void fc0(LS_00533410 *); };
struct Sim_00533410 { V16 V16 V1 V1 virtual Mgr_00533410 *f88(); V16 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V4 V1 V1 virtual Tbl_00533410 *f120(); };
struct Al_00533410 { V1 V1 V1 virtual Nd_00533410 *fc(unsigned); };
struct Fac_00533410 { V4 V1 virtual void f14(unsigned, unsigned, void *); };
struct AP_00533410 { Al_00533410 *p; void FUN_00411870(); };
extern Sim_00533410 *DAT_00b43cec_00533410;
extern float DAT_00b22818_00533410;
extern Al_00533410 *DAT_00b207e4_00533410;
Fac_00533410 *__cdecl FUN_008793ec_00533410();
struct S533_00533410 {
    V4 V1 V1 V1 virtual void f1c(cS3DVector3 *);
    V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V64 V64 V1 virtual float f304_00533410();
    void F(int *a, int *b);
};
#pragma code_seg(".text$00533410")
void S533_00533410::F(int *a, int *b)
{
    Cnt *p;
    *a = 0;
    p = 0;
    Ob_00533410 *o = DAT_00b43cec_00533410->f120()->f1c(0x621cda33);
    if (o)
    {
        o->qi(0x49b43f57, &p);
        if (p)
        {
            X *x = p->f2c();
            if (x)
            {
                *a = x->f40();
                x->f8();
            }
            p->f8();
        }
    }
    *b = 0;
    V3c_00533410 pos(DAT_00b22818_00533410, DAT_00b22818_00533410, DAT_00b22818_00533410);
    LS_00533410 list;
    list.head = 0;
    if (!DAT_00b207e4_00533410)
    {
        AP_00533410 tmp;
        tmp.p = DAT_00b207e4_00533410;
        Fac_00533410 *f = FUN_008793ec_00533410();
        if (f)
        {
            f->f14(0x3ae4bea3, 0x3ae4beab, &tmp);
        }
        DAT_00b207e4_00533410 = tmp.p;
        tmp.FUN_00411870();
    }
    Nd_00533410 *n = DAT_00b207e4_00533410->fc(0xc);
    n->next = n;
    n->prev = n;
    list.head = n;
    float r = f304_00533410();
    f1c(&pos);
    cS3DVector3 mn, mx;
    mn.x = pos.x - r;
    *(int *)&mn.y = 0xff7fffff;
    *(int *)&mx.y = 0x7f7fffff;
    mn.z = pos.z - r;
    mx.x = pos.x + r;
    mx.z = pos.z + r;
    Mgr_00533410 *m = DAT_00b43cec_00533410->f88();
    if (m)
    {
        m->f4();
    }
    int a_191 = *(int *)((char *)this + 0x2d8);
    if (m->f90(&list, &mn, &mx, a_191, -1))
    {
        Nd_00533410 *h = list.head;
        Nd_00533410 *c = h->next;
        int cnt = 0;
        while (c != h)
        {
            c = c->next;
            cnt++;
        }
        *b = cnt;
        m->fc0(&list);
    }
    m->f8();
    list.FUN_00413fe0();
}
#pragma code_seg()


