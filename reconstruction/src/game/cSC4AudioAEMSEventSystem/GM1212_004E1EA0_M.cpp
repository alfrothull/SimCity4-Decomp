//@@block 004E1EA0
#include <vector>
#include "cS3DVector2.h"

struct Obj { virtual void vfn_0x0(); virtual void AddRef(); virtual void Release(); };
struct Key { unsigned a, b, c; };
struct Res : Obj { virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual Obj* Props(); };
struct Mgr : Obj { virtual char Get(Key*, unsigned, void*, int, int); };
extern Mgr* DAT_00b43ca8;
extern int PTR_FUN_00a80810;
extern const int DAT_00a931a8[5];
char* FUN_0090cf54(unsigned);
void FUN_0090cf63(void*);
void FUN_0090f574(void*, const char*);
void FUN_005fd4f0(Obj*, unsigned, void*);
void FUN_005fd480(Obj*, unsigned, void*);
void FUN_005ffcc0(Obj*, unsigned, void*);
void* FUN_009eeb70(void*, const void*, int);
struct Str { void* vt; char* b; char* e; char* c; long r; };
struct PtVec { cS3DVector2* b; cS3DVector2* e; cS3DVector2* c; void FUN_007c61a0(cS3DVector2*, cS3DVector2*, char*, int, int); };
struct IVec { int* b; int* e; int* c; void FUN_00676cc0(int*, const int*, char*, int, int); };
struct Curve { void FUN_005f4480(PtVec*); char FUN_005f4700(Key*, unsigned); };
__forceinline int* copy_(int* first, int* last, int* dest)
{
    if (last == first) return dest;
    int n = (char*)last - (char*)first;
    FUN_009eeb70(dest, first, n);
    return (int*)((char*)dest + n);
}
struct Sys {
    char pad_u1[0x110]; unsigned a; int b; int c; Curve curve; char pad_u2[0x144 - 0x11c - sizeof(Curve)]; IVec vec;
    bool ReadTuningValues();
};
#pragma code_seg(".text$004E1EA0")
bool Sys::ReadTuningValues()
{
    Key key;
    char dummy;
    key.a = 0x6534284a;
    key.b = 0xca25875d;
    key.c = 0x6a359c5c;
    Mgr* mgr = DAT_00b43ca8;
    Mgr* hold = mgr;
    if (mgr)
    {
        mgr->AddRef();
    }
    Res* res = 0;
    if (!mgr->Get(&key, 0xa52160f5, &res, 0, 0))
    {
        Str s;
        s.b = 0;
        s.e = 0;
        s.c = 0;
        char* m = FUN_0090cf54(8);
        s.b = m;
        s.e = m;
        s.c = m + 8;
        *m = 0;
        s.vt = &PTR_FUN_00a80810;
        s.r = 0;
        FUN_0090f574(&s, "Error cSC4AudioAEMSEventSystem::ReadTuningValues : Failed to read tuning values\n");
        s.vt = &PTR_FUN_00a80810;
        if (s.b)
        {
            FUN_0090cf63(s.b);
        }
        if (res)
        {
            res->Release();
        }
        mgr->Release();
        return false;
    }
    Obj* props = res->Props();
    if (props != 0)
    {
        props->AddRef();
    }
    FUN_005fd4f0(props, 0xcbfb03fa, &a);
    FUN_005fd4f0(props, 0xcbfb03ff, &b);
    FUN_005fd480(props, 0xebfb0404, &c);
    PtVec pts;
    cS3DVector2 pt;
    pts.b = 0;
    pts.e = 0;
    pts.c = 0;
    pt.x = 0;
    pt.y = 0;
    pts.FUN_007c61a0(0, &pt, &dummy, 1, 1);
    pt.x = 1.0f;
    pt.y = 1.0f;
    cS3DVector2* e = pts.e;
    if (e != pts.c)
    {
        if (e)
        {
            e->x = 1.0f;
            e->y = 1.0f;
            e = pts.e;
        }
        pts.e = e + 1;
    }
    else
    {
        pts.FUN_007c61a0(e, &pt, &dummy, 1, 1);
    }
    curve.FUN_005f4480(&pts);
    curve.FUN_005f4700(&key, 0x4bfdd955);
    std::vector<float>* v = (std::vector<float>*)&vec;
    v->clear();
    const float* src = (const float*)DAT_00a931a8;
    int cnt = 5;
    do
    {
        v->push_back(*src);
        ++src;
    }
    while (--cnt);
    FUN_005ffcc0(props, 0x8c376d4f, v);
    if (pts.b)
    {
        FUN_0090cf63(pts.b);
    }
    if (props)
    {
        props->Release();
    }
    if (res)
    {
        res->Release();
    }
    hold->Release();
    return true;
}
#pragma code_seg()




