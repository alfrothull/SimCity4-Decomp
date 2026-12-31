//@@block 005B09D0
#include "cS3DVector3.h"

struct St5B_005B09D0 {
    virtual void v0_005B09D0(); virtual void v1_005B09D0(); virtual void v2_005B09D0(); virtual void v3(); virtual void v4(); virtual void v5_005B09D0();
    virtual void v6_005B09D0(); virtual void v7_005B09D0(); virtual void v8_005B09D0();
    virtual bool ReadCount(unsigned &n);
    virtual void v10_005B09D0(); virtual void v11_005B09D0();
    virtual bool ReadUint32(unsigned &n);
};
extern float DAT_00b22d54_005B09D0;
St5B_005B09D0 *__cdecl FUN_005da550_005B09D0(St5B_005B09D0 *s, cS3DVector3 *v);
struct E5B1_005B09D0 { cS3DVector3 a; cS3DVector3 b; unsigned c; unsigned d; };
struct Vec5B1_005B09D0 { E5B1_005B09D0 *b, *e, *c; void FUN_005b08a0(unsigned n); };
#pragma code_seg(".text$005B09D0")
St5B_005B09D0 *__cdecl FUN_005b09d0_005B09D0(St5B_005B09D0 *s, Vec5B1_005B09D0 *v)
{
    unsigned n;
    s->ReadCount(n);
    v->FUN_005b08a0(n);
    for (unsigned i = 0; i < n; i++)
    {
        E5B1_005B09D0 *e = &v->b[i];
        FUN_005da550_005B09D0(s, &e->a);
        FUN_005da550_005B09D0(s, &e->b);
        s->ReadUint32(e->c);
        s->ReadUint32(e->d);
    }
    return s;
}
#pragma code_seg()


