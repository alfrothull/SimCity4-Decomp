#include "cS3DVector3.h"

struct G109C_005F0F00 { char pad_0xad[0x9c]; cS3DVector3 pos; void GetPosition(cS3DVector3 *out); };
#pragma code_seg(".text$005F0F00")
void G109C_005F0F00::GetPosition(cS3DVector3 *out)
{
    cS3DVector3 t;
    t.x = pos.x; t.y = pos.y; t.z = pos.z;
    if (out) { out->x = t.x; out->y = t.y; out->z = t.z; }
}
#pragma code_seg()
