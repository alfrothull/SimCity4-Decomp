// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
#include "cS3DVector3.h"

template <class T> struct W_prmw_00529560 { T v; W_prmw_00529560() {} W_prmw_00529560(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_00529560 &operator=(T x) { v = x; return *this; } };
// ---- end generated types ----
//@@block 00529560
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
typedef unsigned int u32_00529560;
extern float g_b227e0_529_00529560;
struct IA_529_00529560 { V64 V16 V16 V1 virtual void GetCellCenter(u32_00529560 x, u32_00529560 z, float* px, float* pz); };
struct IW_529_00529560 { V4 V1 V1 virtual float Water(u32_00529560 x, u32_00529560 z); };
struct IT_529_00529560 { V4 V4 V4 V1 virtual float Alt(float x, float z); };
extern IA_529_00529560* g_b43cec_529_00529560; extern IW_529_00529560* g_b43cf0_529_00529560; extern IT_529_00529560* g_b43cf4_529_00529560;
struct ISub_529_00529560 { V4 V4 V1 virtual void SetPos(cS3DVector3*); };
struct Ctrl_529_00529560 { virtual void c0_00529560(); virtual void AddRef(); virtual void Release(); char pad_0xad[8]; ISub_529_00529560 sub; static void* New(u32_00529560); Ctrl_529_00529560* Ctor(); };
struct Mgr_529_00529560 { char pad_0xad[0xa50]; ISub_529_00529560* a50; char pad_0xa54[0xab8 - 0xa54]; W_prmw_00529560<int> ab8; char pad_0xabc[0xad8 - 0xabc]; unsigned short cx, cz;
  bool FindClosest_00529560(unsigned short* cell, void* out); void SetTarget_00529560(ISub_529_00529560*); void Update(); };
template <class T> inline T *W_addr_00529560(T &r) { return &r; }
#pragma code_seg(".text$00529560")
void Mgr_529_00529560::Update()
{
    Ctrl_529_00529560 *c;
    if (!ab8)
    {
        return;
    }
    {
        int tmp;
        if (!FindClosest_00529560(&cx, &tmp))
        {
            return;
        }
    }
    float h;
    cS3DVector3 pos;
    pos.x = g_b227e0_529_00529560;
    *W_addr_00529560(pos.y) = g_b227e0_529_00529560;
    pos.z = g_b227e0_529_00529560;
    g_b43cec_529_00529560->GetCellCenter(cx, cz, &pos.x, &pos.z);
    h = g_b43cf0_529_00529560->Water(cx, cz);
    IT_529_00529560* c_6 = g_b43cf4_529_00529560;
    pos.y = c_6->Alt(pos.x, pos.z);
    if (h > 0.0f)
    {
        pos.y += h;
    }
    if (a50 == 0)
    {
        {
            void* m = Ctrl_529_00529560::New(0x88);
            if (!m)
            {
                return;
            }
            c = ((Ctrl_529_00529560*)m)->Ctor();
        }
        if (!c)
        {
            return;
        }
        c->AddRef();
        c->sub.SetPos(&pos);
        SetTarget_00529560(&c->sub);
        c->Release();
        return;
    }
    ISub_529_00529560* c_46 = a50;
    c_46->SetPos((&pos));
}
#pragma code_seg()
