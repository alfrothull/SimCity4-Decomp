#include "cS3DVector3.h"

struct M3a_007FC020 { char pad_0xad[0x38]; float a[9]; void F(cS3DVector3* v);
    cS3DVector3 operator*(const cS3DVector3& t) const {
        return cS3DVector3(t.z * a[2] + t.y * a[1] + t.x * a[0],
                   t.z * a[5] + t.y * a[4] + t.x * a[3],
                   t.z * a[8] + t.y * a[7] + t.x * a[6]);
    }
};
#pragma code_seg(".text$007FC020")
void M3a_007FC020::F(cS3DVector3* v)
{
    cS3DVector3 t(*v);
    *v = *this * t;
}
#pragma code_seg()
