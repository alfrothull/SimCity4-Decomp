// cSC4ParticlesEffect_005B7580: sets up one new particle. Member names are taken from what this function does with them.
// codegen-only: the two marks; plain TransformPoint stays a call (0.116), plain RandomPointInBox_005B7580 too.
// The original expands both.
#include <math.h>
#include "cRZAutoRefCount.h"
#include <vector>
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

// two constants in .data, never folded; shared by the effect classes between 0x5B2490 and 0x5B9900
extern float DAT_00b0a660_005B7580;   // 1 / (2 pi)
extern float DAT_00b0a664_005B7580;   // 1.0f

extern float DAT_00b22d70_005B7580;   // fill value of an unset vector component, see 0x5B2B50

struct cS3DVector3_005B7580
{
	float x, y, z;

	cS3DVector3_005B7580() : x(DAT_00b22d70_005B7580), y(DAT_00b22d70_005B7580), z(DAT_00b22d70_005B7580) {}
	cS3DVector3_005B7580(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_005B7580(const cS3DVector3_005B7580 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_005B7580 &operator=(const cS3DVector3_005B7580 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_005B7580 &operator*=(float factor) { x *= factor; y *= factor; z *= factor; return *this; }
	cS3DVector3_005B7580 &operator+=(const cS3DVector3_005B7580 &o) { x += o.x; y += o.y; z += o.z; return *this; }
	cS3DVector3_005B7580 operator-(const cS3DVector3_005B7580 &o) const { return cS3DVector3_005B7580(x - o.x, y - o.y, z - o.z); }
	float LengthSquared() const { return x * x + y * y + z * z; }
};
inline cS3DVector3_005B7580 operator*(const cS3DVector3_005B7580 &v, float factor) { return cS3DVector3_005B7580(v.x * factor, v.y * factor, v.z * factor); }

inline float Dot_005B7580(const cS3DVector3_005B7580 &a, const cS3DVector3_005B7580 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

struct cS3DMatrix3_005B7580
{
	cS3DVector3_005B7580 rows[3];
};
inline cS3DVector3_005B7580 operator*(const cS3DMatrix3_005B7580 &a, const cS3DVector3_005B7580 &v)
{
	cS3DVector3_005B7580 result;
	result.x = Dot_005B7580(a.rows[0], v);
	result.y = Dot_005B7580(a.rows[1], v);
	result.z = Dot_005B7580(a.rows[2], v);
	return result;
}

struct cS3DTransform_005B7580
{
	uint8_t changeCount;
	uint8_t flags;
	cS3DMatrix3_005B7580 rotation;   // 0x04
	cS3DVector3_005B7580 position;   // 0x28
	float scale;            // 0x34

	__forceinline void TransformPoint(cS3DVector3_005B7580 &v) const { v = rotation * v; v *= scale; v += position; }
};

class cRZRandom_005B7580
{
public:
	double RandomDoubleRangeUniform(double low, double high);   // 0x00913761
};
extern cRZRandom_005B7580 DAT_00b22df8_005B7580;

inline float RandomInRange_005B7580(float low, float high) { return (float)DAT_00b22df8_005B7580.RandomDoubleRangeUniform(low, high); }
// 1 plus or minus a relative variation
inline float RandomVariation_005B7580(float variation) { return RandomInRange_005B7580(1.0f - variation, 1.0f + variation); }
inline float RandomSymmetric_005B7580(float limit) { return RandomInRange_005B7580(-limit, limit); }
struct tFloatRange_005B7580
{
	float low, high;
	float Random() const { return RandomInRange_005B7580(low, high); }
};
struct cS3DBox3_005B7580
{
	cS3DVector3_005B7580 min, max;
};
__forceinline cS3DVector3_005B7580 RandomPointInBox_005B7580(const cS3DBox3_005B7580 &box)
{
	cS3DVector3_005B7580 point;
	point.x = RandomInRange_005B7580(box.min.x, box.max.x);
	point.y = RandomInRange_005B7580(box.min.y, box.max.y);
	point.z = RandomInRange_005B7580(box.min.z, box.max.z);
	return point;
}
// one word of behaviour flags, as in 0x005B71E0
struct tEffectFlags_005B7580
{
	uint32_t words[1];
	bool Test(int bit) const { return (words[bit >> 5] >> (bit & 31)) & 1; }
	tEffectFlags_005B7580 operator&(const tEffectFlags_005B7580 &o) const
	{
		tEffectFlags_005B7580 result = *this;
		result.words[0] &= o.words[0];
		return result;
	}
	bool Any() const { return words[0] != 0; }
};
extern const tEffectFlags_005B7580 heightEmitFlags_005B7580_005B7580;   // 0x00B22E18

struct cSC4ParticlesDescription_005B7580
{
	uint32_t AddRef();
	uint32_t Release();             // 0x005B1C80

	tEffectFlags_005B7580 flags;             // 0x00
	int field_0x04;
	uint8_t field_0x08;
	char pad_0x09[3];
	tFloatRange_005B7580 lifetime;           // 0x0c
	char pad_0x14[0x30 - 0x14];
	cS3DBox3_005B7580 emitDirection;         // 0x30
	tFloatRange_005B7580 emitSpeed;          // 0x48
	char pad_0x50[0x68 - 0x50];
	float sizeVariation;            // 0x68
	float aspectVariation;          // 0x6c
	float rotationVariation;        // 0x70
	char pad_0x74[4];
	float field_0x78;
	float field_0x7c;
	float field_0x80;
	float field_0x84;
	char pad_0x88[0xac - 0x88];
	std::vector<float> sizeCurve;   // 0xac
	char pad_0xb8[0xd5 - 0xb8];
	uint8_t rotateWithEffect;       // 0xd5
	char pad_0xd6[0xdc - 0xd6];
	float stretchLength;            // 0xdc
	char pad_0xe0[0xf0 - 0xe0];
	float explodeSpeed;             // 0xf0
	cS3DVector3_005B7580 explodeCenter;      // 0xf4
};
struct tParticle_005B7580
{
	bool active;                    // 0x00
	float age;                      // 0x04
	float lifetime;                 // 0x08
	cS3DVector3_005B7580 position;           // 0x0c
	uint8_t field_0x18;
	cS3DVector3_005B7580 velocity;           // 0x1c
	float size;                     // 0x28
	float aspect;                   // 0x2c
	float rotation;                 // 0x30
	float alpha;                    // 0x34
	cS3DVector3_005B7580 color;              // 0x38
};
struct tEffectContext_005B7580
{
	float field_0x00;
	float particleScale;            // 0x04
};
class cSC4ParticlesEffect_005B7580
{
public:
	bool PlaceByHeight_005B7580(tParticle_005B7580 *particle);       // 0x005B71E0
	void EmitParticle(tParticle_005B7580 *particle);

	char pad_0x00[0x24];
	cRZAutoRefCount<cSC4ParticlesDescription_005B7580> mDescription;   // 0x24
	char pad_0x28[0x70 - 0x28];
	cS3DVector3_005B7580 mViewRight;                        // 0x70
	cS3DVector3_005B7580 mViewUp;                           // 0x7c
	char pad_0x88[0x8c - 0x88];
	cS3DTransform_005B7580 mEmitterTransform;               // 0x8c
	char pad_0xc4[0xfc - 0xc4];
	cS3DVector3_005B7580 baseVelocity;                      // 0xfc
	char pad_0x108[0x1c8 - 0x108];
	float sizeFactor;                              // 0x1c8
	float speedFactor;                             // 0x1cc
	char pad_0x1d0[0x1e4 - 0x1d0];
	float field_0x1e4;
	const tEffectContext_005B7580 *context;                 // 0x1e8
	char pad_0x1ec[0x200 - 0x1ec];
	cS3DBox3_005B7580 emitBox;                              // 0x200
};

#pragma code_seg(".text$005B7580")
// sets up a new particle: random position and velocity, moved from the emitter's space to the world
void cSC4ParticlesEffect_005B7580::EmitParticle(tParticle_005B7580 *particle)
{
	particle->active = true;
	particle->lifetime = mDescription->lifetime.Random();
	particle->age = 0.0f;
	particle->position = RandomPointInBox_005B7580(emitBox);
	particle->velocity = RandomPointInBox_005B7580(mDescription->emitDirection);
	float speed = mDescription->emitSpeed.Random() * speedFactor;
	float lengthSquared = particle->velocity.LengthSquared();
	if (lengthSquared > 0.0f)
		particle->velocity *= speed / sqrtf(lengthSquared);

	if (mDescription->explodeSpeed > 0.0f)
	{
		cS3DVector3_005B7580 offset = particle->position - mDescription->explodeCenter;
		float distanceSquared = Dot_005B7580(offset, offset);
		if (!(distanceSquared < 0.0f) && !(fabsf(distanceSquared) < 0.0001f))
			particle->velocity += offset * (mDescription->explodeSpeed / sqrtf(distanceSquared));
	}

	mEmitterTransform.TransformPoint(particle->position);
	particle->velocity = mEmitterTransform.rotation * particle->velocity;
	particle->velocity += baseVelocity;

	if ((mDescription->flags & heightEmitFlags_005B7580_005B7580).Any() && !PlaceByHeight_005B7580(particle))
		return;

	if (mDescription->flags.Test(5))
	{
		// moves the particle ahead by half of its stretched length
		float stretch = 1.0f;
		if (mDescription->stretchLength != 0.0f)
		{
			float screenY = Dot_005B7580(particle->velocity, mViewUp);
			float screenX = Dot_005B7580(particle->velocity, mViewRight);
			stretch = sqrtf(screenX * screenX + screenY * screenY) / mDescription->stretchLength;
		}
		particle->position += particle->velocity * 0.5f * stretch * mDescription->sizeCurve[0] * (DAT_00b0a664_005B7580 / speed);
	}
	particle->field_0x18 = 0;
	particle->size = RandomVariation_005B7580(mDescription->sizeVariation) * field_0x1e4 * sizeFactor;
	particle->aspect = RandomVariation_005B7580(mDescription->aspectVariation);
	particle->alpha = RandomVariation_005B7580(mDescription->field_0x78);
	particle->color.x = RandomVariation_005B7580(mDescription->field_0x7c);
	particle->color.y = RandomVariation_005B7580(mDescription->field_0x80);
	particle->color.z = RandomVariation_005B7580(mDescription->field_0x84);
	if (mDescription->rotationVariation > 0.0f)
		particle->rotation = RandomSymmetric_005B7580(mDescription->rotationVariation);
	else
		particle->rotation = 1.0f;
	if (!(mDescription->field_0x08 & 1))
		particle->size *= context->particleScale;
	if (mDescription->flags.Test(22))
		particle->size *= mEmitterTransform.scale;
	if (mDescription->rotateWithEffect == 1)
		particle->rotation += atan2f(-mEmitterTransform.rotation.rows[2].x, mEmitterTransform.rotation.rows[0].x) * DAT_00b0a660_005B7580;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
