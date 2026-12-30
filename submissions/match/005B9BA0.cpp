// cSC4ParticlesEffect: moves a particle one step under acceleration and drag. Returns false when its life is over.
// Effects that react to the ground, end at the city limits, have an attractor or follow a path go through the longer version at 0x005B9790.
#include <bitset>

struct cS3DVector3
{
	cS3DVector3() {}
	cS3DVector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3 operator+(const cS3DVector3 &other) const { return cS3DVector3(x + other.x, y + other.y, z + other.z); }
	cS3DVector3 operator*(float factor) const { return cS3DVector3(x * factor, y * factor, z * factor); }
	cS3DVector3 &operator+=(const cS3DVector3 &other) { x += other.x; y += other.y; z += other.z; return *this; }

	float x, y, z;
};

extern std::bitset<32> gComplexPhysicsFlags;	// 0x00B22E14, bits 8, 10, 11, 27 and 28 (set at 0x00A73050)

struct cSC4ParticlesDescription
{
	std::bitset<32> flags;
	char pad_0x04[0xfc];
	float drag;	// +0x100
};

struct cSC4EffectsParticle
{
	bool active;
	float age;	// +0x04
	float lifetime;	// +0x08
	cS3DVector3 position;	// +0x0c
	unsigned char textureIndex;	// +0x18
	cS3DVector3 velocity;	// +0x1c
};

class cSC4ParticlesEffect
{
public:
	bool UpdateParticlePhysics(cSC4EffectsParticle *particle, float time);
private:
	bool UpdateComplexParticlePhysics(cSC4EffectsParticle *particle, float time);	// 0x005B9790

	char pad_0x00[0x24];
	cSC4ParticlesDescription *mDescription;	// +0x24
	char pad_0x28[0x13c - 0x28];
	cS3DVector3 mAcceleration;	// +0x13c
};

#pragma code_seg(".text$005B9BA0")
bool cSC4ParticlesEffect::UpdateParticlePhysics(cSC4EffectsParticle *particle, float time)
{
	if ((mDescription->flags & gComplexPhysicsFlags).any())
		return UpdateComplexParticlePhysics(particle, time);
	particle->age += time;
	if (particle->age >= particle->lifetime)
	{
		particle->active = false;
		return false;
	}
	// codegen-only: filled member by member; known only from the bytes
	cS3DVector3 oldVelocity;
	oldVelocity.x = particle->velocity.x;
	oldVelocity.y = particle->velocity.y;
	oldVelocity.z = particle->velocity.z;
	cS3DVector3 gain = mAcceleration * time;
	particle->velocity.x += gain.x;
	particle->velocity.y += gain.y;
	particle->velocity.z += gain.z;
	// codegen-only: the damped velocity in three floats; known only from the bytes
	float velocityX = particle->velocity.x;
	float velocityY = particle->velocity.y;
	float velocityZ = particle->velocity.z;
	float damping = 1.0f - time * mDescription->drag;
	velocityX *= damping;
	particle->velocity.x = velocityX;
	velocityY *= damping;
	particle->velocity.y = velocityY;
	velocityZ *= damping;
	particle->velocity.z = velocityZ;
	// moves with the mean of the old and the new velocity
	particle->position += (cS3DVector3(velocityX, velocityY, velocityZ) + oldVelocity) * (time * 0.5);
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
