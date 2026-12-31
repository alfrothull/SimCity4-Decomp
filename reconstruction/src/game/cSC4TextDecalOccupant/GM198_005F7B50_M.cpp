#include <math.h>
#include "cS3DVector3.h"

struct G198T_005F7B50 {  virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void m48(int id, cS3DVector3 *c); };
struct G198_005F7B50 {
    char pad_0xad[0x84];
    int m84;
    int m88;
    char m8c;
    char pad_0x8d[0x9c - 0x8d];
    cS3DVector3 c9c;
    char pad_0xa8[0xb4 - 0xa8];
    G198T_005F7B50 *mb4;
    G198T_005F7B50 *mb8;
    void FUN_005f7810();
    void SetTextColor(cS3DVector3 v);
};
#pragma code_seg(".text$005F7B50")
void G198_005F7B50::SetTextColor(cS3DVector3 v)
{
    cS3DVector3 *p = &c9c;
    if (!(fabs(v.x - c9c.x) < 0.0001f) || !(fabs(v.y - p->y) < 0.0001f) || !(fabs(v.z - p->z) < 0.0001f)) {
        p->x = v.x; p->y = v.y; p->z = v.z;
        if (m8c) {
            if (m84 != -1) mb4->m48(m84, p);
            if (m88 != -1) mb8->m48(m88, p);
        } else {
            FUN_005f7810();
        }
    }
}
#pragma code_seg()


