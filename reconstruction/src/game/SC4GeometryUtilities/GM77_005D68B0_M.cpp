#include "cS3DVector2.h"
#pragma code_seg(".text$005D68B0")
int G77_PIR_005D68B0(const cS3DVector2 *p, const cS3DVector2 *a, const cS3DVector2 *b){
	if (p->x >= a->x && p->x < b->x && p->y >= a->y && p->y < b->y) return 1;
	return 0;
}
#pragma code_seg()
