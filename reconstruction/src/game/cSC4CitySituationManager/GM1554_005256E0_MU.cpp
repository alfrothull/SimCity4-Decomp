//@@block 005256E0
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Xf13_005256E0 { unsigned char f0, f1; char pad_0xad[2]; float m[9]; float p[3]; float s; };
struct Cam13_005256E0 { V4 V4 V4 V1 V1 V1 virtual bool f15(int a); };
struct Obj13_005256E0 { V4 V1 virtual bool f5(); virtual bool f6(); V4 V4 virtual void GetXf(Xf13_005256E0* t); };
struct Obj13b_005256E0 { V4 V1 V1 V1 virtual void f7(cS3DVector3* v); };
struct C13_005256E0 { char p[0x9f4]; Cam13_005256E0* c; char pad_u1[0x54]; Obj13b_005256E0* b; char pad_u2[0x4c]; Obj13_005256E0* o; bool f(cS3DVector3* out); };
#pragma code_seg(".text$005256E0")
bool C13_005256E0::f(cS3DVector3* out)
{
    bool result = false;
    Cam13_005256E0* cam = c;
    if (cam)
    {
        if (cam->f15(8))
        {
            Obj13_005256E0* oo = o;
            if (oo && oo->f5() && !o->f6())
            {
                Xf13_005256E0 t;
                t.m[0] = 1.0f;
                t.m[3] = 0;
                t.m[6] = 0;
                t.m[1] = 0;
                t.m[4] = 1.0f;
                t.m[7] = 0;
                t.m[2] = 0;
                t.m[5] = 0;
                t.m[8] = 1.0f;
                t.s = 1.0f;
                t.p[0] = 0;
                t.p[1] = 0;
                t.p[2] = 0;
                t.f1 = 0;
                t.f0 = 0;
                o->GetXf(&t);
                out->x = t.p[0];
                out->y = t.p[1];
                out->z = t.p[2];
                result = true;
            }
        }
        else
        {
            Obj13b_005256E0* bb = b;
            if (bb)
            {
                bb->f7(out);
                result = true;
            }
        }
    }
    return result;
}
#pragma code_seg()







