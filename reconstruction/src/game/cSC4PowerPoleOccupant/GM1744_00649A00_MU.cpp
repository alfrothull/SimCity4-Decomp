//@@block 00649A00
#include "cS3DVector3.h"

extern const float DAT_00b46760, DAT_00b4675c_00649A00;
struct G221E_00649A00_00649A00 { char pad_0xad[0xc]; unsigned x, z; int a, b; char pad_0x1c[0x2c - 0x1c]; };
struct G221_00649A00_00649A00 {
    char pad_0xad0[0x98]; cS3DVector3 c; G221E_00649A00_00649A00 *begin, *end; char pad_0xac[0xc8 - 0xac];
    char dirty; char pad_0xad2[3]; unsigned minx, minz, maxx, maxz; char pad_0xdc[0x104 - 0xdc]; float h;
    void GetBBox(cS3DVector3 *mn, cS3DVector3 *mx);
};
#pragma code_seg(".text$00649A00")
void G221_00649A00_00649A00::GetBBox(cS3DVector3 *mn, cS3DVector3 *mx)
{
    if (dirty) {
        const cS3DVector3 &p = c;
        minx = maxx = (int)(p.x / DAT_00b46760);
        minz = maxz = (int)(p.z / DAT_00b4675c_00649A00);
        G221E_00649A00_00649A00 *en = end;
        for (G221E_00649A00_00649A00 *e = begin; e != en; ++e) {
            if (e->a != e->b) {
                if (minx > e->x) minx = e->x;
                else if (maxx < e->x) maxx = e->x;
                if (minz > e->z) minz = e->z;
                else if (maxz < e->z) maxz = e->z;
            }
        }
        dirty = 0;
    }
    mn->x = (int)minx * DAT_00b46760;
    mn->z = (int)minz * DAT_00b4675c_00649A00;
    mn->y = h;
    mx->x = (int)(maxx + 1) * DAT_00b46760;
    mx->z = (int)(maxz + 1) * DAT_00b4675c_00649A00;
    mx->y = c.y + 60.0f;
}
#pragma code_seg()




