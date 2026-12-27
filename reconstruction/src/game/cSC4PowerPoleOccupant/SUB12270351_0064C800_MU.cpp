//@@block 0064C800
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#include <math.h>
#include <vector>
#include <hash_map>
#pragma intrinsic(sqrt)
struct Vec3_0064C800 {
    float x, y, z;
    inline Vec3_0064C800() {}
    inline Vec3_0064C800(const Vec3_0064C800 &o) : x(o.x), y(o.y), z(o.z) {}
    inline Vec3_0064C800 &operator=(const Vec3_0064C800 &o) { x = o.x; y = o.y; z = o.z; return *this; }
    inline Vec3_0064C800(float a, float b, float c) : x(a), y(b), z(c) {}
    inline void Set(const float &a, const float &b, const float &c) { x = a; y = b; z = c; }
};
inline Vec3_0064C800 Modulate_0064C800(const Vec3_0064C800 &a, const Vec3_0064C800 &b) { return Vec3_0064C800(a.x * b.x, a.y * b.y, a.z * b.z); }
struct Col4_0064C800 { Vec3_0064C800 c; float a; };
struct DCtx_0064C800 {
    char p0[0x14]; int i14; int i18; char p1c[0x54 - 0x1c]; Col4_0064C800 *colors;
    void SetRenderState(void *rs);
    void ResetModelViewTransform();
    void SetShade(const Vec3_0064C800 &c);
    void SetTexFiltering(int a, int b, int c);
    int SetTexWrapModes(int a, int b, int c);
    void SetTexture(int tex, int stage);
    void DrawPrims(int type, int fmt, int count, struct Vert64_0064C800 *v);
    void ResetShade();
};
struct Vert64_0064C800 { Vec3_0064C800 p; float n[3]; };
typedef std::vector<Vert64_0064C800> VArr_0064C800;
struct PModel_0064C800 { V4 V4 V4 virtual void Draw(DCtx_0064C800 *ctx, int f); V1 V1 V1 virtual void SetXf(void *x); };
struct PPOccData_0064C800 {
    V16 V1 V1 virtual void Setup_0064C800(DCtx_0064C800 *ctx);
    char p4[0x54 - 4]; char x54; unsigned char idx55; char p56[0xbc - 0x56];
    PModel_0064C800 *model; int c0; int c4; char pc8[0xe8 - 0xc8]; VArr_0064C800 floor; VArr_0064C800 walls[2]; char p10c[0x120 - 0x10c];
    bool LoadModel_0064C800();
    void CreateFloor_0064C800();
    void CreateWalls_0064C800();
    void DrawPowerlines_0064C800(DCtx_0064C800 *ctx);
};
struct IRend_0064C800 { V16 V4 V1 V1 virtual void Xform(Vec3_0064C800 *out, const Vec3_0064C800 *n, const Vec3_0064C800 *p); };
struct cISC43DRender_0064C800 { V4 V4 V1 virtual IRend_0064C800 *Get(); };
typedef std::hash_map<unsigned int, int **> tTextureMap_0064C800;
extern tTextureMap_0064C800 DAT_00b46784_0064C800;
extern int DAT_00b0c0a8_0064C800;
extern Vec3_0064C800 DAT_00b0c0b0_0064C800;
extern float DAT_00b0c0ac_0064C800;
extern float DAT_00b46778_0064C800;
extern int DAT_00b4677c_0064C800;
extern cISC43DRender_0064C800 *DAT_00b43dd0_0064C800;
void __cdecl GetNormalToTriangle_0064C800(Vec3_0064C800 *a, Vec3_0064C800 *b, Vec3_0064C800 *c, Vec3_0064C800 *n);
inline void Norm_0064C800(Vec3_0064C800 &v)
{
    float s = DAT_00b0c0ac_0064C800 / (float)sqrt(v.z * v.z + v.y * v.y + v.x * v.x);
    v.x *= s; v.y *= s; v.z *= s;
}
struct IDrawable_0064C800 { virtual int Draw(DCtx_0064C800 *ctx, bool lit); };
struct PPOcc_0064C800 : PPOccData_0064C800, IDrawable_0064C800 { virtual int Draw(DCtx_0064C800 *ctx, bool lit); };
#pragma code_seg(".text$0064C800")
int PPOcc_0064C800::Draw(DCtx_0064C800 *ctx, bool lit)
{
    if (!model)
    {
        LoadModel_0064C800();
        CreateFloor_0064C800();
        CreateWalls_0064C800();
    }
    Vec3_0064C800 color;
    if (lit)
    {
        color = ctx->colors[idx55].c;
    }
    else
    {
        color = DAT_00b0c0b0_0064C800;
    }
    if (DAT_00b0c0a8_0064C800 != ctx->i14 || c4 != ctx->i14 || c0 != ctx->i18)
    {
        Setup_0064C800(ctx);
    }
    PModel_0064C800 *poleModel = model;
    if (poleModel)
    {
        poleModel->SetXf(&x54);
        model->Draw(ctx, 0);
    }
    ctx->SetRenderState(&DAT_00b4677c_0064C800);
    ctx->ResetModelViewTransform();
    Vec3_0064C800 normal(DAT_00b46778_0064C800, DAT_00b46778_0064C800, DAT_00b46778_0064C800);
    Vec3_0064C800 tri[3];
    Vert64_0064C800 *floorVertices = floor.begin();
    tri[0].Set(floorVertices[0].p.x, floorVertices[0].p.y, floorVertices[0].p.z);
    tri[1].Set(floorVertices[1].p.x, floorVertices[1].p.y, floorVertices[1].p.z);
    tri[2].Set(floorVertices[2].p.x, floorVertices[2].p.y, floorVertices[2].p.z);
    GetNormalToTriangle_0064C800(&tri[0], &tri[1], &tri[2], &normal);
    Norm_0064C800(normal);
    IRend_0064C800 *renderer = DAT_00b43dd0_0064C800->Get();
    Vec3_0064C800 light;
    renderer->Xform(&light, &normal, &tri[0]);
    ctx->SetShade(Modulate_0064C800(color, light));
    tTextureMap_0064C800::iterator texture = DAT_00b46784_0064C800.find(0x912220e);
    ctx->SetTexFiltering(1, 1, 0);
    ctx->SetTexWrapModes(2, 2, 0);
    ctx->SetTexture(**texture->second, 0);
    ctx->DrawPrims(6, 10, floor.size(), floor.begin());
    ctx->ResetShade();
    texture = DAT_00b46784_0064C800.find(0x8080004);
    ctx->SetTexFiltering(1, 1, 0);
    ctx->SetTexWrapModes(3, 3, 0);
    ctx->SetTexture(**texture->second, 0);
    for (int i = 0; i < 2; ++i)
    {
        Vert64_0064C800 *wallVertices = walls[i].begin();
        tri[0].Set(wallVertices[0].p.x, wallVertices[0].p.y, wallVertices[0].p.z);
        tri[1].Set(wallVertices[1].p.x, wallVertices[1].p.y, wallVertices[1].p.z);
        tri[2].Set(wallVertices[2].p.x, wallVertices[2].p.y, wallVertices[2].p.z);
        GetNormalToTriangle_0064C800(&tri[0], &tri[1], &tri[2], &normal);
        Norm_0064C800(normal);
        Vec3_0064C800 wallLight;
        renderer->Xform(&wallLight, &normal, &tri[0]);
        ctx->SetShade(Modulate_0064C800(wallLight, color));
        ctx->DrawPrims(6, 10, walls[i].size(), walls[i].begin());
    }
    ctx->ResetShade();
    DrawPowerlines_0064C800(ctx);
    return 1;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
