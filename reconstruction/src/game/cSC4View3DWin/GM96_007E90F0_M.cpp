#include "cS3DVector3.h"

struct G96C_007E90F0 { void Project(cS3DVector3 *v); };
extern G96C_007E90F0 *DAT_00b43dd8;
struct G96W_007E90F0 { void SetPos(int x, int y); void SetCursorTextPosition3D(cS3DVector3 *p); };
#pragma code_seg(".text$007E90F0")
void G96W_007E90F0::SetCursorTextPosition3D(cS3DVector3 *p)
{
    cS3DVector3 v; v.x = p->x; v.y = p->y; v.z = p->z;
    if (DAT_00b43dd8) {
        DAT_00b43dd8->Project(&v);
        SetPos((int)v.x, (int)v.y);
    }
}
#pragma code_seg()
