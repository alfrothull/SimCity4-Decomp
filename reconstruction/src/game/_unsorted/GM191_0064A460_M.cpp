#include "cS3DVector3.h"

struct G191_0064A460 {
    char pad_0xad[0x34];
    cS3DVector3 pos;
    int cx, cz;
    void SetPosition(const cS3DVector3 *p);
};
#pragma code_seg(".text$0064A460")
void G191_0064A460::SetPosition(const cS3DVector3 *p) {
    pos.x = p->x; pos.y = p->y; pos.z = p->z;
    cx = (int)(p->x * 0.0625f);
    cz = (int)(p->z * 0.0625f);
}
#pragma code_seg()
