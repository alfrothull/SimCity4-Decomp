#include "cS3DVector3.h"

struct G116_0046FFC0 {
    cS3DVector3 mn, mx;
    void Center(cS3DVector3 *out);
};
#pragma code_seg(".text$0046FFC0")
void G116_0046FFC0::Center(cS3DVector3 *out)
{
    cS3DVector3 s;
    s.x = mx.x + mn.x;
    s.y = mx.y + mn.y;
    s.z = mx.z + mn.z;
    out->x = s.x * 0.5f;
    out->y = s.y * 0.5f;
    out->z = s.z * 0.5f;
}
#pragma code_seg()
