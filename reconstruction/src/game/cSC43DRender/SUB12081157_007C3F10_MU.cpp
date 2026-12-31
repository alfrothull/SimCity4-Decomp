#include "cS3DVector3.h"

struct Obj_7C3F10_007C3F10 { virtual void v0_007C3F10(); virtual void v1_007C3F10(); virtual void v2_007C3F10(); virtual void v3(); virtual void v4(); virtual void v5_007C3F10(); virtual void v6_007C3F10(); virtual void v7_007C3F10(); virtual void Get(void *); };
struct X { cS3DVector3 s; cS3DVector3 t; };
struct S_7C3F10_007C3F10 {
    void G_7c1b30_007C3F10(cS3DVector3 *, cS3DVector3 *, int, int);
    void F(Obj_7C3F10_007C3F10 *o, int a, int b);
};
#pragma code_seg(".text$007C3F10")
void S_7C3F10_007C3F10::F(Obj_7C3F10_007C3F10 *o, int a, int b)
{
    X x;
    x.s.x = 1.0f; x.s.y = 1.0f; x.s.z = 1.0f;
    x.t.x = 0; x.t.y = 0; x.t.z = 0;
    o->Get(&x);
    G_7c1b30_007C3F10(&x.s, &x.t, a, b);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
