//@@block 0053D6C0
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#pragma intrinsic(sqrt)
extern const float DAT_00b09fe8_0053D6C0;
struct VecV3_N_0053D6C0 { cS3DVector3* b; cS3DVector3* e; unsigned size() const { return e - b; } cS3DVector3& front() { return *b; } cS3DVector3& back() { return e[-1]; } };
struct PI_N_0053D6C0 { V16 virtual char Is3D_0053D6C0(); char GetDestinationPoint(VecV3_N_0053D6C0* path, cS3DVector3* from, cS3DVector3* out, int* idx); };
#pragma code_seg(".text$0053D6C0")
char PI_N_0053D6C0::GetDestinationPoint(VecV3_N_0053D6C0* path, cS3DVector3* from, cS3DVector3* out, int* idx)
{
    bool found = false;
    float best = 3.4028235e38f;
    if (*idx < 0 || (unsigned)*idx >= path->size())
        *idx = 0;
    cS3DVector3 d = path->back() - path->front();
    double inv = DAT_00b09fe8_0053D6C0 / d.Length();
    cS3DVector3 n = d * inv;
    int i = 0;
    for (cS3DVector3* p = path->b; p != path->e; ++p, ++i)
    {
        if (i >= *idx)
        {
            cS3DVector3 v;
            v = *p - *from;
            if (!Is3D_0053D6C0())
                v.y = 0.0f;
            float len = v.Length();
            if (len > 0.0f)
            {
                double k = DAT_00b09fe8_0053D6C0 / v.Length();
                cS3DVector3 u = v; u.x *= k; u.y *= k; u.z *= k;
                if (n.Dot(u) > -0.2f)
                {
                    found = true;
                    if (len < best)
                    {
                        *out = *p;
                        best = len;
                        *idx = i;
                    }
                }
            }
        }
    }
    return found;
}
#pragma code_seg()
// submitted: noratheexplora
