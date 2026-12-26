#include <list>
//@@block 00583C10
struct S583_T { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void V6c(int a,int b,void*p);  };
struct S583_O { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void V28(void*p); virtual void d11(); virtual void V30(int a,int b); virtual void d13(); virtual void d14(); virtual void V3c(void*p); virtual void V40(void*p);  };
struct S583_I { int a, b; };
struct S583_N { S583_I *i; S583_O *o; int pad2[4]; int pos[3]; };
struct S583_A { float a, b, c; S583_A() {} S583_A(float x, float y, float z) { a = x; b = y; c = z; } };
struct S583_B { unsigned char f; char fp[3]; float x, y, z, w; };
extern S583_T *DAT_00b43cf8;
extern float DAT_00b22c34;
struct SC4DrawContext { void ResetShade(); };
struct S583 {
    int pad[4]; std::list<S583_N> h;
    bool F(SC4DrawContext *p);
};
#pragma code_seg(".text$00583C10")
bool S583::F(SC4DrawContext *p)
{
    S583_T *t = DAT_00b43cf8;
    for (std::list<S583_N>::iterator n = h.begin(), e = h.end(); n != e; ++n)
    {
        S583_I *i = n->i;
        if (i)
        {
            S583_A a(DAT_00b22c34, DAT_00b22c34, DAT_00b22c34);
            t->V6c(i->a, i->b, &a);
            if (n->o)
            {
                S583_B b;
                n->o->V3c(&b);
                n->o->V28(n->pos);
                b.f &= 0xfffffffd;
                b.w = 255.0f;
                b.x = 1.0f;
                b.y = 1.0f;
                b.z = 1.0f;
                n->o->V40(&b);
                n->o->V30((int)p, 0);
            }
        }
    }
    p->ResetShade();
    return true;
}
#pragma code_seg()


// submitted: alfrothull; model claude-opus-5-6
// improves: 00583C10
