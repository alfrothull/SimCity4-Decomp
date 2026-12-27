// Eye ray through a screen point: origin and unit direction (names inferred).
#include <math.h>
#pragma intrinsic(sqrt)
extern float DAT_00b4e658_007F9080;
extern const float DAT_00b0e31c_007F9080;   // 1.0f
struct cVector3_007F9080 {
    float x, y, z;
    cVector3_007F9080() { x = DAT_00b4e658_007F9080; y = DAT_00b4e658_007F9080; z = DAT_00b4e658_007F9080; }
    cVector3_007F9080(float a, float b, float c) { x = a; y = b; z = c; }
    cVector3_007F9080 &operator=(const cVector3_007F9080 &o) { x = o.x; y = o.y; z = o.z; return *this; }
    float Length() const { return (float)sqrt(z * z + y * y + x * x); }
    cVector3_007F9080 operator/(float divisor) const { float inverse = DAT_00b0e31c_007F9080 / divisor; return cVector3_007F9080(x * inverse, y * inverse, z * inverse); }
};
struct cVector2_007F9080 { float x, y; };
struct cCamera_007F9080 { bool GetEyeRay_00800340(cVector2_007F9080 *point, cVector3_007F9080 *origin, cVector3_007F9080 *direction); };
struct cCameraOwner_007F9080 {
    virtual void vfn_0x00_007F9080(); virtual void vfn_0x04_007F9080(); virtual void vfn_0x08_007F9080(); virtual void vfn_0x0c_007F9080(); virtual void vfn_0x10_007F9080();
    virtual void vfn_0x14_007F9080(); virtual void vfn_0x18_007F9080(); virtual void vfn_0x1c_007F9080(); virtual void vfn_0x20_007F9080(); virtual void vfn_0x24_007F9080();
    virtual void vfn_0x28_007F9080(); virtual void vfn_0x2c_007F9080(); virtual void vfn_0x30_007F9080(); virtual void vfn_0x34_007F9080();
    virtual cCamera_007F9080 *GetCamera();    // +0x38
};
struct cRayUtil_007F9080 {
    int unknown_0x0; cCameraOwner_007F9080 *cameraOwner;
    bool GetRay(int screenX, int screenY, cVector3_007F9080 *origin, cVector3_007F9080 *direction);
};
#pragma code_seg(".text$007F9080")
bool cRayUtil_007F9080::GetRay(int screenX, int screenY, cVector3_007F9080 *origin, cVector3_007F9080 *direction)
{
    if (cameraOwner) {
        cCamera_007F9080 *camera = cameraOwner->GetCamera();
        if (camera) {
            cVector3_007F9080 rayOrigin, rayDirection;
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
