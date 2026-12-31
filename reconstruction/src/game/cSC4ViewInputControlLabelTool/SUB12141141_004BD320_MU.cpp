#include "cS3DVector3.h"
#define CC
//@@block 004BD320
#ifndef VP_
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#endif
struct A3Terr_004BD320 { V64 V16 V4 V4 V4 V1 V1 V1 virtual void ToCell(float x, float z, int* cx, int* cz); };
struct A3Lots_004BD320 { V16 V16 V1 V1 virtual bool IsRoad(int cx, int cz); };
struct A3Occ_004BD320 { V4 V4 virtual bool IsType(int t); virtual bool HasFlag(int f); };
struct A3OccMgr_004BD320 { V4 V4 virtual A3Occ_004BD320* Get(int cx, int cz, int t, int f); };
struct A3Xf_004BD320 { V4 V4 V1 virtual void SetPos(cS3DVector3* p); };
struct A3Decal_004BD320 { V1 V1 V1 virtual A3Xf_004BD320* GetXf(); V1 V1 virtual void SetScale(float s); V1 virtual void SetColor(cS3DVector3 c); virtual void SetOrient(int o); };
extern A3Terr_004BD320* A3_g_b43cec_004BD320;
extern A3Lots_004BD320* A3_g_b43cf4_004BD320;
extern A3OccMgr_004BD320* A3_g_b43d54_004BD320;
struct A3Tool_004BD320 {
    char p0[0x40]; unsigned f40;
    void FindAvenue_004BD320(cS3DVector3* pos, int* orient);
    void FindRoad_004BD320(cS3DVector3* pos, int* orient);
    void UpdateTextDecal(cS3DVector3 pos, A3Decal_004BD320* decal);
};
#pragma code_seg(".text$004BD320")
void A3Tool_004BD320::UpdateTextDecal(cS3DVector3 pos, A3Decal_004BD320* decal)
{
    if (decal == 0)
        return;
    int cx, cz;
    A3_g_b43cec_004BD320->ToCell(pos.x, pos.z, &cz, &cx);
    bool road = A3_g_b43cf4_004BD320->IsRoad(cz, cx);
    A3Occ_004BD320* occ = A3_g_b43d54_004BD320->Get(cz, cx, 0x44b, 0);
    int o = f40;
    float scale = 2.0f;
    cS3DVector3 c;
    if (road) { c.x = 0.5f; c.y = 0.5f; c.z = 1.0f; }
    else if (occ) {
        c.x = 1.0f; c.y = 230.0f / 255.0f; c.z = 0.0f;
        if (occ->IsType(0x40)) { int t; FindAvenue_004BD320(&pos, &t); o = t; }
        else { scale = occ->HasFlag(0x403) ? 0.8f : 0.64f; { int t; FindRoad_004BD320(&pos, &t); o = t; } }
    }
    else { c.x = 0.5f; c.y = 1.0f; c.z = 0.5f; }
    decal->SetColor(c);
    decal->SetScale(scale);
    decal->GetXf()->SetPos(&pos);
    decal->SetOrient(o);
}
#pragma code_seg()
// submitted: noratheexplora
