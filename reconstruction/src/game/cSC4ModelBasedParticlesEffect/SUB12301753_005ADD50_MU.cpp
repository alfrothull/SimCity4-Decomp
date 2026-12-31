// cSC4ModelBasedParticlesEffect: draws the particles that are models.
// Origin of the names: symbols of the Mac edition (issue #169) for the class, RenderActiveParticles, ApplyFakePerspective,
// ProcessModelParticle, cSC4MBParticle and SC4ViewUtilities; it has all three functions in SC4ModelBasedParticlesEffect.cpp.
// ApplyWarp and the member names are descriptive.
// The bodies of ProcessModelParticle (0x005ACA30), ApplyFakePerspective (0x005AD890) and ApplyWarp (0x005AC070) are in view because
// RenderActiveParticles needs them: with a declaration only, cl stores position and size too early before the calls. The inline copies
// are not placed. ApplyFakePerspective and ApplyWarp are exact with this text; ProcessModelParticle is a draft, not exact.
// codegen-only: the __forceinline marks; as plain inline functions the marked ones stay calls, the binary expands them all
// (needed by RenderActiveParticles: cS3DMatrix3(), cS3DTransform(), FloorToInt, both EvaluateCurve; the others by the two helpers).
#include <math.h>
#include <list>
#include <vector>
#include "cRZAutoRefCount.h"
#include "cISC4VisualEffect.h"
#include "gzcom.h"
#pragma intrinsic(sqrt, sin, cos, atan2, fabs)

extern float DAT_00b0a5a4_005ADD50;                                     // turns for one radian
extern float DAT_00b0a5a8_005ADD50;                                     // 1.0f
extern float DAT_00b22d4c_005ADD50;                                     // fill value of an unset vector component (see 0x005B2B50)

struct cS3DVector3_005ADD50
{
	float x, y, z;

	cS3DVector3_005ADD50() : x(DAT_00b22d4c_005ADD50), y(DAT_00b22d4c_005ADD50), z(DAT_00b22d4c_005ADD50) {}
	cS3DVector3_005ADD50(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_005ADD50(const cS3DVector3_005ADD50 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_005ADD50 &operator=(const cS3DVector3_005ADD50 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_005ADD50 &operator*=(float factor) { x *= factor; y *= factor; z *= factor; return *this; }
	__forceinline cS3DVector3_005ADD50 &operator+=(const cS3DVector3_005ADD50 &o) { x += o[0]; y += o[1]; z += o[2]; return *this; }
	float &operator[](int i) { return (&x)[i]; }
	float operator[](int i) const { return (&x)[i]; }
	__forceinline cS3DVector3_005ADD50 &operator-=(const cS3DVector3_005ADD50 &o) { x -= o[0]; y -= o[1]; z -= o[2]; return *this; }
	void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
	float Dot(const cS3DVector3_005ADD50 &o) const { return x * o.x + y * o.y + z * o.z; }
	__forceinline void Normalize()
	{
		float length = sqrt(x * x + y * y + z * z);
		if (length > 0.0f)
			*this *= DAT_00b0a5a8_005ADD50 / length;
	}
};
inline cS3DVector3_005ADD50 operator+(const cS3DVector3_005ADD50 &a, const cS3DVector3_005ADD50 &b) { return cS3DVector3_005ADD50(a.x + b.x, a.y + b.y, a.z + b.z); }
inline cS3DVector3_005ADD50 operator-(const cS3DVector3_005ADD50 &a, const cS3DVector3_005ADD50 &b) { return cS3DVector3_005ADD50(a.x - b.x, a.y - b.y, a.z - b.z); }
__forceinline cS3DVector3_005ADD50 operator*(const cS3DVector3_005ADD50 &v, float factor) { return cS3DVector3_005ADD50(v.x * factor, v.y * factor, v.z * factor); }
__forceinline cS3DVector3_005ADD50 operator*(float factor, const cS3DVector3_005ADD50 &v) { return cS3DVector3_005ADD50(v.x * factor, v.y * factor, v.z * factor); }
inline cS3DVector3_005ADD50 operator*(const cS3DVector3_005ADD50 &a, const cS3DVector3_005ADD50 &b) { return cS3DVector3_005ADD50(a.x * b.x, a.y * b.y, a.z * b.z); }
inline float Dot(const cS3DVector3_005ADD50 &a, const cS3DVector3_005ADD50 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

struct cS3DMatrix3_005ADD50
{
	cS3DVector3_005ADD50 rows[3];

	__forceinline cS3DMatrix3_005ADD50() {}
	inline cS3DMatrix3_005ADD50(const cS3DMatrix3_005ADD50 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; }
	inline cS3DMatrix3_005ADD50 &operator=(const cS3DMatrix3_005ADD50 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; return *this; }
	__forceinline cS3DMatrix3_005ADD50(const cS3DVector3_005ADD50 &row0, const cS3DVector3_005ADD50 &row1, const cS3DVector3_005ADD50 &row2) { rows[0] = row0; rows[1] = row1; rows[2] = row2; }
	cS3DVector3_005ADD50 GetColumn(int i) const { return cS3DVector3_005ADD50(rows[0][i], rows[1][i], rows[2][i]); }
	void SetColumn(int i, const cS3DVector3_005ADD50 &v) { rows[0][i] = v[0]; rows[1][i] = v[1]; rows[2][i] = v[2]; }
	inline void SetIdentity()
	{
		SetColumn(0, cS3DVector3_005ADD50(1.0f, 0.0f, 0.0f));
		SetColumn(1, cS3DVector3_005ADD50(0.0f, 1.0f, 0.0f));
		SetColumn(2, cS3DVector3_005ADD50(0.0f, 0.0f, 1.0f));
	}
};
inline cS3DVector3_005ADD50 operator*(const cS3DMatrix3_005ADD50 &a, const cS3DVector3_005ADD50 &v)
{
	return cS3DVector3_005ADD50(Dot(a.rows[0], v), Dot(a.rows[1], v), Dot(a.rows[2], v));
}
__forceinline cS3DVector3_005ADD50 RowTimesMatrix_005ADD50(const cS3DVector3_005ADD50 &row, const cS3DMatrix3_005ADD50 &b)
{
	return cS3DVector3_005ADD50(Dot(row, b.GetColumn(0)), Dot(row, b.GetColumn(1)), Dot(row, b.GetColumn(2)));
}
__forceinline cS3DMatrix3_005ADD50 operator*(const cS3DMatrix3_005ADD50 &a, const cS3DMatrix3_005ADD50 &b)
{
	return cS3DMatrix3_005ADD50(RowTimesMatrix_005ADD50(a.rows[0], b), RowTimesMatrix_005ADD50(a.rows[1], b), RowTimesMatrix_005ADD50(a.rows[2], b));
}

inline float Sin_005ADD50(float angle) { return sin(angle); }
inline float Cos_005ADD50(float angle) { return cos(angle); }

struct cS3DTransform
{
	enum { kTranslated = 1, kScaled = 2, kRotated = 4 };

	uint8_t changeCount;
	uint8_t flags;                                              // 0 while it is the identity
	cS3DMatrix3_005ADD50 rotation;                                       // +0x04
	cS3DVector3_005ADD50 position;                                       // +0x28
	float scale;                                                // +0x34

	__forceinline cS3DTransform()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position = cS3DVector3_005ADD50(0.0f, 0.0f, 0.0f);
		flags = 0;
		changeCount = 0;
	}
	void SetIdentity()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		flags = 0;
		changeCount = 0;
	}
	inline cS3DTransform(const cS3DTransform &o) : changeCount(0), rotation(o.rotation), position(o.position), scale(o.scale) { flags = o.flags; }
	__forceinline cS3DTransform &operator=(const cS3DTransform &o)
	{
		++changeCount;
		rotation = o.rotation;
		position = o.position;
		scale = o.scale;
		flags = o.flags;
		return *this;
	}
	__forceinline void SetPosition(const cS3DVector3_005ADD50 &newPosition)
	{
		position = newPosition;
		flags |= kTranslated;
		++changeCount;
	}
	inline void SetScale(float newScale)
	{
		scale = newScale;
		if (newScale == 1.0f)
			flags &= ~kScaled;
		else
			flags |= kScaled;
		++changeCount;
	}
	__forceinline void Rotate(const cS3DMatrix3_005ADD50 &matrix)
	{
		rotation = matrix * rotation;
		flags |= kRotated;
		++changeCount;
	}
	__forceinline void RotateY(float angle)
	{
		float cosine = Cos_005ADD50(angle);
		float sine = Sin_005ADD50(angle);
		cS3DVector3_005ADD50 x(rotation.GetColumn(0));
		cS3DVector3_005ADD50 z(rotation.GetColumn(2));
		rotation.SetColumn(0, x * cosine - z * sine);
		rotation.SetColumn(2, x * sine + z * cosine);
		flags |= kRotated;
		++changeCount;
	}
	__forceinline void RotateZ(float angle)
	{
		float cosine = Cos_005ADD50(angle);
		float sine = Sin_005ADD50(angle);
		cS3DVector3_005ADD50 x(rotation.GetColumn(0));
		cS3DVector3_005ADD50 y(rotation.GetColumn(1));
		rotation.SetColumn(0, x * cosine + y * sine);
		rotation.SetColumn(1, x * -sine + y * cosine);
		flags |= kRotated;
		++changeCount;
	}
	__forceinline void Multiply(const cS3DTransform &o)
	{
		if (!o.flags)
			return;
		if (flags)
		{
			position = rotation * o.position * scale + position;
			rotation = rotation * o.rotation;
			flags |= o.flags;
			scale *= o.scale;
			++changeCount;
		}
		else
			*this = o;
	}
};

inline float Max(float a, float b) { return a > b ? a : b; }
inline float Min_005ADD50(float a, float b) { return a < b ? a : b; }

struct cS3DBox3_005ADD50
{
	cS3DVector3_005ADD50 min, max;

	void SetEmpty() { min.Set(1.0f, 1.0f, 1.0f); max.Set(0.0f, 0.0f, 0.0f); }
	void Inflate(float distance)
	{
		min.x -= distance; min.y -= distance; min.z -= distance;
		max.x += distance; max.y += distance; max.z += distance;
	}
	bool IsEmpty() const { return min[0] > max[0]; }
	__forceinline void Add(const cS3DVector3_005ADD50 &point)
	{
		if (!IsEmpty())
		{
			max.x = Max(max[0], point[0]);
			min.x = Min_005ADD50(min[0], point[0]);
			max.y = Max(max[1], point[1]);
			min.y = Min_005ADD50(min[1], point[1]);
			max.z = Max(max[2], point[2]);
			min.z = Min_005ADD50(min[2], point[2]);
		}
		else
		{
			max = point;
			min = point;
		}
	}
};

__forceinline int FloorToInt_005ADD50(float value)
{
	float shifted = value - 0.5f + 12582912.0f;
	int result = *reinterpret_cast<int *>(&shifted) - 0x4B400000;
	if (static_cast<float>(result + 1) == value)
		result = result + 1;
	return result;
}

// value of a curve with evenly spaced points at a position from 0 to 1
__forceinline float EvaluateCurve_005ADD50(const std::vector<float> &curve, float position)
{
	unsigned int last = curve.size() - 1;
	if (last == 0)
		return curve[0];
	position *= last;
	unsigned int index = FloorToInt_005ADD50(position);
	position -= index;
	if (position > 0.0f)
		return curve[index] + (curve[index + 1] - curve[index]) * position;
	return curve[index];
}

// the same heading (in turns), moved by a whole turn when that brings it nearer to the target
__forceinline float NearestTurn_005ADD50(float heading, float target)
{
	if (target < heading - 0.5)
		return heading - 1.0f;
	if (target > heading + 0.5)
		return heading + 1.0f;
	return heading;
}

// rotations that turn a model into a direction, one for each axis that the models are built along
void OrientAlongX_005ADD50(const cS3DVector3_005ADD50 &direction, cS3DMatrix3_005ADD50 &orientation);   // 0x0080B910
void OrientAlongY_005ADD50(const cS3DVector3_005ADD50 &direction, cS3DMatrix3_005ADD50 &orientation);   // 0x0080B530
void OrientAlongZ_005ADD50(const cS3DVector3_005ADD50 &direction, cS3DMatrix3_005ADD50 &orientation);   // 0x0080B830

struct tWarpWave_005ADD50
{
	float frequency;
	cS3DVector3_005ADD50 phase;
	cS3DVector3_005ADD50 amplitude;
};
// moves a position along a sum of sine waves
inline void ApplyWarp_005ADD50(float time, const std::vector<tWarpWave_005ADD50> &waves, cS3DVector3_005ADD50 *position)
{
	cS3DVector3_005ADD50 start(*position);
	for (std::vector<tWarpWave_005ADD50>::const_iterator wave = waves.begin(); wave != waves.end(); ++wave)
		*position += wave->amplitude * static_cast<float>(sin(time * wave->frequency + wave->phase.Dot(start)));
}

// the number of its last point is worked out once for all particles
__forceinline cS3DVector3_005ADD50 EvaluateCurve_005ADD50(const std::vector<cS3DVector3_005ADD50> &curve, unsigned int last, float position)
{
	if (last == 0)
		return curve[0];
	position *= last;
	unsigned int index = FloorToInt_005ADD50(position);
	position -= index;
	if (position > 0.0f)
		return (1.0f - position) * curve[index] + position * curve[index + 1];
	return curve[index];
}

struct SC4ViewUtilities_005ADD50
{
	uint8_t pad_0x00[0x3c];
	cS3DVector3_005ADD50 position;    // +0x3c
	uint8_t pad_0x48[0x54 - 0x48];
	cS3DVector3_005ADD50 direction;   // +0x54
	cS3DVector3_005ADD50 right;       // +0x60
	cS3DVector3_005ADD50 up;          // +0x6c
};
struct SC4DrawContext_005ADD50
{
	uint8_t pad_0x00[0x24];
	SC4ViewUtilities_005ADD50 *camera;             // +0x24
	void ResetShading();         // 0x007D3290
};

struct cModelMaterial_005ADD50
{
	unsigned char flags;         // 2: transparent, 4: lit
	unsigned char field_0x01;
	unsigned short field_0x02;
	cS3DVector3_005ADD50 colour;
	float alpha;
	cModelMaterial_005ADD50(const cS3DVector3_005ADD50 &initialColour) : flags(0), field_0x01(0), colour(initialColour), alpha(1.0f) {}
	cModelMaterial_005ADD50 &operator=(const cModelMaterial_005ADD50 &other)
	{
		flags = other.flags;
		field_0x01 = other.field_0x01;
		field_0x02 = other.field_0x02;
		colour = other.colour;
		alpha = other.alpha;
		return *this;
	}
};

#define SLOT(n) virtual void vfn_##n() = 0;
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)
class cIModelInstance_005ADD50
{
public:
	SLOT4(0x0) SLOT4(0x1) SLOT(0x20) SLOT(0x24)
	virtual void SetTransform(const cS3DTransform &transform) = 0;      // +0x28
	SLOT(0x2c)
	virtual void Draw(SC4DrawContext_005ADD50 *context, int pass) = 0;           // +0x30
	SLOT(0x34) SLOT(0x38)
	virtual cModelMaterial_005ADD50 GetMaterial() = 0;                           // +0x3c
	virtual void SetMaterial(const cModelMaterial_005ADD50 &material) = 0;       // +0x40
};
struct cAnimationInfo_005ADD50
{
	unsigned short field_0x00;
	unsigned short frameTime;    // +0x02
};
class cIModelAnimation_005ADD50
{
public:
	SLOT4(0x0) SLOT4(0x1) SLOT(0x20) SLOT(0x24)
	virtual void SetFrame(int frame) = 0;                               // +0x28
	SLOT(0x2c)
	virtual int GetFrameCount() = 0;                                    // +0x30
	SLOT(0x34) SLOT(0x38) SLOT(0x3c) SLOT(0x40)
	virtual const cAnimationInfo_005ADD50 *GetInfo() = 0;                        // +0x44
};
#undef SLOT4
#undef SLOT

class cISC4EffectsManager_005ADD50 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual bool CreateVisualEffect(const char *name, cISC4VisualEffect **effect);   // +0x1c
};
extern cISC4EffectsManager_005ADD50 *DAT_00b43d1c_005ADD50;
// by value: the binary holds the pointer in a register while it gets the out-parameter (also in 0x005AEF20, 0x005AF390)
inline cISC4EffectsManager_005ADD50 *GetEffectsManager_005ADD50() { return DAT_00b43d1c_005ADD50; }

struct cSC4MBParticle_005ADD50                                           // see 0x005ADCB0
{
	int field_0x00;
	float age;                                                  // +0x04
	float lifetime;                                             // +0x08
	cS3DVector3_005ADD50 position;                                       // +0x0c
	int field_0x18;
	cS3DVector3_005ADD50 velocity;                                       // +0x1c
	float size;                                                 // +0x28
	int field_0x2c;
	float rotation;                                             // +0x30
	float alpha;                                                // +0x34
	cS3DVector3_005ADD50 colour;                                         // +0x38
	cRZAutoRefCount<cISC4VisualEffect> effect;                  // +0x44
	float frame;                                                // +0x48
	float bank;                                                 // +0x4c, in radians
	float heading;                                              // +0x50, in turns, -999 when it is not known yet
};

// reference-counted without virtual calls
class cSC4ParticlesDescription_005ADD50
{
public:
	uint32_t AddRef();
	uint32_t Release();                                         // 0x005B1C80
	bool IsLit() const { return flags & 1; }
	bool HasOption(int bit) const { return (options >> bit) & 1; }
	bool HasFakePerspective() const { return HasOption(1); }
	bool LightsModel() const { return HasOption(2); }
	bool AttachesByPosition() const { return HasOption(3); }
	bool PassesAlpha() const { return HasOption(4); }
	bool StopsAtLastFrame() const { return HasOption(5); }
	bool AnimatesBySpeed() const { return HasOption(6); }
	bool BanksInWind() const { return HasOption(7); }
	bool DeformsModel() const { return HasOption(8); }

	uint32_t flags;
	int field_0x004;
	uint32_t options;                                           // +0x08
	uint8_t pad_0x00c[0x94 - 0x0c];
	std::vector<cS3DVector3_005ADD50> colourCurve;                       // +0x94
	std::vector<float> alphaCurve;                              // +0xa0
	std::vector<float> sizeCurve;                               // +0xac
	uint8_t pad_0x0b8[0xc4 - 0xb8];
	std::vector<float> rotationCurve;                           // +0xc4
	uint8_t pad_0x0d0[0xd5 - 0xd0];
	uint8_t emitterType;                                        // +0xd5
	uint8_t pad_0x0d6[0xec - 0xd6];
	float windFactor;                                           // +0xec
	uint8_t pad_0x0f0[0x104 - 0xf0];
	float twist;                                                // +0x104: rotation per unit of height
	std::vector<tWarpWave_005ADD50> warpWaves;                           // +0x108
	uint8_t pad_0x114[0x198 - 0x114];
	float turnTime;                                             // +0x198
	float bankFactor;                                           // +0x19c
	float bankDamping;                                          // +0x1a0
	uint8_t pad_0x1a4[0x1dc - 0x1a4];
	float animationRate;                                        // +0x1dc
};

class cS3DModelProcessor_005ADD50
{
public:
	void LightModel(void *lighting, int mode);   // 0x00803E10
	void DeformModel(float time);                // 0x005AC200
private:
	char mData;
};
extern void *gLighting_005ADD50;                          // 0x00B43DDC
extern const cS3DVector3_005ADD50 kWhite_005ADD50;                 // 0x00B0A5AC

struct cFakePerspective_005ADD50
{
	uint8_t pad_0x00[0x20];
	float sizeStart;                                            // +0x20: from this size on the particle moves off the view axis
	float sizeRange;                                            // +0x24
	float collisionRadius;                                      // +0x28
	float bounce;                                               // +0x2c
	float focalLength;                                          // +0x30
};

class cSC4ModelBasedParticlesEffect_005ADD50
{
public:
	void RenderActiveParticles(SC4DrawContext_005ADD50 *context);

private:
	void ProcessModelParticle(cSC4MBParticle_005ADD50 *particle, float age, float scale, cS3DVector3_005ADD50 &position, cS3DTransform &transform);
	bool ApplyFakePerspective(float viewDepth, const SC4ViewUtilities_005ADD50 *camera, cSC4MBParticle_005ADD50 *particle, cS3DVector3_005ADD50 &position, float &size);

	uint8_t pad_0x000[0x14];
	std::list<cSC4MBParticle_005ADD50 *> mParticles;                     // +0x14
	uint8_t pad_0x018[0x24 - 0x18];
	cRZAutoRefCount<cSC4ParticlesDescription_005ADD50> mDescription;     // +0x24
	uint8_t pad_0x028[0xb4 - 0x28];
	cS3DVector3_005ADD50 mCenter;                                        // +0xb4
	uint8_t pad_0x0c0[0xc4 - 0xc0];
	cS3DTransform mTransform;                                   // +0xc4
	uint8_t pad_0x0fc[0x108 - 0xfc];
	float mTimeStep;                                            // +0x108
	int field_0x10c;
	double mTime;                                               // +0x110
	uint8_t pad_0x118[0x13c - 0x118];
	cS3DVector3_005ADD50 mAcceleration;                                  // +0x13c
	uint8_t pad_0x148[0x188 - 0x148];
	int mStartMode;                                             // +0x188
	int mStopMode;                                              // +0x18c
	uint8_t pad_0x190[0x1a0 - 0x190];
	cS3DBox3_005ADD50 mBounds;                                           // +0x1a0
	cS3DVector3_005ADD50 mWind;                                          // +0x1b8
	uint8_t pad_0x1c4[0x1d0 - 0x1c4];
	float mAlpha;                                               // +0x1d0
	uint8_t pad_0x1d4[0x1e8 - 0x1d4];
	cFakePerspective_005ADD50 *mFakePerspective;                         // +0x1e8
	uint8_t pad_0x1ec[0x220 - 0x1ec];
	cRZAutoRefCount<cIModelInstance_005ADD50> mModel;                    // +0x220
	cRZAutoRefCount<cIModelAnimation_005ADD50> mAnimation;               // +0x224
	cS3DModelProcessor_005ADD50 mProcessor;                              // +0x228
	uint8_t pad_0x229[0x26c - 0x229];
	bool mProcessesModel;                                       // +0x26c
	uint8_t pad_0x26d[7];
	float mBoundsScale;                                         // +0x274
};

inline void cSC4ModelBasedParticlesEffect_005ADD50::ProcessModelParticle(cSC4MBParticle_005ADD50 *particle, float age, float scale, cS3DVector3_005ADD50 &position, cS3DTransform &transform)
{
	cS3DTransform local;
	local.SetScale(scale);
	float target;
	if (mDescription->emitterType >= 2 && mDescription->emitterType <= 4)
	{
		cS3DMatrix3_005ADD50 orientation;
		cS3DVector3_005ADD50 direction(particle->velocity);
		direction.Normalize();
		switch (mDescription->emitterType)
		{
		case 2:
			OrientAlongX_005ADD50(direction, orientation);
			break;
		case 3:
			OrientAlongY_005ADD50(direction, orientation);
			break;
		case 4:
			OrientAlongZ_005ADD50(direction, orientation);
			break;
		}
		local.Rotate(orientation);
		if (mDescription->turnTime > 0.0f)
		{
			// turn slowly to the new heading: undo a part of the rotation
			target = static_cast<float>(atan2(-orientation.rows[2].x, orientation.rows[0].x)) * DAT_00b0a5a4_005ADD50;
			// loaded once: the comparison and NearestTurn use the same x87 value (asm 0x005ACCE0)
			float previous = particle->heading;
			float heading;
			if (previous == -999.0f)
				heading = target;
			else
			{
				previous = NearestTurn_005ADD50(previous, target);
				heading = previous + (target - previous) / mDescription->turnTime * (1.0f / 15.0f);
			}
			local.RotateY((heading - target) * 6.2831855f);
			particle->heading = heading;
		}
		if (mDescription->bankFactor != 0.0f)
		{
			cS3DVector3_005ADD50 side(-direction[2], 0.0f, direction[0]);

			if (mDescription->BanksInWind())
				target = Dot(mWind * mDescription->windFactor, side) * mDescription->bankFactor;
			else
				target = Dot(side, mAcceleration) * mDescription->bankFactor;
			particle->bank -= particle->bank * (mDescription->bankDamping * mTimeStep);
			particle->bank += target * mTimeStep;
			local.RotateZ(particle->bank);
		}
	}
	else
		local.RotateY(particle->heading * 6.2831855f);
	local.RotateY(EvaluateCurve_005ADD50(mDescription->rotationCurve, age) * particle->rotation * 6.2831855f);
	if (!mDescription->warpWaves.empty() && !mDescription->DeformsModel())
		ApplyWarp_005ADD50(mTime, mDescription->warpWaves, &position);
	local.SetPosition(position);

	cS3DTransform result(mTransform);
	result.Multiply(local);
	transform = result;
	mBounds.Add(transform.position);
}

inline bool cSC4ModelBasedParticlesEffect_005ADD50::ApplyFakePerspective(float viewDepth, const SC4ViewUtilities_005ADD50 *camera, cSC4MBParticle_005ADD50 *particle, cS3DVector3_005ADD50 &position, float &size)
{
	float depth = Dot(position, camera->direction) + viewDepth;
	float scale = mFakePerspective->focalLength / depth * size;
	size = scale;
	cS3DVector3_005ADD50 d = position - camera->position;
	float offsetRight = Dot(d, camera->right);
	cS3DVector3_005ADD50 d2 = position - camera->position;
	float offsetUp = Dot(d2, camera->up);
	float amount = (scale - mFakePerspective->sizeStart) / mFakePerspective->sizeRange;
	if (amount > 0.0f)
	{
		if (amount > 1.0f)
			amount = 1.0f;
		position += (scale - 1.0f) * camera->right * amount * offsetRight;
		position += (size - 1.0f) * camera->up * amount * offsetUp;
	}
	if (depth < (float)fabs(size))
	{
		float speed = Dot(camera->direction, particle->velocity);
		if (depth > 0.0f && speed < 0.0f && (float)fabs(offsetRight) < mFakePerspective->collisionRadius && (float)fabs(offsetUp) < mFakePerspective->collisionRadius)
		{
			particle->velocity -= 2.0f * speed * camera->direction;
			particle->velocity += mFakePerspective->bounce * camera->right * offsetRight;
			particle->velocity += mFakePerspective->bounce * camera->up * offsetUp;
			cRZAutoRefCount<cISC4VisualEffect> collision;
			cISC4EffectsManager_005ADD50 *effects = GetEffectsManager_005ADD50();
			if (effects->CreateVisualEffect("camera_collision", reinterpret_cast<cISC4VisualEffect **>(collision.AsPPVoid())))
			{
				cS3DTransform transform;
				transform.SetPosition(position);
				collision->SetSourceTransform(transform);
				collision->Start(mStartMode);
			}
		}
		else
		{
			if (particle->effect && particle->effect->IsStarted())
			{
				particle->effect->Stop(mStopMode);
				particle->effect = 0;
			}
			return false;
		}
	}
	return true;
}

#pragma code_seg(".text$005ADD50")
void cSC4ModelBasedParticlesEffect_005ADD50::RenderActiveParticles(SC4DrawContext_005ADD50 *context)
{
	mBounds.SetEmpty();

	cModelMaterial_005ADD50 material(kWhite_005ADD50);
	if (mModel)
	{
		material = mModel->GetMaterial();
		if (mDescription->IsLit())
			material.flags |= 4;
	}

	const unsigned int lastColour = mDescription->colourCurve.size() - 1;
	cS3DVector3_005ADD50 cameraDirection = context->camera->direction;
	cS3DVector3_005ADD50 cameraPosition = context->camera->position;
	const float viewDepth = cameraPosition[1] / cameraDirection[1] - Dot(cameraPosition, cameraDirection)
		+ mFakePerspective->focalLength;

	for (std::list<cSC4MBParticle_005ADD50 *>::iterator it = mParticles.begin(); it != mParticles.end(); ++it)
	{
		cSC4MBParticle_005ADD50 *particle = *it;
		cS3DVector3_005ADD50 position = particle->position;
		if (mDescription->twist != 0.0)
		{
			const cS3DVector3_005ADD50 center = mCenter;
			const cS3DVector3_005ADD50 offset = position - center;
			const float angle = offset.y * mDescription->twist;
			const float cosine = cosf(angle);
			const float sine = sinf(angle);
			position.x = offset.x * cosine - offset.z * sine + position.x;
			position.z = offset.z * cosine + offset.x * sine + position.z;
		}

		const float t = particle->age / particle->lifetime;
		float size = EvaluateCurve_005ADD50(mDescription->sizeCurve, t) * particle->size * 0.02;
		if (mDescription->HasFakePerspective() && !ApplyFakePerspective(viewDepth, context->camera, particle, position, size))
			continue;
		cS3DTransform transform;
		ProcessModelParticle(particle, t, size, position, transform);

		const cS3DVector3_005ADD50 colour = EvaluateCurve_005ADD50(mDescription->colourCurve, lastColour, t) * particle->colour;
		const float curveAlpha = EvaluateCurve_005ADD50(mDescription->alphaCurve, t);
		const float alpha = mAlpha * particle->alpha * curveAlpha;

		if (mModel)
		{
			mModel->SetTransform(transform);
			material.alpha = alpha;
			if (alpha == 1.0f && mDescription->alphaCurve.size() <= 1)
				material.flags &= ~2;
			else
				material.flags |= 2;

			if (mAnimation && mAnimation->GetFrameCount() > 1)
			{
				float rate = mTimeStep;
				if (mDescription->animationRate > 0.0f)
					rate *= mDescription->animationRate;
				if (mDescription->AnimatesBySpeed())
					rate *= particle->velocity.Length();
				else
					rate = rate / mAnimation->GetInfo()->frameTime * 1000.0f;
				particle->frame += rate;
				const int frameCount = mAnimation->GetFrameCount();
				if (mDescription->StopsAtLastFrame() && frameCount <= particle->frame)
					mAnimation->SetFrame(frameCount - 1);
				else
				{
					if (frameCount <= particle->frame)
						particle->frame -= FloorToInt_005ADD50(particle->frame / frameCount) * frameCount;
					mAnimation->SetFrame(FloorToInt_005ADD50(particle->frame));
				}
			}
			else if (mProcessesModel)
			{
				if (mDescription->LightsModel())
					mProcessor.LightModel(gLighting_005ADD50, 0);
				if (mDescription->DeformsModel())
					mProcessor.DeformModel(mTime);
			}
			material.colour = colour;
			mModel->SetMaterial(material);
			mModel->Draw(context, 0);
		}

		if (particle->effect && particle->effect->IsStarted())
		{
			cISC4VisualEffect *effect = particle->effect;
			if (mDescription->PassesAlpha())
				effect->SetFloatParams(3, &alpha, 1);
			if (mDescription->AttachesByPosition())
			{
				cS3DTransform source;
				source.SetPosition(transform.position);
				effect->SetEffectTransform(source);
			}
			else
				effect->SetSourceTransform(transform);
		}
	}

	context->ResetShading();
	if (!mBounds.IsEmpty())
	{
		mBounds.Inflate(mDescription->sizeCurve[0] * mBoundsScale * 0.02);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
