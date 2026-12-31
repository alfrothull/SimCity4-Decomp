#include "cS3DTransform.h"

inline void MakeIdentity(cS3DTransform &transform)
{
        if (transform.changeFlags) {
            transform.rotation.SetIdentity();
            transform.scale = 1.0f;
            transform.position.Set(0.0f, 0.0f, 0.0f);
            transform.changeFlags = 0;
            ++transform.changeCount;
        }
    }
struct cTransformUser_00581F80 {
    unsigned char pad_0x00[8];
    bool field_0x08;
    unsigned char pad_0x09[0x70 - 0x09];
    int field_0x70;
    cS3DTransform transform;       // +0x74
    void Reset();
};
#pragma code_seg(".text$00581F80")
void cTransformUser_00581F80::Reset()
{
    field_0x08 = false;
    MakeIdentity(transform);
    field_0x70 = -1;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
