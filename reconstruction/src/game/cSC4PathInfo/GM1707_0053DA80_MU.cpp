// 0053DA80: GetRandomPathPoint; FP1 V3, by-value normalized temp, res=true;break, loop bound in the for condition.
#include "cS3DVector3.h"
#include "cRZRandom.h"

extern const float DAT_00b09fe8_0053DA80;
#define ONE_DA80 DAT_00b09fe8_0053DA80
#pragma intrinsic(sqrt)
struct PathV_DA80_0053DA80 { cS3DVector3* b; cS3DVector3* e; unsigned size() const { return e - b; } };
struct cSC4PathInfo_DA80_0053DA80 {
    virtual void v0_0053DA80(); virtual void v1_0053DA80(); virtual void v2_0053DA80(); virtual PathV_DA80_0053DA80* GetPath(unsigned key, float* len);
    bool GetRandomPathPoint(unsigned key, cS3DVector3* out);
};
#pragma code_seg(".text$0053DA80")
bool cSC4PathInfo_DA80_0053DA80::GetRandomPathPoint(unsigned key, cS3DVector3* out)
{
    bool res = false;
    float len = 0;
    PathV_DA80_0053DA80* path = GetPath(key, &len);
    if (path) {
        cRZRandom rnd_0053DA80(-1);
        float r = rnd_0053DA80.RandomDoubleRangeUniform(0.0, len);
        for (unsigned i = 0; i < path->size() - 1; i++) {
            cS3DVector3 d = path->b[i + 1] - path->b[i];
            float l = d.Length();
            if (r < l) {
                cS3DVector3 dir = d * (DAT_00b09fe8_0053DA80 / d.Length());
                *out = dir * r + path->b[i];
                res = true; break;
            }
            r -= l;
        }
    }
    return res;
}
#pragma code_seg()
