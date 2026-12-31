#include "cS3DVector3.h"

struct E15_005A6480_005A6480 { int a; int b, c; cS3DVector3 v[4]; };
#pragma code_seg(".text$005A6480")
E15_005A6480_005A6480 * __cdecl F_005A6480_005A6480(E15_005A6480_005A6480 *p, E15_005A6480_005A6480 *e, E15_005A6480_005A6480 *d)
{
    for (int n = e - p; n > 0; --n) {
        *d = *p;
        ++p; ++d;
    }
    return d;
}
#pragma code_seg()
// submitted: noratheexplora
