#include <list>
#include <algorithm>
#define D4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();
#define D16(n) D4(n##0) D4(n##1) D4(n##2) D4(n##3)
struct G183_O3_006F94F0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual unsigned Count();
    D16(p) D16(q) D16(r) D16(s) D16(t) D16(u) D4(w)
    virtual int *Data();
};
struct G183_O2_006F94F0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual G183_O3_006F94F0 *Get();
};
struct G183_O1_006F94F0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual G183_O2_006F94F0 *Find(int c);
};
struct G183_A_006F94F0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual G183_O1_006F94F0 *Get();
};
struct G183_B_006F94F0 { char pad[0x2c]; std::list<int> ordinances; };
inline bool Contains(const std::list<int> &values, const int &value) { return std::find(values.begin(), values.end(), value) != values.end(); }
struct G183_C_006F94F0 {
    static bool __stdcall F(G183_A_006F94F0 *a, G183_B_006F94F0 *b, int c);
};
#pragma code_seg(".text$006F94F0")
bool __stdcall G183_C_006F94F0::F(G183_A_006F94F0 *a, G183_B_006F94F0 *b, int c)
{
    G183_O1_006F94F0 *o1 = a->Get();
    if (!b->ordinances.empty()) {
        G183_O2_006F94F0 *o2 = o1->Find(c);
        if (o2) {
            G183_O3_006F94F0 *o3 = o2->Get();
            int *arr = o3->Data();
            for (unsigned i = 0; i < o3->Count(); i++) {
                if (Contains(b->ordinances, arr[i]))
                    return true;
            }
            return false;
        }
        return false;
    }
    return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 006F94F0
// cleaner: real std::list<int> member with empty() and std::find in an inline helper instead of hand-written list nodes; generated vtable types removed
