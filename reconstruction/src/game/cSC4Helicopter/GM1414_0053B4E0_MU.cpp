//@@block 0053B4E0
#include "cS3DMatrix3.h"

extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern float g_b09b34_0053B4E0;
struct Vec3_0053B4E0 {
    float x, y, z;
    __forceinline Vec3_0053B4E0() {}
    __forceinline Vec3_0053B4E0(float a, float b, float c) : x(a), y(b), z(c) {}
    __forceinline Vec3_0053B4E0& operator=(const Vec3_0053B4E0& o) { x = o.x; y = o.y; z = o.z; return *this; }
    __forceinline float Length() const { float a = x, b = y, c = z; return (float)sqrt(a * a + b * b + c * c); }
    __forceinline float Len2_0053B4E0() const { float c = z, b = y, a = x; return (float)sqrt(a * a + b * b + c * c); }
    __forceinline void Normalize()
    {
        if (Len2_0053B4E0() > 0.0f) {
            float inv = g_b09b34_0053B4E0 / Len2_0053B4E0();
            x = inv * x; y = inv * y; z = inv * z;
        }
    }
};
__forceinline Vec3_0053B4E0 operator-(const Vec3_0053B4E0& a, const Vec3_0053B4E0& b) { return Vec3_0053B4E0(a.x - b.x, a.y - b.y, a.z - b.z); }
__forceinline Vec3_0053B4E0 operator+(const Vec3_0053B4E0& a, const Vec3_0053B4E0& b) { return Vec3_0053B4E0(a.x + b.x, a.y + b.y, a.z + b.z); }
__forceinline Vec3_0053B4E0 operator*(const Vec3_0053B4E0& a, float s) { return Vec3_0053B4E0(a.x * s, a.y * s, a.z * s); }
__forceinline Vec3_0053B4E0 operator*(const cS3DMatrix3& m, const Vec3_0053B4E0& v)
{
    return Vec3_0053B4E0(v.y * m.rows[0][1] + v.z * m.rows[0][2] + v.x * m.rows[0][0],
                v.y * m.rows[1][1] + v.z * m.rows[1][2] + v.x * m.rows[1][0],
                v.y * m.rows[2][1] + v.z * m.rows[2][2] + v.x * m.rows[2][0]);
}
struct cTransform_0053B4E0 {
    unsigned char ver;
    unsigned char flags;
    char pad_0xad[2];
    cS3DMatrix3 rot;
    Vec3_0053B4E0 trans;
    float pad2;
    __forceinline void SetTranslation(const Vec3_0053B4E0& v) { trans = v; flags |= 1; ver++; }
};
struct cPhysObj_0053B4E0 { char pad_0xad[0x18]; Vec3_0053B4E0 vel; cTransform_0053B4E0 t1; cTransform_0053B4E0 t2; };
struct cPhysState_0053B4E0 { char pad_0xad[0x94]; cPhysObj_0053B4E0* obj; };
extern Vec3_0053B4E0 g_b09b40_0053B4E0;
__forceinline bool IsNaN__0053B4E0(float f)
{
    unsigned i = *(unsigned*)&f;
    return (i & 0x7f800000) == 0x7f800000 && (i & 0x7fffff) != 0;
}
__forceinline const float& FMin_0053B4E0(const float& a, const float& b) { return (b < a) ? b : a; }
__forceinline bool NaN3__0053B4E0(const Vec3_0053B4E0& v) { return IsNaN__0053B4E0(v.x) || IsNaN__0053B4E0(v.y) || IsNaN__0053B4E0(v.z); }
struct cSC4Helicopter_0053B4E0 {
    V16 V16 V16 V4 V4 V1 V1 V1
    virtual int GetState_0053B4E0();
    V4 V4 V4 V1 V1 V1
    virtual void v75_0053B4E0(cTransform_0053B4E0* t);
    char pad_0xad0[0x3c];
    Vec3_0053B4E0 m_40;
    char pad_0xad1[0xc];
    Vec3_0053B4E0 m_58;
    char pad2[0x18c];
    Vec3_0053B4E0 m_1f0;
    char pad_0xad3[0x58];
    cPhysState_0053B4E0* m_254;
    void* m_258;
    bool m_25c;
    void AI_ControlReset_0053B4E0(float dt);
    int SetHelicopterState_0053B4E0(int s);
    void NextFrame_0053B4E0(cPhysState_0053B4E0* p, float dt);
    void DetectCollisions_0053B4E0();
    void PhysicsInit_0053B4E0(cPhysState_0053B4E0* p, Vec3_0053B4E0* v);
    void ClipToWorld_0053B4E0(Vec3_0053B4E0* v);
    void UpdatePhysics(float dt);
};
#pragma code_seg(".text$0053B4E0")
void cSC4Helicopter_0053B4E0::UpdatePhysics(float dt)
{
    int s;
    if (m_25c)
    {
        AI_ControlReset_0053B4E0(dt);
        s = GetState_0053B4E0();
        if (s != 0 && s != 0x32)
        {
            m_25c = 0;
        }
        else
        {
            if (1.0f > (m_40 - m_1f0).Length())
            {
                m_40 = m_1f0;
                SetHelicopterState_0053B4E0(0);
            }
            else
            {
                float one = 1.0f;
                dt *= 0.33333334f;
                float t = FMin_0053B4E0(dt, one);
                m_40 = m_40 * (1.0f - t) + m_1f0 * t;
            }
        }
        m_254->obj->vel = m_40 * (g_b09b34_0053B4E0 * 3.3333333f);
    }
    else
    {
        NextFrame_0053B4E0(m_254, dt);
        m_40 = m_254->obj->vel * 0.3f;
        m_58 = m_254->obj->t1.rot * g_b09b40_0053B4E0;
        m_58.Normalize();
        DetectCollisions_0053B4E0();
    }
    cPhysObj_0053B4E0* o;
    if (NaN3__0053B4E0(m_40) ||
        (o = m_254->obj, IsNaN__0053B4E0(o->t1.trans.x)) || IsNaN__0053B4E0(o->t1.trans.y) || IsNaN__0053B4E0(o->t1.trans.z) ||
        IsNaN__0053B4E0(o->t1.rot.rows[0][0]) || IsNaN__0053B4E0(o->t1.rot.rows[0][1]) || IsNaN__0053B4E0(o->t1.rot.rows[0][2]) ||
        IsNaN__0053B4E0(o->t1.rot.rows[1][0]) || IsNaN__0053B4E0(o->t1.rot.rows[1][1]) || IsNaN__0053B4E0(o->t1.rot.rows[1][2]) ||
        IsNaN__0053B4E0(o->t1.rot.rows[2][0]) || IsNaN__0053B4E0(o->t1.rot.rows[2][1]) || IsNaN__0053B4E0(o->t1.rot.rows[2][2]))
    {
        m_40 = m_1f0;
        m_58 = g_b09b40_0053B4E0;
        PhysicsInit_0053B4E0(m_254, &m_40);
    }
    ClipToWorld_0053B4E0(&m_40);
    m_254->obj->vel = m_40 * (g_b09b34_0053B4E0 * 3.3333333f);
    m_254->obj->t1.SetTranslation(m_40);
    m_254->obj->t2.SetTranslation(m_40);
    v75_0053B4E0(&m_254->obj->t2);
}
#pragma code_seg()








