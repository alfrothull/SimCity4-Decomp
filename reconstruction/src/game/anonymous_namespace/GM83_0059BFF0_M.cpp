#include "cS3DVector3.h"

struct V83_0059BFF0 {
    cS3DVector3 *b, *e;
    unsigned size() const { return e - b; }
    cS3DVector3 &operator[](unsigned i) { return b[i]; }
};
#pragma code_seg(".text$0059BFF0")
void G83_0059BFF0(float f, V83_0059BFF0 *v)
{
    for (unsigned i = 0; i < v->size(); ++i) {
        cS3DVector3 *p = &v->b[i];
        p->x *= f;
        p->y *= f;
        p->z *= f;
    }
}
#pragma code_seg()
