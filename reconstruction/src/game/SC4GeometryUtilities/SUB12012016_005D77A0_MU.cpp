//@@block 005D77A0
#include <math.h>
#include "cS3DVector2.h"
#pragma code_seg(".text$005D77A0")
void G409_005D77A0_005D77A0(const cS3DVector2 *c, const cS3DVector2 *p, float a, cS3DVector2 *out)
{
    cS3DVector2 d;
    d.x = p->x - c->x;
    d.y = p->y - c->y;
    float co = cos(a);
    float si = sin(a);
    float x = d.x;
    d.x = co * x - si * d.y;
    d.y = x * si + co * d.y;
    d.x += c->x;
    d.y += c->y;
    out->x = d.x;
    out->y = d.y;
}
#pragma code_seg()
// submitted: wave9-c; model claude-opus-5-5
