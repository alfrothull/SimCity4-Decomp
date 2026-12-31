// 004FFD80: flies the aircraft in steps of 0.1 until its heading_004FFD80 turns at a constant rate, and returns that rate in
// degrees-like units (ten times the angle turned per step). Twin of 004FF840, whose types are used here.
#include <math.h>
#pragma intrinsic(sin, cos, sqrt, fabs, acos)
#include "cS3DMatrix3.h"

extern const float DAT_00b098f4_004FFD80;    // 1.0f

inline float LengthSquared(const cS3DVector3 &v) { return v.x * v.x + (v.y * v.y + v.z * v.z); }
inline void SetLength(cS3DVector3 &v, float length)
{
	float lengthSquared = LengthSquared(v);
	if (lengthSquared > 0.0f)
	{
		float scale = length / (float)sqrt(lengthSquared);
		v.x *= scale;
		v.y *= scale;
		v.z *= scale;
	}
}

struct cS3DTransform_004FFD80
{
	unsigned char changeCount, changeFlags;
	cS3DMatrix3 rotation;    // +0x04
	cS3DVector3 position;    // +0x28
	float scale;             // +0x34
	cS3DTransform_004FFD80()
	{
		rotation.rows[0][0] = 1.0f; rotation.rows[1][0] = 0.0f; rotation.rows[2][0] = 0.0f;
		rotation.rows[0][1] = 0.0f; rotation.rows[1][1] = 1.0f; rotation.rows[2][1] = 0.0f;
		rotation.rows[0][2] = 0.0f; rotation.rows[1][2] = 0.0f; rotation.rows[2][2] = 1.0f;
		scale = 1.0f;
		position.x = 0.0f; position.y = 0.0f; position.z = 0.0f;
		changeFlags = 0;
		changeCount = 0;
	}
};
struct tFlightControls_004FFD80 { cS3DVector3 a, b; };

class cSC4Airplane_004FFD80
{
public:
	float GetSteadyTurnRate();

private:
	void CalculateForces_004FFD80(cS3DVector3 *force, cS3DVector3 *velocity, cS3DVector3 *heading_004FFD80, tFlightControls_004FFD80 *controls);   // 0x004FE850
	void Move_004FFD80(cS3DVector3 *velocity, cS3DVector3 *heading_004FFD80, tFlightControls_004FFD80 *controls, cS3DTransform_004FFD80 *transform, float elapsed);   // 0x004FE050

	char pad_0x000[0x24c];
	float mass;                  // +0x24c
	char pad_0x250[4];
	float speed;                 // +0x254
	float maxSpeed;              // +0x258
	char pad_0x25c[0x274 - 0x25c];
	float pitch;                 // +0x274
	char pad_0x278[0x31c - 0x278];
	float field_0x31c;
	float field_0x320;
};

#pragma code_seg(".text$004FFD80")
float cSC4Airplane_004FFD80::GetSteadyTurnRate()
{
	float angle = pitch;
	cS3DVector3 heading_004FFD80(0.0f, (float)sin(angle), (float)cos(angle));
	tFlightControls_004FFD80 controls;
	controls.a.x = field_0x320;
	controls.a.y = 1.0f;
	controls.a.z = 1.0f;
	controls.b.x = field_0x31c;
	controls.b.y = 1.0f;
	controls.b.z = 0.0f;
	bool done = false;
	int stepsLeft = 100;
	cS3DVector3 velocity = heading_004FFD80 * speed;
	float turnRate = 0.0f;
	do
	{
		if (--stepsLeft < 0)
			break;
		cS3DVector3 force;
		CalculateForces_004FFD80(&force, &velocity, &heading_004FFD80, &controls);
		cS3DVector3 acceleration = force * (DAT_00b098f4_004FFD80 / mass);
		cS3DVector3 newVelocity = acceleration * 0.1f + velocity;
		float newSpeed = (float)sqrt(LengthSquared(newVelocity));
		if (newSpeed < 0.0001f)
			SetLength(newVelocity, 0.0f);
		else if (newSpeed > maxSpeed)
			SetLength(newVelocity, maxSpeed);
		cS3DVector3 oldHeading = heading_004FFD80;
		cS3DTransform_004FFD80 transform;
		Move_004FFD80(&velocity, &heading_004FFD80, &controls, &transform, 0.1f);
		float dot = oldHeading.Dot(heading_004FFD80);
		float cosine;
		if (dot < -1.0f)
			cosine = -1.0f;
		else if (dot > 1.0f)
			cosine = 1.0f;
		else
			cosine = dot;
		float newTurnRate = (float)acos(cosine) * 10.0f;
		if (fabs(newTurnRate - turnRate) < 0.001f)
			done = true;
		turnRate = newTurnRate;
		velocity = newVelocity;
	} while (!done);
	return turnRate;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
