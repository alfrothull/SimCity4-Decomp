#include "cS3DVector3.h"

struct G41Cam { char pad_u1[0x108]; float ox; char pad_0x10c[0x114-0x10c]; float oy; float oz; char pad_0x11c[0x464-0x11c]; float sx, sy, sz;
  void Next(cS3DVector3 *v); void M(cS3DVector3 *v); };
#pragma code_seg(".text$007F79B0")
void G41Cam::M(cS3DVector3 *v) {
  v->z *= sz; v->z -= oz;
  v->y *= sy; v->y = oy - v->y;
  v->x *= sx; v->x += ox;
  Next(v);
}
#pragma code_seg()
