//@@block 007FBFC0
#include "cS3DMatrix3.h"

inline float Dot_007FBFC0_007FBFC0(const cS3DVector3 &a, const cS3DVector3 &b) { return a.x * b.x + (a.z * b.z + a.y * b.y); }
struct M2_007FBFC0_007FBFC0 { char pad_0xad[0x38]; cS3DMatrix3 m; void F(cS3DVector3 *p); };
#pragma code_seg(".text$007FBFC0")
void M2_007FBFC0_007FBFC0::F(cS3DVector3 *p)
{
    float a = Dot_007FBFC0_007FBFC0(m.rows[0], *p); float b = Dot_007FBFC0_007FBFC0(m.rows[1], *p); float c = Dot_007FBFC0_007FBFC0(m.rows[2], *p);
    cS3DVector3 r(a, b, c); p->x = r.x; p->y = r.y; p->z = r.z;
}
#pragma code_seg()

// submitted: c1-a; model opus
