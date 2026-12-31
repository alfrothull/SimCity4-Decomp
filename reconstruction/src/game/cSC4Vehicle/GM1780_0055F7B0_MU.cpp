//@@block 0055F7B0
// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
#include "cS3DVector3.h"

template <class T> struct W_prmw_0055F7B0 { T v; W_prmw_0055F7B0() {} W_prmw_0055F7B0(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_0055F7B0 &operator=(T x) { v = x; return *this; } };
// ---- end generated types ----
#include <math.h>
struct G232Q_0055F7B0_0055F7B0 { char pad_0xad[0x47]; float f48; };
struct G232P_0055F7B0_0055F7B0 { char pad_0xad0[0x28]; W_prmw_0055F7B0<float> f28; float f2c; char pad_0x30[0x60 - 0x30]; unsigned f60; };
struct G232L_0055F7B0_0055F7B0 { W_prmw_0055F7B0<float> a; float b; int c; int d; float M_004FA960(); };
struct G232_0055F7B0_0055F7B0 {
    char pad_0xad0[0x58];
    float f58, f5c, f60;
    char pad_0x64[0x1a0 - 0x64];
    G232L_0055F7B0_0055F7B0 l;
    unsigned char M_0055F3F0_0055F7B0(G232P_0055F7B0_0055F7B0 *p, G232Q_0055F7B0_0055F7B0 *q);
    void F(cS3DVector3 v3, float t, G232P_0055F7B0_0055F7B0 *p, G232Q_0055F7B0_0055F7B0 *q);
};
#pragma code_seg(".text$0055F7B0")
void G232_0055F7B0_0055F7B0::F(cS3DVector3 v3, float t, G232P_0055F7B0_0055F7B0 *p, G232Q_0055F7B0_0055F7B0 *q)
{
    float v;
    t = t / q->f48;
    float len = (float)sqrt(v3.x * v3.x + v3.y * v3.y + v3.z * v3.z);
    if (len > 0.01f || t > 2.0f)
    {
        p->f60 = (unsigned)(t < 5.0f ? (len - 0.01f) * 2000.0f + p->f60 : t * ((len - 0.01f) * 2000.0f) + p->f60);
    }
    M_0055F3F0_0055F7B0(p, q);
    G232L_0055F7B0_0055F7B0 *pl;
    pl = &l;
    {
        float r = pl->M_004FA960();
        const float c_123 = 0.0f;
        t = (v3.x * f58 + v3.y * f5c + v3.z * f60) * t + r;
        if (t < c_123)
        {
            t = 0.0f;
        }
        if (t > r)
        {
            t = r;
        }
    }
    if (t != pl->b)
    {
        {
            G232L_0055F7B0_0055F7B0 * c_178 = pl;
            c_178->a = c_178->M_004FA960();
        }
        pl->b = t;
        pl->c = 0;
        pl->d = 0;
    }
    p->f2c = t;
    if (!(t != 0.0f))
    {
        p->f28 = 0;
    }
}
#pragma code_seg()
