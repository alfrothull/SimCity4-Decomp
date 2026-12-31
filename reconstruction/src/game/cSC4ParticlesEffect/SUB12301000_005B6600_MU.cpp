// Moves a particle along the path of its effect: a Hermite curve from its present position and velocity to the next
// path point. Member names are taken from what this function does with them.
// codegen-only: the __forceinline marks; the original expands the transform and curve code, plain forms stay calls
// (the transform ones tested in 0x005BC3B0, which uses the same class).
#include <math.h>
#include <vector>
#pragma intrinsic(sqrt)
#include "cS3DMatrix3.h"

extern float DAT_00b22d70_005B6600;                                     // fill value of an unset vector component (see 0x5B2B50)

inline float Dot(const cS3DVector3 &a, const cS3DVector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

struct cS3DTransform_005B6600
{
	unsigned char changeCount;
	unsigned char flags;                                        // 0 while it is the identity
	cS3DMatrix3 rotation;                                       // +0x04
	cS3DVector3 position;                                       // +0x28
	float scale;                                                // +0x34

	__forceinline void TransformVector(cS3DVector3 &v) const { v = rotation * v; v *= scale; }
	__forceinline void TransformPoint(cS3DVector3 &v) const { v = rotation * v; v *= scale; v += position; }
};

struct cS3DVector4_005B6600
{
	float x, y, z, w;

	cS3DVector4_005B6600() : x(DAT_00b22d70_005B6600), y(DAT_00b22d70_005B6600), z(DAT_00b22d70_005B6600), w(DAT_00b22d70_005B6600) {}
	float Dot(const cS3DVector4_005B6600 &o) const { return x * o.x + y * o.y + z * o.z + w * o.w; }
	float &operator[](int i) { return (&x)[i]; }
	cS3DVector4_005B6600(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
	cS3DVector4_005B6600(const cS3DVector4_005B6600 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
	cS3DVector4_005B6600 &operator=(const cS3DVector4_005B6600 &o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};
struct cS3DMatrix4_005B6600
{
	cS3DVector4_005B6600 rows[4];
	void Transform(cS3DVector4_005B6600 &v) const;   // in place
};
__forceinline cS3DVector4_005B6600 operator*(const cS3DMatrix4_005B6600 &a, const cS3DVector4_005B6600 &v)
{
	return cS3DVector4_005B6600(a.rows[0].Dot(v), a.rows[1].Dot(v), a.rows[2].Dot(v), a.rows[3].Dot(v));
}
__forceinline void cS3DMatrix4_005B6600::Transform(cS3DVector4_005B6600 &v) const { v = *this * v; }
extern cS3DMatrix4_005B6600 DAT_00b22d78_005B6600;                                // the Hermite basis, in .data

struct tPathPoint_005B6600                                               // 0x20 bytes
{
	cS3DVector3 position;
	cS3DVector3 velocity;                                       // +0x0c
	float time;                                                 // +0x18
	float endTime;                                              // +0x1c, 0: the particle's lifetime
};

struct tParticlesDescription_005B6600
{
	unsigned int flags;
	unsigned char pad_0x004[0x1b8 - 4];
	std::vector<tPathPoint_005B6600> path;                               // +0x1b8
	float pathSpeed;                                            // +0x1c4

	bool HasFlag15() const { return (flags >> 15) & 1; }
};

struct cSC4EffectsParticle_005B6600
{
	bool active;
	float age;                                                  // +0x04
	float lifetime;                                             // +0x08
	cS3DVector3 position;                                       // +0x0c
	float field_0x18;
	cS3DVector3 velocity;                                       // +0x1c
};

class cSC4ParticlesEffect_005B6600
{
public:
	void MoveAlongPath(cSC4EffectsParticle_005B6600 *particle, float deltaTime);

private:
	unsigned char pad_0x000[0x24];
	const tParticlesDescription_005B6600 *mDescription;                  // +0x24
	unsigned char pad_0x028[0x8c - 0x28];
	cS3DTransform_005B6600 mTransform;                                   // +0x8c
	unsigned char pad_0x0c4[0xf0 - 0xc4];
	float field_0xf0;
	unsigned char pad_0x0f4[0x1fc - 0xf4];
	float field_0x1fc;
};

#pragma code_seg(".text$005B6600")
void cSC4ParticlesEffect_005B6600::MoveAlongPath(cSC4EffectsParticle_005B6600 *particle, float deltaTime)
{
	float age = particle->age;
	const tPathPoint_005B6600 *point = &mDescription->path.back();
	while (age < point->time)
		--point;

	float endTime;
	if (point->endTime == 0.0f)
		endTime = particle->lifetime;
	else
	{
		endTime = point->endTime;
		if (age > endTime)
		{
			particle->position += particle->velocity * deltaTime;
			return;
		}
	}
	float remaining = endTime - age + deltaTime;

	cS3DVector3 target(point->position);
	cS3DVector3 targetVelocity(point->velocity);
	mTransform.TransformPoint(target);
	mTransform.TransformVector(targetVelocity);
	if (mDescription->HasFlag15())
		target.y = field_0x1fc - field_0xf0;

	cS3DVector3 offset(particle->position - target);
	if (mDescription->pathSpeed != 0.0f)
	{
		// too far away to get there in time: go back to the start of this part of the path
		if (offset.Length() > remaining * mDescription->pathSpeed)
		{
			float elapsed = age - point->time;
			remaining += elapsed;
			particle->age -= elapsed;
		}
	}

	float rate = 1.0f / remaining;
	float t = deltaTime * rate;
	cS3DVector4_005B6600 weights;
	weights[3] = 1.0f;
	weights[2] = weights[3] * t;   // the multiplication by 1 leaves the second copy of t of the binary
	weights[1] = weights[2] * t;
	weights[0] = weights[1] * t;
	cS3DVector4_005B6600 velocityWeights;
	velocityWeights[3] = 0.0f;
	velocityWeights[2] = 1.0f;
	velocityWeights[1] = 2.0f * weights[2];
	velocityWeights[0] = 3.0f * weights[1];
	DAT_00b22d78_005B6600.Transform(weights);
	DAT_00b22d78_005B6600.Transform(velocityWeights);
	weights[2] *= remaining;
	weights[3] *= remaining;
	velocityWeights[0] *= rate;
	velocityWeights[1] *= rate;

	cS3DVector3 position(particle->position * weights[0] + target * weights[1] + particle->velocity * weights[2] + targetVelocity * weights[3]);
	cS3DVector3 velocity(particle->position * velocityWeights[0] + target * velocityWeights[1] + particle->velocity * velocityWeights[2] + targetVelocity * velocityWeights[3]);
	particle->position = position;
	particle->velocity = velocity;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
