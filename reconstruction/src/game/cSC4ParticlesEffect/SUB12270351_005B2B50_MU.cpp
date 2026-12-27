#include "cRZAutoRefCount.h"

typedef unsigned int uint32_t;

// The two reference-counted game classes below are released without a virtual call.
class cSC4ParticlesDescription_005B2B50 {
public:
    uint32_t AddRef();
    uint32_t Release();    // 0x005B1C80
};
class cSharedObject_008090E0_005B2B50 {
public:
    uint32_t AddRef();
    uint32_t Release();    // 0x008090E0
};

class cIGZUnknown {
public:
    virtual bool QueryInterface(uint32_t iid, void **out);
    virtual uint32_t AddRef();
    virtual uint32_t Release();
};

// Value of a vector component that has not been set. The default constructor below copies it straight into each
// component; where it is passed as an argument the binary copies its bits into a temporary first.
union tUnsetComponent_005B2B50 {
    int bits;
    float value;
};
extern tUnsetComponent_005B2B50 DAT_00b22d70_005B2B50;

inline float UnsetValue_005B2B50()
{
    union { int bits; float value; } unset;
    unset.bits = DAT_00b22d70_005B2B50.bits;
    return unset.value;
}

struct cS3DVector3_005B2B50 {
    float x, y, z;
    cS3DVector3_005B2B50() : x(DAT_00b22d70_005B2B50.value), y(DAT_00b22d70_005B2B50.value), z(DAT_00b22d70_005B2B50.value) {}
    explicit cS3DVector3_005B2B50(const float &v) : x(v), y(v), z(v) {}
    cS3DVector3_005B2B50(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    cS3DVector3_005B2B50(const cS3DVector3_005B2B50 &other) : x(other.x), y(other.y), z(other.z) {}
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    float &operator[](int i) { return (&x)[i]; }
};
extern cS3DVector3_005B2B50 DAT_00b0a668_005B2B50;    // (1, 1, 1)

struct cS3DMatrix3_005B2B50 {
    cS3DVector3_005B2B50 rows[3];
    // codegen-only: __forceinline because the implicit ctor stays a call; the original expands it here
    __forceinline cS3DMatrix3_005B2B50() {}
    void SetColumn_005B2B50(int i, const cS3DVector3_005B2B50 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
    void SetIdentity()
    {
        SetColumn_005B2B50(0, cS3DVector3_005B2B50(1.0f, 0.0f, 0.0f));
        SetColumn_005B2B50(1, cS3DVector3_005B2B50(0.0f, 1.0f, 0.0f));
        SetColumn_005B2B50(2, cS3DVector3_005B2B50(0.0f, 0.0f, 1.0f));
    }
};

struct cS3DTransform_005B2B50 {
    unsigned char changeCount_005B2B50;
    unsigned char changeFlags_005B2B50;
    cS3DMatrix3_005B2B50 rotation;    // +0x04
    cS3DVector3_005B2B50 position;    // +0x28
    float scale;             // +0x34
    // codegen-only: __forceinline because plain inline leaves a call; the original expands it here
    __forceinline cS3DTransform_005B2B50() : changeCount_005B2B50(0), changeFlags_005B2B50(0) { SetIdentity(); }
    void SetIdentity()
    {
        rotation.SetIdentity();
        scale = 1.0f;
        position.Set(0.0f, 0.0f, 0.0f);
        changeFlags_005B2B50 = 0;
        changeCount_005B2B50 = 0;
    }
};

struct cS3DBox3_005B2B50 {
    cS3DVector3_005B2B50 min;
    cS3DVector3_005B2B50 max;
    // an empty box: the minimum is above the maximum
    cS3DBox3_005B2B50() { min.Set(1.0f, 1.0f, 1.0f); max.Set(0.0f, 0.0f, 0.0f); }
};

// Interface at offset 0 (table 0x00A9EBE4), slots not named yet.
class cISC4VisualEffect_005B2B50 {
public:
    virtual void vfn_0x00_005B2B50();
};

// Second base, constructor 0x005B9F00 (table 0x00AA0F48).
class cEffectBase_005B9F00_005B2B50 {
public:
    cEffectBase_005B9F00_005B2B50();
    virtual void vfn_0x00_005B2B50();

    char pad_0x04[0x1c];
};

// Member object, constructor 0x005EC690 (table 0x00AA44AC).
class cEffectState_005EC690_005B2B50 {
public:
    cEffectState_005EC690_005B2B50();

    uint32_t pad_0x00[16];
};

class cSC4ParticlesEffect_005B2B50_005B2B50 : public cISC4VisualEffect_005B2B50, public cEffectBase_005B9F00_005B2B50 {
public:
    cSC4ParticlesEffect_005B2B50_005B2B50();
    virtual void vfn_0x00_005B2B50();

    // the destructor 0x005A62B0 releases the members at 0x24, 0x6c, 0x1ec and 0x1f0
    cRZAutoRefCount<cSC4ParticlesDescription_005B2B50> mDescription;    // +0x24
    cEffectState_005EC690_005B2B50 mState;    // +0x28
    uint32_t object_0x68_005B2B50;
    cRZAutoRefCount<cSharedObject_008090E0_005B2B50> object_0x6c;
    cS3DVector3_005B2B50 vector_0x70;
    cS3DVector3_005B2B50 vector_0x7c;
    uint32_t field_0x88;             // not set here
    cS3DTransform_005B2B50 transform_0x8c;
    cS3DTransform_005B2B50 transform_0xc4;
    cS3DVector3_005B2B50 vector_0xfc_005B2B50;
    uint32_t pad_0x108[6];           // not set here
    double time_0x120_005B2B50;
    double pad_0x128;                // not set here
    double time_0x130_005B2B50;
    uint32_t field_0x138;            // not set here
    cS3DVector3_005B2B50 vector_0x13c_005B2B50;
    uint32_t field_0x148_005B2B50;
    uint32_t field_0x14c;            // not set here
    cS3DVector3_005B2B50 vector_0x150_005B2B50;
    uint32_t field_0x15c;            // not set here
    cS3DVector3_005B2B50 vector_0x160;
    cS3DVector3_005B2B50 vector_0x16c_005B2B50;
    cS3DVector3_005B2B50 vector_0x178_005B2B50;
    uint32_t field_0x184_005B2B50;
    uint32_t field_0x188_005B2B50;
    uint32_t field_0x18c_005B2B50;
    uint32_t field_0x190_005B2B50;
    cS3DVector3_005B2B50 vector_0x194;
    cS3DBox3_005B2B50 bounds_0x1a0;
    cS3DVector3_005B2B50 vector_0x1b8;
    float field_0x1c4_005B2B50;
    float field_0x1c8_005B2B50;
    float field_0x1cc_005B2B50;
    float field_0x1d0_005B2B50;
    cS3DVector3_005B2B50 vector_0x1d4_005B2B50;
    uint32_t pad_0x1e0[2];           // not set here
    uint32_t field_0x1e8_005B2B50;
    cRZAutoRefCount<cIGZUnknown> object_0x1ec;
    cRZAutoRefCount<cIGZUnknown> object_0x1f0;
    cS3DVector3_005B2B50 vector_0x1f4_005B2B50;
    cS3DBox3_005B2B50 bounds_0x200;
    bool field_0x218_005B2B50;
    bool field_0x219_005B2B50;
};

#pragma code_seg(".text$005B2B50")
cSC4ParticlesEffect_005B2B50_005B2B50::cSC4ParticlesEffect_005B2B50_005B2B50()
    : object_0x68_005B2B50(0),
      vector_0xfc_005B2B50(0.0f, 0.0f, 0.0f),
      time_0x120_005B2B50(0.0),
      time_0x130_005B2B50(-1.0),
      vector_0x13c_005B2B50(UnsetValue_005B2B50()),
      field_0x148_005B2B50(0),
      vector_0x150_005B2B50(UnsetValue_005B2B50()),
      vector_0x16c_005B2B50(UnsetValue_005B2B50()),
      vector_0x178_005B2B50(UnsetValue_005B2B50()),
      field_0x184_005B2B50(0),
      field_0x188_005B2B50(1),
      field_0x18c_005B2B50(1),
      field_0x190_005B2B50(0),
      field_0x1c4_005B2B50(1.0f),
      field_0x1c8_005B2B50(1.0f),
      field_0x1cc_005B2B50(1.0f),
      field_0x1d0_005B2B50(1.0f),
      vector_0x1d4_005B2B50(DAT_00b0a668_005B2B50),
      field_0x1e8_005B2B50(0),
      vector_0x1f4_005B2B50(0.0f, 0.0f, 0.0f),
      field_0x218_005B2B50(false),
      field_0x219_005B2B50(false)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
