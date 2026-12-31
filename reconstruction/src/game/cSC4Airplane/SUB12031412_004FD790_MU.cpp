// NM 004FD790 EvaluateClearance: orig 268 B, ours 268 B; clean (no volatile) rewrite, sbs 28 (best draft prmb uses a volatile pos read, sbs 21). Remaining: original keeps pos in ebp, spills this, and puts i in pos's home slot; ours keeps this in ebp. dw/self/order/ilocal/twice variants no help
//@@block 004FD790
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
struct ETerrain_004FD790 { V4 V4 V1 V1 V1 virtual char IsWater(float x, float z); };
struct EWater_004FD790 { V4 V1 V1 virtual float Height(int a, float x, float z); };
struct EProv_004FD790 { V4 V4 V1 virtual EWater_004FD790 *Get(); };
extern EProv_004FD790 *DAT_00b43d1c_004FD790;
extern ETerrain_004FD790 *DAT_00b43cf4_004FD790;
struct cSC4Airplane_004FD790 {
    float GetAltitude(cS3DVector3 *p);
    float EvaluateClearance(cS3DVector3 *pos, cS3DVector3 *dir);
};
#pragma code_seg(".text$004FD790")
float cSC4Airplane_004FD790::EvaluateClearance(cS3DVector3 *pos, cS3DVector3 *dir)
{
    ETerrain_004FD790 *ter = DAT_00b43cf4_004FD790;
    EWater_004FD790 *w = DAT_00b43d1c_004FD790->Get();
    float best = 0.0f;
    cS3DVector3 cur;
    cur.x = pos->x;
    cur.y = pos->y;
    cur.z = pos->z;
    for (int i = 1; i <= 20; i++) {
        cS3DVector3 st = *dir * 16.0f;
        cur.x = cur.x + st.x;
        cur.y = cur.y + st.y;
        cur.z = cur.z + st.z;
        char wet = ter->IsWater(cur.x, cur.z);
        float h = this->GetAltitude(&cur);
        if (wet)
            h = w->Height(1, cur.x, cur.z);
        float d = h - pos->y;
        float c = d / ((float)i * 16.0f);
        if (c > best)
            best = c;
    }
    return best;
}
// submitted: wave17-g; model claude-opus-5-5
