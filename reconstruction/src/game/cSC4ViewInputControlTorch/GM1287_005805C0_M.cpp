#include "cRZTimer.h"
//@@block 005805C0
#include "cRZRandom.h"

extern int G324;
struct cSC4ViewInputControl324 { cSC4ViewInputControl324(); virtual void f0(); int pad[9]; };
struct B324 { virtual void g0(); };
struct V324 { int x, y, z; V324() : x(G324), y(G324), z(G324) {} };
struct P324 { void *p; P324() : p(0) {} };
struct S324f : cSC4ViewInputControl324, B324 {
    P324 a, b;
    V324 v;
    int c, d;
    cRZRandom rnd;
    char flag;
    cRZTimer timer;
    S324f();
    virtual void f0(); virtual void g0();
};
#pragma code_seg(".text$005805C0")
S324f::S324f() : c(0), d(0), rnd(-1), flag(0), timer(4)
{
}
#pragma code_seg()
