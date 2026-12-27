#include <string>
extern "C" double atan2(double, double);
#pragma intrinsic(atan2)
extern float DAT_00b22c34_00585190;   // default value of a Vec3_00585190 component
struct Vec2_00585190
{
    float x, z;
    Vec2_00585190() : x(0.0f), z(0.0f) {}
    Vec2_00585190(float px, float pz) : x(px), z(pz) {}
    Vec2_00585190 &operator=(const Vec2_00585190 &o) { x = o.x; z = o.z; return *this; }
    void Set(float px, float pz) { x = px; z = pz; }
};
struct Vec3_00585190
{
    float x, y, z;
    Vec3_00585190() : x(DAT_00b22c34_00585190), y(DAT_00b22c34_00585190), z(DAT_00b22c34_00585190) {}
    Vec3_00585190(float px, float py, float pz) : x(px), y(py), z(pz) {}
    Vec3_00585190(const Vec3_00585190 &o) : x(o.x), y(o.y), z(o.z) {}
    Vec3_00585190 &operator=(const Vec3_00585190 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
inline Vec3_00585190 operator-(const Vec3_00585190 &a, const Vec3_00585190 &b) { return Vec3_00585190(a.x - b.x, a.y - b.y, a.z - b.z); }
struct Box_00585190
{
    Vec3_00585190 low, high;
    Box_00585190() : low(1.0f, 1.0f, 1.0f), high(0.0f, 0.0f, 0.0f) {}
};
struct cS3DTransform_00585190
{
    unsigned char serial;
    bool valid;
    float rotation[3][3];
    Vec3_00585190 position;
    float scale;
};
struct BodyDesc_00585190
{
    Vec2_00585190 position;           // +0x0
    Vec2_00585190 velocity;           // +0x8
    float height;            // +0x10
    float verticalVelocity;  // +0x14
    float angle;             // +0x18
    float angularVelocity;   // +0x1c
    Vec2_00585190 halfExtent;         // +0x20
    float halfHeight;        // +0x28
    float inverseMass;       // +0x2c
    Vec2_00585190 field_0x30;
    float field_0x38;
    bool hasParams;          // +0x3c
    Vec2_00585190 field_0x40;
    Vec3_00585190 field_0x48;
    Vec2_00585190 field_0x54;
    int field_0x5c;
};
class cIGZUnknown
{
public:
    virtual bool QueryInterface(unsigned long iid, void **object);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
class cModel_00585190 : public cIGZUnknown   // TODO(layout): slot names
{
public:
    virtual void vfn_0x0c_00585190();
    virtual void vfn_0x10_00585190();
    virtual void vfn_0x14_00585190();
    virtual void vfn_0x18_00585190();
    virtual void GetBoundingBox(Box_00585190 *box);   // +0x1c
};
class cSlaveEffect_00585190 : public cIGZUnknown
{
public:
    virtual void Start(int transition);                       // +0xc
    virtual void vfn_0x10_00585190();
    virtual bool IsStarted();                                 // +0x14
    virtual void vfn_0x18_00585190();
    virtual void vfn_0x1c_00585190();
    virtual void SetTransform(const cS3DTransform_00585190 &world);    // +0x20
};
class cISC4EffectsManager_00585190 : public cIGZUnknown
{
public:
    virtual void vfn_0x0c_00585190();
    virtual void vfn_0x10_00585190();
    virtual void vfn_0x14_00585190();
    virtual void vfn_0x18_00585190();
    virtual bool CreateVisualEffect(const char *name, cSlaveEffect_00585190 **effect);   // +0x1c
};
extern cISC4EffectsManager_00585190 *DAT_00b43d1c_00585190;
// inline getter: the original loads the global before slave.AsOutPtr() releases the old object
inline cISC4EffectsManager_00585190 *EffectSource_00585190() { return DAT_00b43d1c_00585190; }
template <class T> struct EffectPtr_00585190
{
    T *object;
    T **AsOutPtr()
    {
        T *old = object;
        if (old)
        {
            object = 0;
            old->Release();
        }
        return &object;
    }
    operator T *() const { return object; }
    T *operator->() const { return object; }
};
struct ParticleDescription_00585190
{
    char pad_0x0[0xc];
    std::string name;    // +0xc
    float mass;          // +0x18
    char pad_0x1c[4];
    float field_0x20, field_0x24, field_0x28;
};
struct Particle_00585190
{
    char pad_0x0[0x18];
    cS3DTransform_00585190 transform;   // +0x18
};
class cSC4DynamicParticleSystem_00585190
{
public:
    static cSC4DynamicParticleSystem_00585190 *Get();                          // 0x585110
    Particle_00585190 *AddParticle(const BodyDesc_00585190 &desc, cModel_00585190 *model);       // 0x584250
};
extern cSC4DynamicParticleSystem_00585190 *DAT_00b22c30_00585190;
class cSC4DynamicParticleEffect_00585190
{
public:
    virtual void Start(int transition);
    char pad_0x4[8];
    cS3DTransform_00585190 local;       // +0xc
    cS3DTransform_00585190 parent;      // +0x44
    Vec3_00585190 velocity;             // +0x7c
    char pad_0x88[4];
    EffectPtr_00585190<cModel_00585190> model;    // +0x8c
    Particle_00585190 *particle;        // +0x90
    EffectPtr_00585190<ParticleDescription_00585190> description;   // +0x94
    EffectPtr_00585190<cSlaveEffect_00585190> slave;      // +0x98
    bool started;              // +0x9c
};
#pragma code_seg(".text$00585190")
void cSC4DynamicParticleEffect_00585190::Start(int transition)
{
    if (!model)
    {
        started = false;
        return;
    }
    if (started)
    {
        return;
    }
    started = true;
    cSC4DynamicParticleSystem_00585190::Get();
    Box_00585190 box;
    model->GetBoundingBox(&box);
    Vec3_00585190 size = box.high - box.low - Vec3_00585190(0.5f, 0.0f, 0.5f);
    {
        BodyDesc_00585190 desc;
        Vec3_00585190 position = local.position;
        desc.position = Vec2_00585190(position.x, position.z);
        desc.verticalVelocity = velocity.y;
        desc.angle = -(float)atan2(local.rotation[0][0], local.rotation[0][2]);
        desc.angularVelocity = 0.0f;
        desc.velocity = Vec2_00585190(velocity.x, velocity.z);
        desc.halfExtent = Vec2_00585190(size.x * 0.5f, size.z * 0.5f);
        desc.halfHeight = size.y * 0.5f;
        desc.height = position.y + desc.halfHeight;
        if (description->mass > 0.0f)
        {
            desc.inverseMass = 1.0f / description->mass;
        }
        else
        {
            desc.inverseMass = 1000000.0f;
        }
        desc.field_0x30.Set(description->field_0x20, description->field_0x24);
        desc.field_0x40 = Vec2_00585190(0.0f, 0.0f);
        desc.field_0x38 = description->field_0x28;
        desc.hasParams = description->field_0x20 > 0.0f || description->field_0x24 > 0.0f || description->field_0x28 > 0.0f;
        desc.field_0x5c = 0;
        particle = DAT_00b22c30_00585190->AddParticle(desc, model);
    }
    if (!description->name.empty() && EffectSource_00585190()->CreateVisualEffect((description->name + "_slave").c_str(), slave.AsOutPtr()))
    {
        slave->Start(transition);
        if (slave && slave->IsStarted())
        {
            slave->SetTransform(particle->transform);
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
