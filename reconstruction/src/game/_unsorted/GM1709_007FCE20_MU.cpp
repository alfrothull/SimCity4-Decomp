// 007FCE20: FP1 V3 copy + M*v by value, rows written x + (y + z)
#include "cS3DVector3.h"

struct M3v_007FCE20 { float a[9];
  cS3DVector3 operator*(const cS3DVector3& v) const { return cS3DVector3(v.x * a[0] + (v.y * a[1] + v.z * a[2]), v.x * a[3] + (v.y * a[4] + v.z * a[5]), v.x * a[6] + (v.y * a[7] + v.z * a[8])); } };
struct M3b_007FCE20 { char pad_0xad[0x3c]; M3v_007FCE20 m; void F(cS3DVector3* v); };
#pragma code_seg(".text$007FCE20")
void M3b_007FCE20::F(cS3DVector3* v)
{
cS3DVector3 t(*v); *v = m * t;
}
#pragma code_seg()
