// 004FFAE0: flies the aircraft in steps of 0.1 until its vertical speed is steady, and returns the slope of the path
// (climb over forward speed). Written on the types of its matched twin 004FFD80.
#include <math.h>
#pragma intrinsic(sin, cos, sqrt, fabs, acos)

extern const float DAT_00b098f4_004FFAE0;    // 1.0f

struct cS3DVector3_004FFAE0
{
	float x, y, z;
	cS3DVector3_004FFAE0() {}
	cS3DVector3_004FFAE0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	float LengthSquared() const { return x * x + (y * y + z * z); }
	void SetLength(float length)
	{
		float lengthSquared = LengthSquared();
		if (lengthSquared > 0.0f)
		{
			float scale = length / (float)sqrt(lengthSquared);
			x *= scale;
			y *= scale;
			z *= scale;
		}
	}
};
inline cS3DVector3_004FFAE0 operator*(const cS3DVector3_004FFAE0 &v, float s) { return cS3DVector3_004FFAE0(v.x * s, v.y * s, v.z * s); }
inline cS3DVector3_004FFAE0 operator+(const cS3DVector3_004FFAE0 &a, const cS3DVector3_004FFAE0 &b) { return cS3DVector3_004FFAE0(a.x + b.x, a.y + b.y, a.z + b.z); }

struct cS3DMatrix3_004FFAE0 { float m[3][3]; };
struct cS3DTransform_004FFAE0
{
	unsigned char changeCount, changeFlags;
	cS3DMatrix3_004FFAE0 rotation;    // +0x04
	cS3DVector3_004FFAE0 position;    // +0x28
	float scale;             // +0x34
	cS3DTransform_004FFAE0()
	{
		rotation.m[0][0] = 1.0f; rotation.m[1][0] = 0.0f; rotation.m[2][0] = 0.0f;
		rotation.m[0][1] = 0.0f; rotation.m[1][1] = 1.0f; rotation.m[2][1] = 0.0f;
		rotation.m[0][2] = 0.0f; rotation.m[1][2] = 0.0f; rotation.m[2][2] = 1.0f;
		scale = 1.0f;
		position.x = 0.0f; position.y = 0.0f; position.z = 0.0f;
		changeFlags = 0;
		changeCount = 0;
	}
};
struct tFlightControls_004FFAE0 { cS3DVector3_004FFAE0 a, b; };

class cSC4Airplane_004FFAE0
{
public:
	float GetSteadyGlideSlope();

private:
	void CalculateForces_004FFAE0(cS3DVector3_004FFAE0 *force, cS3DVector3_004FFAE0 *velocity, cS3DVector3_004FFAE0 *heading_004FFAE0, tFlightControls_004FFAE0 *controls);   // 0x004FE850
	void Move_004FFAE0(cS3DVector3_004FFAE0 *velocity, cS3DVector3_004FFAE0 *heading_004FFAE0, tFlightControls_004FFAE0 *controls, cS3DTransform_004FFAE0 *transform, float elapsed);   // 0x004FE050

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

#pragma code_seg(".text$004FFAE0")
float cSC4Airplane_004FFAE0::GetSteadyGlideSlope()
{
	float angle = pitch;
	cS3DVector3_004FFAE0 heading_004FFAE0(0.0f, (float)sin(angle), (float)cos(angle));
	tFlightControls_004FFAE0 controls;
	controls.a.x = -1.0f;
	controls.a.y = 0.0f;
	controls.a.z = 0.0f;
	controls.b.x = field_0x31c;
	controls.b.y = 1.0f;
	controls.b.z = 0.0f;
	bool done = false;
	int stepsLeft = 100;
	cS3DVector3_004FFAE0 velocity = heading_004FFAE0 * speed;
	do
	{
		if (--stepsLeft < 0)
			break;
		cS3DVector3_004FFAE0 force;
		CalculateForces_004FFAE0(&force, &velocity, &heading_004FFAE0, &controls);
		cS3DVector3_004FFAE0 acceleration = force * (DAT_00b098f4_004FFAE0 / mass);
		cS3DVector3_004FFAE0 newVelocity = acceleration * 0.1f + velocity;
		float newSpeed = (float)sqrt(newVelocity.LengthSquared());
		if (newSpeed < 0.0001f)
			newVelocity.SetLength(0.0f);
		else if (newSpeed > maxSpeed)
			newVelocity.SetLength(maxSpeed);
		if (fabs(newVelocity.y - velocity.y) < 0.05f)
			done = true;
		cS3DTransform_004FFAE0 transform;
		Move_004FFAE0(&velocity, &heading_004FFAE0, &controls, &transform, 0.1f);
		velocity = newVelocity;
	} while (!done);
	return (float)fabs(velocity.y / velocity.z);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
