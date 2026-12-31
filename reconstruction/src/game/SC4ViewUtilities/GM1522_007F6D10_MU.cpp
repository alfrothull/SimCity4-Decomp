//@@block 007F6D10
#include "cS3DVector3.h"

typedef unsigned int uint;
typedef unsigned int undefined4;
void  FUN_007f6d10_007F6D10(undefined4 *arg1, uint arg2);

#pragma code_seg(".text$007F6D10")
void FUN_007f6d10_007F6D10(cS3DVector3 *v, int edge)
{
    v->y = 0.0f;
    switch (edge % 4)
    {
    case 0: v->x = 0.0f; v->z = -1.0f; break;
    case 1: v->x = 1.0f; v->z = 0.0f; break;
    case 2: v->x = 0.0f; v->z = 1.0f; break;
    case 3: v->x = -1.0f; v->z = 0.0f; break;
    }
}
#pragma code_seg()




