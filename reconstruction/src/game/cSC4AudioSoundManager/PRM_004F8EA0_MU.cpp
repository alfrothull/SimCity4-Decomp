//@@block 004F8EA0
#include "cS3DVector3.h"

struct G133O_004F8EA0_004F8EA0 { char pad_0xad[0x3c]; cS3DVector3 mn, mx; };
extern G133O_004F8EA0_004F8EA0 *DAT_00b43dd8_004F8EA0;
struct G133T_004F8EA0_004F8EA0 { void Update(); void G133F_004f8920_004F8EA0(cS3DVector3 *size, cS3DVector3 *mn); };
#pragma code_seg(".text$004F8EA0")
void G133T_004F8EA0_004F8EA0::Update()
{
    G133O_004F8EA0_004F8EA0 *o = DAT_00b43dd8_004F8EA0;
    if (o)
    {
        cS3DVector3 mx = o->mx;
        cS3DVector3 mn = o->mn;
        cS3DVector3 sz = mx - mn;
        cS3DVector3 * a_3 = &mn;
        G133F_004f8920_004F8EA0(&sz, a_3);
    }
}
#pragma code_seg()
