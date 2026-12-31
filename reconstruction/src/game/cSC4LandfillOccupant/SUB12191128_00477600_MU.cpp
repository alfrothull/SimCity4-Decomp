#include "cS3DVector3.h"

struct cSC4LandfillOccupant_00477600 {
    char pad_0x00[0x34];
    cS3DVector3 pos, minimum, maximum;
    void SetPosition(const cS3DVector3 &p);
};
#pragma code_seg(".text$00477600")
void cSC4LandfillOccupant_00477600::SetPosition(const cS3DVector3 &p)
{
    pos = p;
    cS3DVector3 &c = pos;
    minimum.x = c.x - 8.0f;
    maximum.x = c.x + 8.0f;
    float top = c.y + 16.0f;
    minimum.y = c.y;
    maximum.y = top;
    minimum.z = c.z - 8.0f;
    maximum.z = c.z + 8.0f;
}
#pragma code_seg()
// submitted: noratheexplora; model GPT-6
