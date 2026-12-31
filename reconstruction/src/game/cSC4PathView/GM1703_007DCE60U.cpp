#include "cS3DVector3.h"

#pragma intrinsic(sqrt)
inline void Normalize(cS3DVector3 &v) { float inv = 1.0f / v.Length(); v.x *= inv; v.y *= inv; v.z *= inv; }
struct P7D_007DCE60 {
    char pad_0xad[0x10];
    float w;
    void F(cS3DVector3 *a, cS3DVector3 *b, cS3DVector3 *o1, cS3DVector3 *o2);
};
#pragma code_seg(".text$007DCE60")
void P7D_007DCE60::F(cS3DVector3 *a, cS3DVector3 *b, cS3DVector3 *o1, cS3DVector3 *o2)
{
    cS3DVector3 d = *b - *a;
    cS3DVector3 n(d.z, 0.0f, -d.x);
    Normalize(n);
    float ww = w; cS3DVector3 r = n * ww;
    *o1 = r + *a;
    *o2 = *a - r;
}
#pragma code_seg()
