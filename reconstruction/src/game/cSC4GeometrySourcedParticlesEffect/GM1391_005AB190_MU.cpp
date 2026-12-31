//@@block 005AB190
#include "cS3DVector3.h"

extern "C" void *__cdecl memset(void *, int, unsigned int);
#pragma intrinsic(memset)
struct PDesc_005AB190 {
    char pad_u1[8]; unsigned char flags; char pad_0x9[0x14 - 9]; float life; char pad_0x18[0xd0 - 0x18];
    int geom; unsigned char drawMode; char pad_0xd5[0xf0 - 0xd5]; float radius;
    void AddRef();
    void Release();
};
extern cS3DVector3 DAT_00b0a580_005AB190;
template<class T> __forceinline const T &MaxT_005AB190(const T &a, const T &b) { return a < b ? b : a; }
struct A9_005AB190_005AB190 { int a[9];
    void Clear() { a[0] = 0; a[1] = 0; a[2] = 0; a[3] = 0; a[4] = 0; a[5] = 0; a[6] = 0; a[7] = 0; a[8] = 0; } };
#pragma pack(push, 4)
struct GSPEffect_005AB190 {
    char pad_u2[0x24]; PDesc_005AB190 *desc; char pad_0x28[0x88 - 0x28]; int i88; char pad_0x8c[0xb4 - 0x8c];
    cS3DVector3 vb4; char pad_0xc0[0x130 - 0xc0]; double d130; char pad_0x138[0x194 - 0x138];
    A9_005AB190_005AB190 a194; char pad_0x1b8[0x1cc - 0x1b8]; float f1cc, f1d0; cS3DVector3 v1d4;
    char pad_0x1e0[0x21a - 0x1e0]; unsigned char b21a; char pad_0x21b[0x22c - 0x21b]; unsigned char b22c;
    char pad_0x22d[0x258 - 0x22d]; unsigned char b258; char pad_0x259[3]; cS3DVector3 v25c; float f268;
    void SetDrawMode_005AB190(int m);
    void SetGeometrySource_005AB190(int g);
    void SetDescription(PDesc_005AB190 *d);
};
#pragma pack(pop)
#pragma code_seg(".text$005AB190")
void GSPEffect_005AB190::SetDescription(PDesc_005AB190 *d)
{
    if (d->flags & 1)
    {
        PDesc_005AB190 *old = desc;
        if (d != old)
        {
            d->AddRef();
            desc = d;
            if (old)
            {
                old->Release();
            }
        }
        b21a = 0;
        SetDrawMode_005AB190(desc->drawMode);
        float lo = 1e-06f;
        const float &l = MaxT_005AB190(lo, desc->life);
        d130 = 1.0f / l;
        i88 = -1;
        f1cc = 1.0f;
        f1d0 = 1.0f;
        v1d4 = DAT_00b0a580_005AB190;
        b258 = 0;
        b22c = 0;
        a194.Clear();
        float r = desc->radius;
        f268 = r * r * 1024.0f;
        int g = d->geom;
        if (g != 0 && g != -1)
        {
            SetGeometrySource_005AB190(g);
            v25c = vb4;
        }
    }
}
#pragma code_seg()




