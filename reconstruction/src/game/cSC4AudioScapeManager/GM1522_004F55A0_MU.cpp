//@@block 004F55A0
#include "cS3DVector3.h"

extern float G_b0989c_004F55A0;
struct S004F55A0_004F55A0 { cS3DVector3 a; cS3DVector3 b; int n; void F(const cS3DVector3 &p); };
#pragma code_seg(".text$004F55A0")
void S004F55A0_004F55A0::F(const cS3DVector3 &p)
{
    if (n)
    {
        b -= p;
        a = b;
        a *= G_b0989c_004F55A0 / (float)n--;
    }
}
#pragma code_seg()


