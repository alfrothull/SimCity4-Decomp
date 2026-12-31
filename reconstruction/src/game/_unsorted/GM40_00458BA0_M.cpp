#include "cS3DVector3.h"

extern const float DAT_00a84d2c;
struct G40B2 { char pad_0xad[0x38]; float a; int b; float c, d; int pp; float e; void M(cS3DVector3 *o); };
#pragma code_seg(".text$00458BA0")
void G40B2::M(cS3DVector3 *o) { o->x = (d + a) * DAT_00a84d2c; *(int*)&o->y = b; o->z = (e + c) * DAT_00a84d2c; }
#pragma code_seg()
