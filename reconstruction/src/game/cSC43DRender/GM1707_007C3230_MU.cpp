// 007C3230: V2 difference (FP1) + float->int magic-number rounding, named int results.
#include "cS3DVector2.h"

inline int F2Ir_7C3230_007C3230(const float& f) { float t = f + 12582912.0f; return *(int*)&t - 0x4b400000; }
inline int F2I_7C3230_007C3230(float f) { float t = f + 12582912.0f; return *(int*)&t - 0x4b400000; }
struct G142V_007C3230_007C3230 { char pad_0xad[0x98]; cS3DVector2 a; char q[8]; cS3DVector2 c; };
struct G142_007C3230_007C3230 {
  char pad_0xad[0x8c]; G142V_007C3230_007C3230* v; char pad_0xad2[0x50]; int x, y; char pad_0xad3[0x74]; int n;
  void Chg();
};
#pragma code_seg(".text$007C3230")
void G142_007C3230_007C3230::Chg()
{
    cS3DVector2 d = v->a - v->c;
    int ix = F2I_7C3230_007C3230(d.x);
    int iy = F2I_7C3230_007C3230(d.y);
    x += ix;
    y += iy;
    n++;
}
#pragma code_seg()
