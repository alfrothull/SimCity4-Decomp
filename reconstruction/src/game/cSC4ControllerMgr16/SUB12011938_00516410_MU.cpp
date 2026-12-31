//@@block 00516410
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern "C" int memcmp(const void*, const void*, unsigned int);
#pragma intrinsic(sqrt, memcmp)
#include <string>
#include <list>
typedef std::string SB16_00516410;
// string equality as inlined here: lengths from begin/end, then char_traits::compare
inline bool KeyEquals_00516410(const SB16_00516410& x, const SB16_00516410& y) { const char* yb = y.begin(); const char* xb = x.begin(); return (unsigned)(x.end()-xb) == (unsigned)(y.end()-yb) && std::char_traits<char>::compare(xb, yb, x.end()-xb) == 0; }
struct IB16_00516410 { virtual void f0_00516410(); };
struct Key16_00516410 : IB16_00516410, SB16_00516410 { };
struct Obj16_00516410 { V4 V1 V1 V1 virtual Key16_00516410* GetKey(); V1 V1 V1 virtual void GetPos(float*); };
typedef std::list<Obj16_00516410*> List16_00516410;
struct Grid16_00516410 { List16_00516410* GetTractByWorldPos(float, float); };
extern float g_b227cc_00516410;
struct cSC4ControllerMgr16_00516410 { char p[0x1c]; Grid16_00516410 grid; Obj16_00516410* FindNear(float, float, float, Key16_00516410*, float); };
#ifndef GEN_HELPER_GV3
#define GEN_HELPER_GV3
#endif
#pragma code_seg(".text$00516410")
Obj16_00516410* cSC4ControllerMgr16_00516410::FindNear(float x, float y, float z, Key16_00516410* key, float rad)
{
    Obj16_00516410* res = 0;
    List16_00516410* l = grid.GetTractByWorldPos(x, z);
    for (List16_00516410::iterator it = l->begin(); it != l->end(); ++it)
    {
        Obj16_00516410* o = *it;
        if (o)
        {
            if (KeyEquals_00516410(*o->GetKey(), *key))
            {
                cS3DVector3 p(g_b227cc_00516410, g_b227cc_00516410, g_b227cc_00516410);
                o->GetPos(&p.x);
                float dx = p.x - x;
                float dy = p.y - y;
                float dz = p.z - z;
                if ((float)sqrt(dx * dx + dy * dy + dz * dz) <= rad)
                {
                    res = o;
                    break;
                }
            }
        }
    }
    return res;
}
#pragma code_seg()
// submitted: wave8-c; model claude-opus-5-5
