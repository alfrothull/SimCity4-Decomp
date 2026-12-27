#include <vector>
#define V4_0050E620(n) virtual void vfn_0x##n##0(); virtual void vfn_0x##n##4(); virtual void vfn_0x##n##8(); virtual void vfn_0x##n##c();
struct ResourceKey_0050E620
{
    unsigned int type, group, instance;
    // codegen-only: memberwise operator=, plain form tested (implicit copy: rel 0.105 instead of 0.068)
    ResourceKey_0050E620 &operator=(const ResourceKey_0050E620 &other)
    {
        type = other.type;
        group = other.group;
        instance = other.instance;
        return *this;
    }
};

class cISC4Occupant_0050E620;

// the model instance's shared interface (a virtual base of the model classes)
class cISModelInstance_0050E620
{
public:
    virtual void vfn_0x00_0050E620();
    virtual void AddRef();
    virtual void Release();
};

class cISModelProperties_0050E620
{
public:
    V4_0050E620(0)
    virtual void SetOwner(cISC4Occupant_0050E620 *owner);
    virtual void vfn_0x14_0050E620(); virtual void vfn_0x18_0050E620(); virtual void vfn_0x1c_0050E620();
    V4_0050E620(2)
    virtual void vfn_0x30_0050E620(); virtual void vfn_0x34_0050E620();
    virtual void SetFlags(int flags);
};

class cAutomatonModel_0050E620 : public virtual cISModelInstance_0050E620
{
public:
    virtual cISModelProperties_0050E620 *GetProperties();
    virtual void vfn_0x04_0050E620(); virtual void vfn_0x08_0050E620(); virtual void vfn_0x0c_0050E620();
    V4_0050E620(1)
    virtual void SetZoomAndRotation(int zoom, int rotation);
};

class cModelSelector_0050E620
{
public:
    virtual void vfn_0x00_0050E620(); virtual void vfn_0x04_0050E620();
    virtual void Select(cISModelInstance_0050E620 *model);
    virtual cISModelInstance_0050E620 *GetSelected();
};

class cSC4View3DWin_0050E620
{
public:
    void GetZoomAndRotation(int *zoom, int *rotation);   // 0x007F66A0
};
extern cSC4View3DWin_0050E620 *gView3D_0050E620;

template <class T> class cRZAutoRefCount
{
public:
    cRZAutoRefCount &operator=(T *other);   // 0x008038D0 (out of line)
    operator T *() const { return mObject; }
private:
    T *mObject;
};

bool GetModelInstance_0050E620(const ResourceKey_0050E620 &key, cAutomatonModel_0050E620 **model);   // 0x007FEDE0

class cAutomatonBase_0050E620
{
public:
    V4_0050E620(0) V4_0050E620(1) V4_0050E620(2) V4_0050E620(3) V4_0050E620(4) V4_0050E620(5) V4_0050E620(6) V4_0050E620(7) V4_0050E620(8) V4_0050E620(9) V4_0050E620(a) V4_0050E620(b) V4_0050E620(c) V4_0050E620(d) V4_0050E620(e) V4_0050E620(f)
    V4_0050E620(10)
    virtual void vfn_0x110_0050E620(); virtual void vfn_0x114_0050E620(); virtual void vfn_0x118_0050E620();
    virtual void SetVisible_0050E620(bool visible);
    V4_0050E620(12) V4_0050E620(13) V4_0050E620(14) V4_0050E620(15) V4_0050E620(16) V4_0050E620(17) V4_0050E620(18) V4_0050E620(19)
    virtual void vfn_0x1a0_0050E620(); virtual void vfn_0x1a4_0050E620();
    virtual void Refresh_0050E620();
};
class cISC4Occupant_0050E620 { public: virtual void vfn_0x00_0050E620(); };

class cSC4Automaton_0050E620 : public cAutomatonBase_0050E620, public cISC4Occupant_0050E620
{
public:
    void PositionModel_0050E620(cISModelInstance_0050E620 *model);   // 0x005094A0
    void ReplaceModelInstance(cAutomatonModel_0050E620 *oldModel, const ResourceKey_0050E620 &key);
private:
    char pad_0x08[0x33 - 8];
    unsigned char mFlags;                       // +0x33
    char pad_0x34[0xc0 - 0x34];
    std::vector<ResourceKey_0050E620> mModelKeys;        // +0xc0
    char pad_0xcc[0x110 - 0xcc];
    std::vector<cAutomatonModel_0050E620 *> mModels;     // +0x110
    char pad_0x11c[0x128 - 0x11c];
    unsigned int mModelInstanceId;              // +0x128
    cRZAutoRefCount<cISModelInstance_0050E620> mActiveModel;   // +0x12c
    char pad_0x130[0x18c - 0x130];
    cModelSelector_0050E620 mSelector;                   // +0x18c
};
#pragma code_seg(".text$0050E620")
void cSC4Automaton_0050E620::ReplaceModelInstance(cAutomatonModel_0050E620 *oldModel, const ResourceKey_0050E620 &key)
{
    bool reselect = false;
    if (key.instance == mModelInstanceId)
        return;
    mModelInstanceId = key.instance;
    if (!mModels.empty())
    {
        cISModelInstance_0050E620 *first = mModels.front();
        if (mSelector.GetSelected() == first)
        {
            reselect = true;
            mSelector.Select(0);
        }
    }
    bool visible = (mFlags >> 1) & 1;
    if (visible)
        SetVisible_0050E620(false);

    int index = 0;
    std::vector<cAutomatonModel_0050E620 *>::iterator it;
    for (it = mModels.begin(); it != mModels.end(); ++it, ++index)
    {
        if (*it == oldModel)
            break;
    }

    cAutomatonModel_0050E620 *model = 0;
    if (!GetModelInstance_0050E620(key, &model) && key.type == 0x29a5d1ec)
    {
        ResourceKey_0050E620 spriteKey;
        spriteKey.group = key.group;
        spriteKey.instance = key.instance;
        spriteKey.type = 0x5ad0e817;
        GetModelInstance_0050E620(spriteKey, &model);
    }
    if (model)
    {
        cISModelProperties_0050E620 *properties = model->GetProperties();
        // codegen-only: named owner pointer, as in the integrated 0050E8B0, which has the same calls
        // in the same registers (SetOwner(this) gives rel 0.068: a register rotation up to PositionModel_0050E620)
        cISC4Occupant_0050E620 *owner = this;
        properties->SetOwner(owner);
        properties->SetFlags(1);
        int zoom, rotation;
        gView3D_0050E620->GetZoomAndRotation(&zoom, &rotation);
        model->SetZoomAndRotation(zoom, rotation);
        PositionModel_0050E620(model);
        if (it != mModels.end())
        {
            mModels.erase(it);
            if (oldModel)
            {
                if (mActiveModel == oldModel)
                    mActiveModel = 0;
                oldModel->Release();
            }
            mModels.insert(it, model);
        }
        else
        {
            mModels.push_back(model);
        }
        mModelKeys[index] = key;
    }
    if (visible)
        SetVisible_0050E620(true);
    if (reselect && !mModels.empty())
        mSelector.Select(mModels.front());
    Refresh_0050E620();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
