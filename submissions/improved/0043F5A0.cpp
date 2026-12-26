//@@block 0043F5A0
class X_43F;
extern X_43F *DAT_00b20e88;
// Classic singleton base: the offset between T and its Singleton<T> base is
// computed on integers, so no null check is made.
template <class T> struct Singleton_43F {
    Singleton_43F() {
        int offset = (int)(T *)1 - (int)(Singleton_43F<T> *)(T *)1;
        DAT_00b20e88 = (T *)((int)this + offset);
    }
};
struct J0_43F { virtual void j0(); };
struct J1_43F { virtual void j1(); };
struct J2_43F { virtual void j2(); };
struct J3_43F { virtual void j3(); };
struct B1_43F {
    B1_43F() {}
    virtual void b1();
};
struct U_43F {
    U_43F();
    virtual bool QueryInterface(unsigned riid, void **pp);
    virtual unsigned AddRef();
    virtual unsigned Release();
    virtual ~U_43F();
    unsigned rc;
};
struct W30_43F { int a, b, c, d, e; W30_43F() : a(0), b(0), c(0), d(0), e(0) {} };

class X_43F : public J0_43F, public J1_43F, public J2_43F, public J3_43F, public Singleton_43F<X_43F>, public B1_43F, public U_43F {
public:
    char c1c, c1d, c1e, c1f;
    int n20;
    int n24, n28;
    char c2c, c2d;
    W30_43F w30;
    X_43F();
    virtual void j0();
    virtual void j1();
    virtual void j2();
    virtual void j3();
    virtual void b1();
    virtual bool QueryInterface(unsigned riid, void **pp);
    virtual unsigned AddRef();
    virtual unsigned Release();
};
#pragma code_seg(".text$0043F5A0")
X_43F::X_43F() : c1c(0), c1d(0), c1e(0), c1f(0), n20(0), n24(-1), n28(3), c2c(0), c2d(0)
{
}
#pragma code_seg()

// submitted: alfrothull; model claude-opus-5-6
// improves: 0043F5A0
