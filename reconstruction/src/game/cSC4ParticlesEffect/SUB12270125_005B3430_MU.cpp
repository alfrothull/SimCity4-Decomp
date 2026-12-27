#include "cRZAutoRefCount.h"

// Value of a vector component that has not been set, as in the constructor of this class (matched 005B2B50)
union tUnsetComponent_005B3430
{
	int bits;
	float value;
};
extern tUnsetComponent_005B3430 DAT_00b22d70_005B3430;
inline float UnsetValue_005B3430()
{
	union { int bits; float value; } unset_005B3430;
	unset_005B3430.bits = DAT_00b22d70_005B3430.bits;
	return unset_005B3430.value;
}

struct Vec3_005B3430
{
	float x, y, z;
	Vec3_005B3430() {}
	Vec3_005B3430(float px, float py, float pz) : x(px), y(py), z(pz) {}
	explicit Vec3_005B3430(const float &v) : x(v), y(v), z(v) {}
	Vec3_005B3430(const Vec3_005B3430 &o) : x(o.x), y(o.y), z(o.z) {}
	Vec3_005B3430 &operator=(const Vec3_005B3430 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	Vec3_005B3430 operator+(const Vec3_005B3430 &o) const { return Vec3_005B3430(x + o.x, y + o.y, z + o.z); }
	Vec3_005B3430 operator-(const Vec3_005B3430 &o) const { return Vec3_005B3430(x - o.x, y - o.y, z - o.z); }
	Vec3_005B3430 operator*(float f) const { return Vec3_005B3430(x * f, y * f, z * f); }
	float Dot(const Vec3_005B3430 &o) const { return x * o.x + y * o.y + z * o.z; }
	Vec3_005B3430 &operator*=(float factor) { x *= factor; y *= factor; z *= factor; return *this; }
	Vec3_005B3430 &operator+=(const Vec3_005B3430 &o) { x += o.x; y += o.y; z += o.z; return *this; }
};
struct Matrix3_005B3430
{
	Vec3_005B3430 rows[3];
	Matrix3_005B3430() {}
	Matrix3_005B3430 &operator=(const Matrix3_005B3430 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; return *this; }
	Vec3_005B3430 operator*(const Vec3_005B3430 &v) const { return Vec3_005B3430(rows[0].Dot(v), rows[1].Dot(v), rows[2].Dot(v)); }
};
struct cS3DTransform_005B3430
{
	unsigned char serial;   // +0x0, change counter
	unsigned char flags;    // +0x1
	Matrix3_005B3430 rotation;       // +0x4
	Vec3_005B3430 position;          // +0x28
	float scale;            // +0x34
	// codegen-only: __forceinline (tested: as a plain inline function cl calls it, the original has it inline)
	__forceinline cS3DTransform_005B3430 &operator=(const cS3DTransform_005B3430 &o)
	{
		serial++;
		rotation = o.rotation;
		position = o.position;
		scale = o.scale;
		flags = o.flags;
		return *this;
	}
	void SetPosition(const Vec3_005B3430 &p) { position = p; flags |= 1; serial++; }
	// codegen-only: __forceinline (tested: as a plain inline function cl calls it, the original has it inline)
	__forceinline void TransformPoint(Vec3_005B3430 &v) const
	{
		v = rotation * v;
		v *= scale;
		v += position;
	}
};
struct cS3DBox_005B3430
{
	Vec3_005B3430 low, high;
	Vec3_005B3430 Center() const { return (high + low) * 0.5f; }
	void Move(const Vec3_005B3430 &d) { low += d; high += d; }
};
struct ParticlesDescription_005B3430                      // reference-counted without virtual calls
{
	unsigned int AddRef();
	unsigned int Release();              // 0x005B1C80
	unsigned int flags;                  // +0x000
	bool Flag(int bit) const { return (flags >> bit) & 1; }
};
class cISC4VisualEffect_005B3430
{
public:
	virtual void Start(int transition);
	virtual void Stop_005B3430(int transition);
	virtual void vfn_0x08_005B3430();
	virtual void SetTransforms(const cS3DTransform_005B3430 &localTransform, const cS3DTransform_005B3430 &parentTransform);
};
class cEffectState_005B3430                       // second base (+0x04)
{
public:
	virtual void vfn_0x00_005B3430();
};
class cSC4ParticlesEffect_005B3430 : public cISC4VisualEffect_005B3430, public cEffectState_005B3430
{
public:
	virtual void SetTransforms(const cS3DTransform_005B3430 &localTransform, const cS3DTransform_005B3430 &parentTransform);
	char pad_0x08[0x1c];
	cRZAutoRefCount<ParticlesDescription_005B3430> description;   // +0x24
	char pad_0x28[0x64];
	cS3DTransform_005B3430 local;                 // +0x8c
	cS3DTransform_005B3430 parent;                // +0xc4
	char pad_0xfc[0x98];
	Vec3_005B3430 worldPosition;                  // +0x194
	cS3DBox_005B3430 worldBounds;                 // +0x1a0
	char pad_0x1b8[0x48];
	cS3DBox_005B3430 modelBounds;                 // +0x200
	char pad_0x218[2];
	bool field_0x21a;                    // +0x21a
};
#pragma code_seg(".text$005B3430")
void cSC4ParticlesEffect_005B3430::SetTransforms(const cS3DTransform_005B3430 &localTransform, const cS3DTransform_005B3430 &parentTransform)
{
	local = localTransform;
	parent = parentTransform;
	if (!field_0x21a && description->Flag(12))
	{
		Vec3_005B3430 unset_005B3430(UnsetValue_005B3430());
		local.SetPosition(unset_005B3430);
		parent.SetPosition(unset_005B3430);
		worldBounds.high = modelBounds.high;
		worldBounds.low = modelBounds.low;
		worldPosition = worldBounds.Center();
	}
	Vec3_005B3430 oldPosition = worldPosition;
	worldPosition = local.position;
	parent.TransformPoint(worldPosition);
	worldBounds.Move(worldPosition - oldPosition);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
