#include <math.h>
#pragma intrinsic(sqrt)
#include "cS3DVector2.h"

extern const float DAT_00a81228, DAT_00b0ec64;
struct G203R_0080B680 { float Rand(double a, double b); };
#pragma code_seg(".text$0080B680")
void __cdecl G203F_0080B680(cS3DVector2* out, G203R_0080B680* rng) {
    cS3DVector2 v; float d, s;
    do {
        v.x = rng->Rand(-1.0, 1.0);
        v.y = rng->Rand(-1.0, 1.0);
        d = v.x * v.x + v.y * v.y;
    } while (d > DAT_00a81228 && d < 0.0001);
    s = DAT_00b0ec64 / (float)sqrt(v.x * v.x + v.y * v.y);
    v.x *= s; v.y *= s;
    out->x = v.x; out->y = v.y;
}
#pragma code_seg()
