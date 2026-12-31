//@@block 0049CC60
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

struct Pt85_0049CC60 { float x, z; };
struct Xf85_0049CC60 {
    unsigned char ver;
    unsigned char flags;
    float m[9];
    cS3DVector3 pos;
    float scale;
    __forceinline Xf85_0049CC60()
    {
        m[0] = 1.0f; m[3] = 0; m[6] = 0;
        m[1] = 0; m[4] = 1.0f; m[7] = 0;
        m[2] = 0; m[5] = 0; m[8] = 1.0f;
        scale = 1.0f;
        pos.x = 0; pos.y = 0; pos.z = 0;
        flags = 0;
        ver = 0;
    }
};
struct Occ85_0049CC60 {
    V1 V1
    virtual void Release();
    virtual void S3(int);
    V4
    virtual void S8(Xf85_0049CC60*);
};
struct M1_85_0049CC60 { V4 V1 V1 V1 virtual bool S7(unsigned, Occ85_0049CC60**); };
struct M2_85_0049CC60 { V4 V4 V4 V1 virtual float S13(float, float); };
extern M1_85_0049CC60* g_pOccMgr85_0049CC60;
extern M2_85_0049CC60* g_pAlt85_0049CC60;

#pragma code_seg(".text$0049CC60")
void __cdecl PlaceOcc85_0049CC60(unsigned id, const Pt85_0049CC60* pt, float yoff, bool keep, Occ85_0049CC60** out)
{
    M1_85_0049CC60* a = g_pOccMgr85_0049CC60;
    M2_85_0049CC60* b = g_pAlt85_0049CC60;
    *out = 0;
    if (a && b && a->S7(id, out))
    {
        Xf85_0049CC60 t;
        {
            cS3DVector3 p;
            p.x = pt->x;
            p.z = pt->z;
            p.y = b->S13(p.x, p.z) + yoff;
            t.pos.y = p.y;
            t.pos.x = p.x;
            t.pos.z = p.z;
        }
        t.flags |= 1;
        t.ver++;
        (*out)->S8(&t);
        (*out)->S3(0);
        if (!keep)
        {
            (*out)->Release();
            *out = 0;
        }
    }
}
#pragma code_seg()


