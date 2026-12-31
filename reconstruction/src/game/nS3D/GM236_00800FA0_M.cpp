#include "cS3DVector3.h"
#pragma code_seg(".text$00800FA0")
void FUN_00800fa0(float *p, cS3DVector3 *o)
{
  o[0].Set(p[0],p[1],p[2]);
  o[1].Set(p[3],p[1],p[2]);
  o[2].Set(p[0],p[4],p[2]);
  o[3].Set(p[3],p[4],p[2]);
  o[4].Set(p[0],p[1],p[5]);
  o[5].Set(p[3],p[1],p[5]);
  o[6].Set(p[0],p[4],p[5]);
  o[7].Set(p[3],p[4],p[5]);
}
#pragma code_seg()
