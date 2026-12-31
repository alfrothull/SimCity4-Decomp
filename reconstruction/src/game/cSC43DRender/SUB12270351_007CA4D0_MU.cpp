#include "SC4DrawContext.h"

struct ViewRect_007CA4D0
{
    int left, top, right, bottom;
    void Set(int l, int t, int r, int b) { left = l; top = t; right = r; bottom = b; }
};
class cSC4CameraControl_007CA4D0
{
public:
    void UpdateCameraPosition(float x, float y);   // 007CDA20
};
class cS3DCamera_007CA4D0
{
public:
    void UnsetSubWindow();   // 007FF0B0
};
class cRZTimer_007CA4D0
{
public:
    void Reset();   // 0088FF0A
    char pad_0x0[0x18];
};
class ViewFrustum_007CA4D0
{
public:
    void Build(const void *origin, const void *extent);   // 007F9F50
};
struct RenderOptions_007CA4D0
{
    char pad_0x0[0x21c];
    bool field_0x21c;
};
struct RenderOwner_007CA4D0
{
    char pad_0x0[0xc];
    RenderOptions_007CA4D0 *options;
};
struct ViewSettings_007CA4D0
{
    char pad_0x0[0x3c];
    bool drawDynamicView;   // +0x3c
};
struct ViewSettingsOwner_007CA4D0
{
    char pad_0x0[0xc];
    ViewSettings_007CA4D0 *settings;
};
class BufferRegions_007CA4D0   // video memory copies
{
public:
    virtual void vfn_0x00_007CA4D0();
    virtual void vfn_0x04_007CA4D0();
    virtual void vfn_0x08_007CA4D0();
    virtual void vfn_0x0c_007CA4D0();
    virtual void vfn_0x10_007CA4D0();
    virtual void vfn_0x14_007CA4D0();
    virtual void vfn_0x18_007CA4D0();
    virtual void CopyRegion(int region, int sourceX, int sourceY, int width, int height, int destX, int destY);   // +0x1c
};
#define SLOT_NAME2(a, b) a##b
#define SLOT_NAME(a, b) SLOT_NAME2(a, b)
#define SLOT virtual void SLOT_NAME(vfn_unknown, __COUNTER__)();
#define SLOTS5 SLOT SLOT SLOT SLOT SLOT
#define SLOTS25 SLOTS5 SLOTS5 SLOTS5 SLOTS5 SLOTS5
class GraphicsDriver_007CA4D0
{
public:
    SLOTS25 SLOTS25 SLOTS25
    virtual void vfn_0x12c();
};
extern BufferRegions_007CA4D0 *DAT_00b4e1f0_007CA4D0;
extern int DAT_00b4e1e4_007CA4D0;   // color region
extern int DAT_00b4e1e8_007CA4D0;   // depth region
extern GraphicsDriver_007CA4D0 *DAT_00b4e1ec_007CA4D0;
extern ViewSettingsOwner_007CA4D0 *DAT_00b43cc4_007CA4D0;
class cSC43DRender_007CA4D0
{
public:
    SLOTS5 SLOTS5 SLOTS5 SLOTS5 SLOT SLOT SLOT SLOT
    virtual int Set3DCameraView_007CA4D0();   // +0x60
    virtual int Set2DCameraView_007CA4D0();   // +0x64
    virtual int SetUICameraView_007CA4D0();   // +0x68
    void DoTranslatedViewUpdate(int dx, int dy);
    void UpdateViewportRect_007CA4D0(ViewRect_007CA4D0 *area);                            // 007C94C0
    bool SaveBackingStore_007CA4D0(int left, int top, int width, int height);    // 007C2960
    void DrawPreDynamicView_007CA4D0();                                          // 007C3E10
    int DrawDynamicView_007CA4D0();                                              // 007C7830
    void DrawPostDynamicView_007CA4D0();                                         // 007C3E50

    char pad_0x4[0x44];
    RenderOwner_007CA4D0 *owner;             // +0x48
    char pad_0x4c[0x19];
    bool backingStoreSaved;         // +0x65
    char pad_0x66[2];
    int viewportWidth;              // +0x68
    int viewportHeight;             // +0x6c
    int field_0x70[2];
    int field_0x78[2];
    float cameraX, cameraY;         // +0x80
    cS3DCamera_007CA4D0 *camera;             // +0x88
    cSC4CameraControl_007CA4D0 *cameraControl;   // +0x8c
    char pad_0x90[0x48];
    cS3DCamera_007CA4D0 *field_0xd8;
    int field_0xdc;
    char pad_0xe0[8];
    bool lightingEnabled;           // +0xe8
    bool fogEnabled;                // +0xe9
    char pad_0xea[2];
    float fogColor[5];              // +0xec, TODO(layout): count guessed
    float fogStart, fogEnd;         // +0x100
    bool inUpdate;                  // +0x108
    char pad_0x109[0xb];
    ViewFrustum_007CA4D0 *frustum;           // +0x114
    char pad_0x118[4];
    SC4DrawContext *drawContext;    // +0x11c
    char pad_0x120[0x40];
    bool field_0x160;
    char pad_0x161[0x13];
    bool field_0x174;
    char pad_0x175[0x88];
    bool field_0x1fd;
    char pad_0x1fe[2];
    ViewRect_007CA4D0 unchangedArea;         // +0x200
    char pad_0x210[8];
    cRZTimer_007CA4D0 timer;                 // +0x218
    char pad_0x230[0x28];
    int field_0x258;
    int field_0x25c;
};
#pragma code_seg(".text$007CA4D0")
void cSC43DRender_007CA4D0::DoTranslatedViewUpdate(int dx, int dy)
{
    if (inUpdate)
        return;
    inUpdate = true;
    int direction = 0;
    if (dx > 0)
        direction = 2;
    else if (dx < 0)
        direction = 1;
    if (dy > 0)
        direction |= 4;
    else if (dy < 0)
        direction |= 8;
    ViewRect_007CA4D0 kept;
    ViewRect_007CA4D0 exposed[2];
    kept.Set(0, 0, viewportWidth, viewportHeight);
    drawContext->field_0x20 = 3;
    field_0x258 = 0;
    field_0x25c = 0;
    cameraControl->UpdateCameraPosition(cameraX, cameraY);
    drawContext->SetDefaultRenderStateUnilaterally();
    Set3DCameraView_007CA4D0();
    if (fogEnabled)
        drawContext->SetFog(true, fogColor, fogStart, fogEnd);
    if (lightingEnabled)
        drawContext->SetLighting(true);
    else
        drawContext->SetLighting(false);
    int sourceX, sourceY, width, height, destX, destY;
    if (direction == 1)
    {
        sourceX = 0;
        sourceY = 0;
        width = viewportWidth + dx;
        height = viewportHeight;
        destX = -dx;
        destY = 0;
        exposed[0].Set(0, 0, -dx, height);
        exposed[1].Set(0, 0, 0, 0);
        kept.left = -dx;
    }
    else if (direction == 2)
    {
        sourceX = dx;
        sourceY = 0;
        width = viewportWidth - dx;
        height = viewportHeight;
        destX = 0;
        destY = 0;
        exposed[0].Set(width, 0, viewportWidth, height);
        exposed[1].Set(0, 0, 0, 0);
        kept.right = width;
    }
    else if (direction == 8)
    {
        sourceX = 0;
        sourceY = -dy;
        width = viewportWidth;
        height = viewportHeight + dy;
        destX = 0;
        destY = 0;
        exposed[0].Set(0, height, width, viewportHeight);
        exposed[1].Set(0, 0, 0, 0);
        kept.bottom = height;
    }
    else if (direction == 4)
    {
        sourceX = 0;
        sourceY = 0;
        width = viewportWidth;
        height = viewportHeight - dy;
        destX = 0;
        destY = dy;
        exposed[0].Set(0, 0, width, destY);
        exposed[1].Set(0, 0, 0, 0);
        kept.top = destY;
    }
    else if (direction == 9)
    {
        sourceX = 0;
        sourceY = -dy;
        width = viewportWidth + dx;
        height = viewportHeight + dy;
        destX = -dx;
        destY = 0;
        exposed[0].Set(0, 0, -dx, viewportHeight);
        exposed[1].Set(-dx, height, viewportWidth, viewportHeight);
        kept.left = -dx;
        kept.bottom = height;
    }
    else if (direction == 5)
    {
        sourceX = 0;
        sourceY = 0;
        width = viewportWidth + dx;
        height = viewportHeight - dy;
        destX = -dx;
        destY = dy;
        exposed[0].Set(0, 0, -dx, viewportHeight);
        exposed[1].Set(-dx, 0, viewportWidth, destY);
        kept.left = -dx;
        kept.top = destY;
    }
    else if (direction == 10)
    {
        sourceX = dx;
        sourceY = -dy;
        width = viewportWidth - dx;
        height = viewportHeight + dy;
        destX = 0;
        destY = 0;
        exposed[0].Set(width, 0, viewportWidth, viewportHeight);
        exposed[1].Set(0, height, width, viewportHeight);
        kept.right = width;
        kept.bottom = height;
    }
    else if (direction == 6)
    {
        sourceX = dx;
        sourceY = 0;
        width = viewportWidth - dx;
        height = viewportHeight - dy;
        destX = 0;
        destY = dy;
        exposed[0].Set(width, 0, viewportWidth, viewportHeight);
        exposed[1].Set(0, 0, width, destY);
        kept.right = width;
        kept.top = destY;
    }
    DAT_00b4e1f0_007CA4D0->CopyRegion(DAT_00b4e1e4_007CA4D0, sourceX, sourceY, width, height, destX, destY);
    DAT_00b4e1f0_007CA4D0->CopyRegion(DAT_00b4e1e8_007CA4D0, sourceX, sourceY, width, height, destX, destY);
    UpdateViewportRect_007CA4D0(&exposed[0]);
    UpdateViewportRect_007CA4D0(&exposed[1]);
    DAT_00b4e1ec_007CA4D0->vfn_0x12c();
    camera->UnsetSubWindow();
    field_0xd8->UnsetSubWindow();
    field_0xdc = 0;
    field_0x1fd = true;
    unchangedArea = kept;
    timer.Reset();
    backingStoreSaved = SaveBackingStore_007CA4D0(0, 0, viewportWidth, viewportHeight);
    if (!owner->options->field_0x21c)
    {
        frustum->Build(field_0x70, field_0x78);
        field_0x160 = false;
        field_0x174 = false;
    }
    Set3DCameraView_007CA4D0();
    if (DAT_00b43cc4_007CA4D0->settings->drawDynamicView)
    {
        DrawPreDynamicView_007CA4D0();
        DrawDynamicView_007CA4D0();
        DrawPostDynamicView_007CA4D0();
    }
    drawContext->SetLighting(false);
    drawContext->SetFog(false, 0, 3.4028235e38f, 3.4028235e38f);
    SetUICameraView_007CA4D0();
    drawContext->field_0x20 = 0;
    inUpdate = false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
