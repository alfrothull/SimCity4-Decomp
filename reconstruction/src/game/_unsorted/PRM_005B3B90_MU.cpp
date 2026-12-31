//@@block 005B3B90
#include "cS3DVector3.h"

extern "C" double __cdecl fabs(double);
#pragma intrinsic(sqrt, fabs)
extern float DAT_00b0a664_005B3B90;
__forceinline cS3DVector3 Cross_3B9_005B3B90(const cS3DVector3& a, const cS3DVector3& b) { return cS3DVector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
struct O_3B9_005B3B90 { char pad_u1[0x30]; cS3DVector3 dir; char pad_0x3c[0xd5 - 0x3c]; char bd5; };
struct Q_3B9_005B3B90 { char pad_u2[0x60]; cS3DVector3 a; cS3DVector3 b; };
struct P_3B9_005B3B90 { char pad_u3[0x18]; int id; char pad_0x1c[0x24 - 0x1c]; Q_3B9_005B3B90* q; };
struct C_3B9_005B3B90 { char pad_u4[0x24]; O_3B9_005B3B90* o; char pad_0x28[0x70 - 0x28]; cS3DVector3 side; cS3DVector3 fwd; int id; void F(P_3B9_005B3B90* p); };
template <class T> inline T *W_addr_005B3B90(T &r) { return &r; }
#pragma code_seg(".text$005B3B90")
void C_3B9_005B3B90::F(P_3B9_005B3B90* p)
{
    cS3DVector3 c;
    if (p->id != id)
    {
        id = p->id;
        O_3B9_005B3B90* ob = o;
        if (ob->bd5 == 1)
        {
            c = Cross_3B9_005B3B90(ob->dir, cS3DVector3(0.0f, 1.0f, 0.0f));
            float len = sqrt(c.z * c.z + c.y * c.y + c.x * c.x);
            if (!((float)fabs(len) < 0.0001f))
            {
                float inv = 1.0f / len;
                side = cS3DVector3(c.x * inv, c.y * inv, c.z * inv);
                fwd = Cross_3B9_005B3B90(cS3DVector3(0.0f, 1.0f, 0.0f), side);
            }
            else
            {
                side.x = 0.0f;
                side.y = 0.0f;
                side.z = 1.0f;
                *W_addr_005B3B90(fwd.x) = 1.0f;
                fwd.y = 0.0f;
                fwd.z = 0.0f;
            }
        }
        else
        {
            side = p->q->a;
            fwd = p->q->b;
        }
    }
}
#pragma code_seg()
