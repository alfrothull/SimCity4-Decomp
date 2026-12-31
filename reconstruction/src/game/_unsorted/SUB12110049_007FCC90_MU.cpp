#include "cS3DVector3.h"

struct Xf_007FCC90_007FCC90 {
    char pad_0xad[0x3c];
    float m[3][3];
    cS3DVector3 t;
    float s;
    void Apply(cS3DVector3 &p);
};
#pragma code_seg(".text$007FCC90")
void Xf_007FCC90_007FCC90::Apply(cS3DVector3 &p)
{
    p = cS3DVector3(m[0][0] * p.x + (m[0][1] * p.y + m[0][2] * p.z),
           m[1][0] * p.x + (m[1][1] * p.y + m[1][2] * p.z),
           m[2][0] * p.x + (m[2][1] * p.y + m[2][2] * p.z));
    float k = s; p.x *= k; p.y *= k; p.z *= k;
    p += t;
}
#pragma code_seg()
// submitted: c1-a; model opus
