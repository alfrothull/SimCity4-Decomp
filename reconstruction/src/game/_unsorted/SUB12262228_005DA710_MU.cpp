#include "cIGZIStream.h"
#include "cS3DVector3.h"
#include "cIGZIStream.h"

extern float DAT_00b23044_005DA710;
struct cS3DMatrix3_005DA710 {
    cS3DVector3 rows[3];
    __forceinline cS3DMatrix3_005DA710(){ rows[0] = cS3DVector3(DAT_00b23044_005DA710); rows[1] = cS3DVector3(DAT_00b23044_005DA710); rows[2] = cS3DVector3(DAT_00b23044_005DA710);}
    void SetColumn_005DA710(int i, const cS3DVector3 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
    void SetIdentity()
    {
        SetColumn_005DA710(0, cS3DVector3(1.0f, 0.0f, 0.0f));
        SetColumn_005DA710(1, cS3DVector3(0.0f, 1.0f, 0.0f));
        SetColumn_005DA710(2, cS3DVector3(0.0f, 0.0f, 1.0f));
    }
    cS3DMatrix3_005DA710 &operator=(const cS3DMatrix3_005DA710 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; return *this; }
};
struct cS3DTransform_005DA710 {
	cS3DTransform_005DA710() : position(DAT_00b23044_005DA710) { }
    unsigned char changeCount, changeFlags;
    cS3DMatrix3_005DA710 rotation; cS3DVector3 position; float scale;
    void SetIdentity()
    {
        rotation.SetIdentity();
        scale = 1.0f;
        position.Set(0.0f, 0.0f, 0.0f);
        changeFlags = 0;
        changeCount++;
    }
};
void __cdecl FUN_005da650_005DA710(cIGZIStream *stream, cS3DMatrix3_005DA710 *matrix);
#pragma code_seg(".text$005DA710")
// Reads a transform: a byte of flags, then the rotation (4), position (1) and scale (2) it announces.
cIGZIStream *__cdecl FUN_005da710_005DA710(cIGZIStream *stream, cS3DTransform_005DA710 *transform)
{
    unsigned char present;
    stream->GetUint8(present);
    if (transform->changeFlags)
        transform->SetIdentity();
    if (present & 4)
    {
        cS3DMatrix3_005DA710 rotation;
        FUN_005da650_005DA710(stream, &rotation);
        transform->rotation = rotation;
        transform->changeFlags |= 4;
        transform->changeCount++;
    }
    if (present & 1)
    {
        cS3DVector3 position(DAT_00b23044_005DA710);
        stream->GetFloat32(position.x);
        stream->GetFloat32(position.y);
        stream->GetFloat32(position.z);
        transform->position = position;
        transform->changeFlags |= 1;
        transform->changeCount++;
    }
    if (present & 2)
    {
        float scale;
        stream->GetFloat32(scale);
        transform->scale = scale;
        if (scale == 1.0f)
            transform->changeFlags &= ~2;
        else
            transform->changeFlags |= 2;
        transform->changeCount++;
    }
    return stream;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
