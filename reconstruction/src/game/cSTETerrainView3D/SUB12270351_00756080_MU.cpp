#include "cIGZMessageTarget.h"
struct SC4Rect_00756080 {
    int left, top, right, bottom;
    void Union(const SC4Rect_00756080* a, const SC4Rect_00756080* b);                       // 0x4665C0
};
extern int DAT_00b4c744_00756080;                                                  // terrain vertex counts
extern int DAT_00b4c748_00756080;
class cRZSystemService_00756080 {
public:
    virtual void vfn_0x00_4_00756080();
    int refCount;
};
class cISTETerrainView_00756080 {
public:
    virtual void vfn_0x00_c_00756080(); virtual void vfn_0x04_00756080(); virtual void vfn_0x08_00756080(); virtual void vfn_0x0c_00756080();
    virtual void vfn_0x10_00756080(); virtual void vfn_0x14_00756080(); virtual void vfn_0x18_00756080(); virtual void vfn_0x1c_00756080();
    virtual void vfn_0x20_00756080(); virtual void vfn_0x24_00756080(); virtual void vfn_0x28_00756080(); virtual void vfn_0x2c_00756080();
    virtual void SetWaterGlareStatus(bool enabled);                       // +0x30
};
class cSTETerrainView3D_00756080 : public cIGZMessageTarget, public cRZSystemService_00756080, public cISTETerrainView_00756080 {
public:
    char pad_0x10[0x38];
    bool updateRectEmpty;                                                 // +0x48
    bool waterGlare;                                                      // +0x49
    SC4Rect_00756080 updateRect;                                                   // +0x4c

    // 0x756000 (integrated): no rectangle means the whole terrain
    void AddUpdateRect_00756080(const SC4Rect_00756080* area)
    {
        SC4Rect_00756080 rect;
        if (!area) {
            rect.left = 0;
            rect.top = 0;
            rect.right = DAT_00b4c744_00756080;
            rect.bottom = DAT_00b4c748_00756080;
        } else
            rect = *area;
        if (updateRectEmpty) {
            updateRectEmpty = false;
            updateRect = rect;
        } else
            updateRect.Union(&updateRect, &rect);
    }
    virtual void SetWaterGlareStatus(bool enabled);
};
#pragma code_seg(".text$00756080")
void cSTETerrainView3D_00756080::SetWaterGlareStatus(bool enabled)
{
    if (enabled != waterGlare) {
        waterGlare = enabled;
        AddUpdateRect_00756080(0);
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
