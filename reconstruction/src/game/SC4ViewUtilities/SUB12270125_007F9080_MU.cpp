// Eye ray through a screen point: origin and unit direction (names inferred).
#include <math.h>
#pragma intrinsic(sqrt)
#include "cS3DVector3.h"

extern float DAT_00b4e658_007F9080;
extern const float DAT_00b0e31c_007F9080;   // 1.0f
inline cS3DVector3 operator/(const cS3DVector3 &v, float divisor) { float inverse = DAT_00b0e31c_007F9080 / divisor; return cS3DVector3(v.x * inverse, v.y * inverse, v.z * inverse); }
struct cVector2_007F9080 { float x, y; };
struct cCamera_007F9080 { bool GetEyeRay_00800340(cVector2_007F9080 *point, cS3DVector3 *origin, cS3DVector3 *direction); };
struct cCameraOwner_007F9080 {
    virtual void vfn_0x00_007F9080(); virtual void vfn_0x04_007F9080(); virtual void vfn_0x08_007F9080(); virtual void vfn_0x0c_007F9080(); virtual void vfn_0x10_007F9080();
    virtual void vfn_0x14_007F9080(); virtual void vfn_0x18_007F9080(); virtual void vfn_0x1c_007F9080(); virtual void vfn_0x20_007F9080(); virtual void vfn_0x24_007F9080();
    virtual void vfn_0x28_007F9080(); virtual void vfn_0x2c_007F9080(); virtual void vfn_0x30_007F9080(); virtual void vfn_0x34_007F9080();
    virtual cCamera_007F9080 *GetCamera();    // +0x38
};
struct cRayUtil_007F9080 {
    int unknown_0x0; cCameraOwner_007F9080 *cameraOwner;
    bool GetRay(int screenX, int screenY, cS3DVector3 *origin, cS3DVector3 *direction);
};
#pragma code_seg(".text$007F9080")
bool cRayUtil_007F9080::GetRay(int screenX, int screenY, cS3DVector3 *origin, cS3DVector3 *direction)
{
    if (cameraOwner) {
        cCamera_007F9080 *camera = cameraOwner->GetCamera();
        if (camera) {
            cS3DVector3 rayOrigin(DAT_00b4e658_007F9080), rayDirection(DAT_00b4e658_007F9080);
            cVector2_007F9080 point;
            point.x = (float)screenX; point.y = (float)screenY;
            if (camera->GetEyeRay_00800340(&point, &rayOrigin, &rayDirection)) {
                rayDirection = rayDirection / rayDirection.Length();
                *origin = rayOrigin;
                *direction = rayDirection;
                return true;
            }
        }
    }
    return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
