#include <math.h>
#include <list>
#include <algorithm>
#pragma intrinsic(sqrt, fabs)
#include "cS3DTransform.h"

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern float gDefaultCoordinate_00585520;     // 0x00B22C34
extern const float kOne_00585520;             // 0x00B0A220 (1.0f)
extern const float kMaxTimeStep_00585520;     // 0x00A9EEC4 (0.005f)

struct Vec2_00585520
{
	float x, z;
	Vec2_00585520(float x_, float z_) : x(x_), z(z_) {}
	Vec2_00585520(const Vec2_00585520 &o) : x(o.x), z(o.z) {}
	Vec2_00585520 &operator=(const Vec2_00585520 &o) { x = o.x; z = o.z; return *this; }
};
inline cS3DVector3 operator*(float s, const cS3DVector3 &a) { return cS3DVector3(a.x * s, a.y * s, a.z * s); }
inline float Dot_00585520(cS3DVector3 a, cS3DVector3 b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline cS3DVector3 Cross_00585520(const cS3DVector3 &a, const cS3DVector3 &b)
{
	return cS3DVector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline float Length(const cS3DVector3 &a) { return (float)sqrt(Dot_00585520(a, a)); }
inline cS3DVector3 operator/(const cS3DVector3 &a, float s)
{
	float inverse = kOne_00585520 / s;
	return cS3DVector3(a.x * inverse, a.y * inverse, a.z * inverse);
}

inline void SetColumns(cS3DMatrix3 &matrix, const cS3DVector3 &a, const cS3DVector3 &b, const cS3DVector3 &c)
{
	matrix.rows[0].Set(a.x, b.x, c.x);
	matrix.rows[1].Set(a.y, b.y, c.y);
	matrix.rows[2].Set(a.z, b.z, c.z);
}

inline void Reset(cS3DTransform &transform)
{
	if (transform.changeFlags)
	{
		transform.rotation.SetIdentity();
		transform.scale = 1.0f;
		transform.position.Set(0.0f, 0.0f, 0.0f);
		transform.changeFlags = 0;
		++transform.changeCount;
	}
}
inline void SetAxes(cS3DTransform &transform, const cS3DVector3 &right, const cS3DVector3 &up, const cS3DVector3 &forward)
{
	SetColumns(transform.rotation, right, up, forward);
	transform.changeFlags |= 4;
	++transform.changeCount;
}

struct cISTETerrain_00585520
{
	virtual void vfn_0x00_00585520(); virtual void vfn_0x04_00585520(); virtual void vfn_0x08_00585520(); virtual void vfn_0x0c_00585520(); virtual void vfn_0x10_00585520();
	virtual void vfn_0x14_00585520();
	virtual float CellWidth();                                 // +0x18
	virtual int CellCountX();                                 // +0x1c
	virtual int CellCountZ();                                 // +0x20
	virtual void vfn_0x24_00585520(); virtual void vfn_0x28_00585520(); virtual void vfn_0x2c_00585520(); virtual void vfn_0x30_00585520();
	virtual float GetAltitude(float x, float z);                 // +0x34
	virtual void vfn_0x38_00585520(); virtual void vfn_0x3c_00585520(); virtual void vfn_0x40_00585520(); virtual void vfn_0x44_00585520(); virtual void vfn_0x48_00585520();
	virtual void vfn_0x4c_00585520(); virtual void vfn_0x50_00585520(); virtual void vfn_0x54_00585520(); virtual void vfn_0x58_00585520(); virtual void vfn_0x5c_00585520();
	virtual void vfn_0x60_00585520(); virtual void vfn_0x64_00585520(); virtual void vfn_0x68_00585520();
	virtual void GetLerpedNormal(float x, float z, cS3DVector3 &normal);      // +0x6c
};
extern cISTETerrain_00585520 *gTerrain_00585520;       // 0x00B43CF8

struct cRigidBody2D_00585520
{
	Vec2_00585520 position;
	Vec2_00585520 velocity;
	float height;            // +0x10
	float verticalVelocity;  // +0x14
	char pad_0x18[0x10];
	float halfHeight;        // +0x28
	char pad_0x2c[0x10];
	bool onSlope;            // +0x3c
	Vec2_00585520 slopeVelocity;      // +0x40
	char pad_0x48[0x24];
	Vec2_00585520 heading;            // +0x6c
};

struct cSC4RigidBodySimulator2D_00585520
{
	void RemoveDeadBodies();                 // 0x005BAF00
	void AdvanceTime(float seconds);         // 0x005BC270
	void RemoveBody(cRigidBody2D_00585520 *body);     // 0x005BB9E0
};

struct cParticle_00585520
{
	cRigidBody2D_00585520 *body;
	void *model;
	int radius;
	int cellX, cellZ;
	int field_0x14;
	cS3DTransform transform;                 // +0x18
	cParticle_00585520(const cParticle_00585520 &);
	~cParticle_00585520();
};

inline int FloorToInt_00585520(float value)
{
	float biased = (value - 0.5f) + 12582912.0f;          // rounds; the integer is left in the low mantissa bits
	int result = *reinterpret_cast<int *>(&biased) - 0x4b400000;
	if (value == (float)(result + 1))
		++result;
	return result;
}

class cSC4DynamicParticleSystem_00585520
{
public:
	void Simulate(uint32_t microseconds);
	void ActivateCells_00585520(int cellX, int cellZ, int radius);     // 0x00584BB0
	void DeactivateCells_00585520(int cellX, int cellZ, int radius);   // 0x00584740

	char pad_0x00[0x10];
	std::list<cParticle_00585520> particles;          // +0x10
	char pad_0x14[0x28 - 0x14];
	float cellScale;                         // +0x28
	char pad_0x2c[0x34 - 0x2c];
	cSC4RigidBodySimulator2D_00585520 simulator;      // +0x34
};

#pragma code_seg(".text$00585520")
void cSC4DynamicParticleSystem_00585520::Simulate(uint32_t microseconds)
{
	float elapsed = (float)microseconds * 1e-06f;
	cISTETerrain_00585520 *terrain = gTerrain_00585520;
	float width = (float)terrain->CellCountX() * terrain->CellWidth();
	float depth = (float)terrain->CellCountZ() * terrain->CellWidth();
	if (elapsed > 0.1f)
		elapsed = 0.1f;
	simulator.RemoveDeadBodies();
	for (float remaining = elapsed; remaining > 0.0f; )
	{
		float step = std::min(remaining, kMaxTimeStep_00585520);
		simulator.AdvanceTime(step);
		for (std::list<cParticle_00585520>::iterator it = particles.begin(), last = particles.end(); it != last; ++it)
		{
			cParticle_00585520 &particle = *it;
			cRigidBody2D_00585520 *body = particle.body;
			if (!body)
				continue;
			Vec2_00585520 position = body->position;
			if (position.x <= 0.0f || position.x >= width || position.z <= 0.0f || position.z >= depth)
			{
				simulator.RemoveBody(body);
				particle.body = 0;
				continue;
			}
			cS3DVector3 normal(gDefaultCoordinate_00585520);
			terrain->GetLerpedNormal(position.x, position.z, normal);
			float ground = terrain->GetAltitude(position.x, position.z) + body->halfHeight;
			if (ground > body->height)
				body->height = ground;
			body->verticalVelocity -= step * 9.8f;
			const Vec2_00585520 &flatVelocity = body->velocity;
			cS3DVector3 velocity(flatVelocity.x, body->verticalVelocity, flatVelocity.z);
			body->onSlope = false;
			if (fabs(body->height - ground) < 0.1f)
			{
				if (Dot_00585520(velocity, normal) < 0.0f)
				{
					cS3DVector3 push = Dot_00585520(velocity, normal) * -normal;
					body->slopeVelocity = Vec2_00585520(push.x, push.z);
					body->onSlope = true;
					body->verticalVelocity += push.y;
				}
			}
			int cellX = FloorToInt_00585520(body->position.x * cellScale);
			int cellZ = FloorToInt_00585520(body->position.z * cellScale);
			if (particle.cellX != cellX || particle.cellZ != cellZ)
			{
				ActivateCells_00585520(cellX, cellZ, particle.radius);
				if ((particle.cellX | particle.cellZ) >= 0)
					DeactivateCells_00585520(particle.cellX, particle.cellZ, particle.radius);
				particle.cellX = cellX;
				particle.cellZ = cellZ;
			}
		}
		remaining -= step;
	}
	for (std::list<cParticle_00585520>::iterator it = particles.begin(), last = particles.end(); it != last; ++it)
	{
		cParticle_00585520 &particle = *it;
		if (!particle.body)
			continue;
		const Vec2_00585520 &position = particle.body->position;
		cS3DVector3 normal(gDefaultCoordinate_00585520);
		terrain->GetLerpedNormal(position.x, position.z, normal);
		Reset(particle.transform);
		const Vec2_00585520 &direction = particle.body->heading;
		cS3DVector3 heading(-direction.z, 0.0f, direction.x);
		cS3DVector3 right = Cross_00585520(normal, heading);
		right = right / Length(right);
		cS3DVector3 forward = Cross_00585520(right, normal);
		forward = forward / Length(forward);
		SetAxes(particle.transform, right, normal, forward);
		particle.transform.SetPosition(cS3DVector3(position.x, particle.body->height - particle.body->halfHeight, position.z));
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
