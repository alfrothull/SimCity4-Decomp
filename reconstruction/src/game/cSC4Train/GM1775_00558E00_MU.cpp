// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
#include "cS3DVector3.h"

template <class T> struct W_prmw_00558E00 { T v; W_prmw_00558E00() {} W_prmw_00558E00(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_00558E00 &operator=(T x) { v = x; return *this; } };
// ---- end generated types ----
//@@block 00558E00
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#pragma intrinsic(sqrt)
struct Rng_P_00558E00 { int a[6]; Rng_P_00558E00* Ctor(int seed); };
void* __cdecl FUN_0080b730_00558E00(cS3DVector3* out, Rng_P_00558E00* r);
extern float DAT_00b0a090_00558E00;
__forceinline float Len_P_00558E00(const cS3DVector3& v) { float z = v.z, y = v.y, x = v.x; return (float)sqrt(x * x + y * y + z * z); }
struct Car_P_00558E00 {
    V16 V16 V4 virtual void Slot36_00558E00(int a, int b);
    V4 V4 V4 V1 V1 V1 virtual char TryState(int s, int a, float b, int c, int d, int e, int f);
    V4 V1 V1 virtual int GetState();
    char pad_0xad[0x54]; W_prmw_00558E00<float> dirx, diry, dirz; char pad_0xad2[0x30]; W_prmw_00558E00<int> m94; char pad_0xad3[0x238]; Car_P_00558E00** cb; Car_P_00558E00** ce;
    char HandleCollision(int a, int b);
};
#pragma code_seg(".text$00558E00")
char Car_P_00558E00::HandleCollision(int, int)
{
    char ok = 1;
    cS3DVector3 d;
    if (GetState() != 0x14 && !TryState(0x14, 0, 20000.0f, 1, 0, 0, 0))
        ok = 0;
    Rng_P_00558E00 rng;
    rng.Ctor(-1);
    for (Car_P_00558E00** it = cb; it != ce; it++)
    {
        Car_P_00558E00* o = *it;
        o->m94 = m94;
        FUN_0080b730_00558E00(&d, &rng);
        float s = d.x * d.x + d.y * d.y + d.z * d.z;
        if (s > 0.0f)
        {
            s = 0.25f / (float)sqrt(s);
            d.x = d.x * s;
            d.z = d.z * s;
        }
        d.y = 0.0f;
        o->dirx = d.x + o->dirx;
        o->diry = d.y + o->diry;
        o->dirz = d.z + o->dirz;
        float inv = DAT_00b0a090_00558E00 / Len_P_00558E00(*(cS3DVector3 *)&o->dirx);
        o->dirx = inv * o->dirx;
        o->diry = inv * o->diry;
        o->dirz = inv * o->dirz;
        if (o->GetState() == 0x14)
            return 1;
        if (!o->TryState(0x14, 0, 20000.0f, 1, 0, 0, 0))
            ok = 0;
    }
    Slot36_00558E00(0, 0);
    return ok;
}
#pragma code_seg()
