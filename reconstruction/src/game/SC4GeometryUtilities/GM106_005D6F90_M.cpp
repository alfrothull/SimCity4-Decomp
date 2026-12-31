#include "cS3DVector3.h"
#pragma code_seg(".text$005D6F90")
float G106_LengthOfLineSquared_005D6F90(const cS3DVector3* a, const cS3DVector3* b)
{
	float dx = b->x - a->x, dy = b->y - a->y, dz = b->z - a->z;
	return dx*dx + dy*dy + dz*dz;
}
#pragma code_seg()
