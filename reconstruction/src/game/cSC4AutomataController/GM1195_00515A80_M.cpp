//@@block 00515A80
#include "cS3DVector3.h"
#include "cS3DVector2.h"
#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#endif
struct G995e_Terrain { V4 V4 V4 V1 virtual float GetAltitude(float x, float z); };
extern G995e_Terrain* g995e_terrain;
float __cdecl G995e_LengthOfLine2D(const cS3DVector2& a, const cS3DVector2& b);
struct G995e_Ctl {
    V4 V4 V1
    virtual float GetRadius();
    V1
    virtual void GetPosB(cS3DVector3&);
    virtual bool TestFlag(unsigned long);
    V4 V1 V1 V1
    virtual void GetBBox(cS3DVector3&, cS3DVector3&);
    V1
    virtual void GetPosA(cS3DVector3&);
    bool GetBoundingBoxIntersection(const cS3DVector2& a, const cS3DVector2& b, cS3DVector2& out);
    bool IsPointWithinRadius(const cS3DVector3& p, float* dist);
};
#pragma code_seg(".text$00515A80")
bool G995e_Ctl::IsPointWithinRadius(const cS3DVector3& p, float* dist)
{
    bool r = false;
    cS3DVector3 mn, mx;
    GetBBox(mn, mx);
    float rad = GetRadius();
    if (mn.x - rad <= p.x && mn.z - rad <= p.z && mx.x + rad >= p.x && mx.z + rad >= p.z) {
        if (TestFlag(0x1000)) {
            float alt = g995e_terrain->GetAltitude(p.x, p.z);
            if (p.y > alt + 5.0f)
                return false;
        }
        r = true;
        if (dist) {
            cS3DVector3 pos;
            if (TestFlag(0x10)) GetPosA(pos); else GetPosB(pos);
            cS3DVector2 a, b, hit;
            a.x = pos.x; a.y = pos.z;
            b.x = p.x; b.y = p.z;
            if (GetBoundingBoxIntersection(a, b, hit)) *dist = G995e_LengthOfLine2D(hit, b);
            else *dist = G995e_LengthOfLine2D(a, b);
        }
    }
    return r;
}
#pragma code_seg()










