//@@block 00545D60
#include "cS3DVector3.h"
#define GVP_(a,b) a##b
#define GVP(a,b) GVP_(a,b)
#define GV1 virtual void GVP(gvslot,__COUNTER__)();
#define GV4 GV1 GV1 GV1 GV1
#define GV16 GV4 GV4 GV4 GV4
#define GV64 GV16 GV16 GV16 GV16
#pragma intrinsic(sqrt)
inline void SetLen(cS3DVector3 &v, float L) { float l2 = v.x * v.x + v.y * v.y + v.z * v.z; if (l2 > 0.0f) { float k = L / (float)sqrt(l2); v.x *= k; v.y *= k; v.z *= k; } }
struct G3fCM_00545D60 { GV16 GV16 GV4 GV4 GV4 virtual void Adjust(cS3DVector3*, cS3DVector3*, int); };
struct G3fCity_00545D60 { GV16 GV16 GV4 GV4 virtual G3fCM_00545D60* GetCM(); };
struct G3fPed_00545D60 {
  GV16 virtual void SetPos(cS3DVector3*, const cS3DVector3*);
  GV4 GV4 GV4 GV1 GV1 virtual bool IsState_00545D60(int);
  GV1 GV1 virtual float GetSpeed_00545D60();
  GV64 GV16 GV4 GV4 GV1 GV1 virtual float GetSpeedMult_00545D60();
  char pad_u1[0x3c]; cS3DVector3 pos; char pad_u2[0x20c]; unsigned char f258; char pad_u3[3]; cS3DVector3 f25c;
  bool TestCollisionExpensive_00545D60(cS3DVector3*, float);
  bool MoveForwardWithCollision(const cS3DVector3*, float);
};
extern G3fCity_00545D60* g1003f_city_00545D60;
#pragma code_seg(".text$00545D60")
bool G3fPed_00545D60::MoveForwardWithCollision(const cS3DVector3* dir, float dt)
{
    G3fCM_00545D60* cm = g1003f_city_00545D60->GetCM();
    cS3DVector3 d = *dir;
    float spd = GetSpeedMult_00545D60();
    spd = GetSpeed_00545D60() * spd * dt;
    SetLen(d, spd);
    cS3DVector3 np = d + pos;
    if (!IsState_00545D60(0x20000))
    {
        cm->Adjust(&pos, &np, 0xc49);
    }
    bool hit = TestCollisionExpensive_00545D60(&np, dt);
    if (hit)
    {
        if (f258 && f25c.Length() > 0.0f)
        {
            np.x = np.x + f25c.x;
            np.y = np.y + f25c.y;
            np.z = np.z + f25c.z;
            cm->Adjust(&pos, &np, 0xc49);
            hit = TestCollisionExpensive_00545D60(&np, 0.0);
        }
        if (hit)
        {
            goto done;
        }
    }
    SetPos(&np, dir);
    done:
    f258 = 0;
    return !hit;
}
#pragma code_seg()


