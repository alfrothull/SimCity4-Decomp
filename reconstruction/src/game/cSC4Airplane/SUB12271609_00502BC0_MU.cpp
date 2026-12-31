#include <algorithm>
#include <math.h>
#include "cISC4EffectsManager.h"
#include "cISTETerrain.h"
#pragma intrinsic(sqrt)

extern const float kOne_00502BC0;                 // 0x00B098F4, 1.0f
struct cS3DVector3_00502BC0
{
	float x, y, z;
	cS3DVector3_00502BC0() {}
	// by value: the binary writes the scaled x of the side vector to a slot of its own
	cS3DVector3_00502BC0 Normalized() const { float scale = kOne_00502BC0 / Length(); return cS3DVector3_00502BC0(x * scale, y * scale, z * scale); }
	cS3DVector3_00502BC0(float newX, float newY, float newZ) : x(newX), y(newY), z(newZ) {}
	cS3DVector3_00502BC0 &operator=(const cS3DVector3_00502BC0 &other) { x = other.x; y = other.y; z = other.z; return *this; }
	float LengthSquared_00502BC0() const { return x * x + y * y + z * z; }
	float Length() const { return (float)sqrt(LengthSquared_00502BC0()); }
	void Normalize()
	{
		float scale = kOne_00502BC0 / Length();
		x *= scale;
		y *= scale;
		z *= scale;
	}
};
inline float Dot_00502BC0(const cS3DVector3_00502BC0 &a, const cS3DVector3_00502BC0 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline cS3DVector3_00502BC0 operator+(const cS3DVector3_00502BC0 &a, const cS3DVector3_00502BC0 &b) { return cS3DVector3_00502BC0(a.x + b.x, a.y + b.y, a.z + b.z); }
inline cS3DVector3_00502BC0 operator-(const cS3DVector3_00502BC0 &a, const cS3DVector3_00502BC0 &b) { return cS3DVector3_00502BC0(a.x - b.x, a.y - b.y, a.z - b.z); }
inline cS3DVector3_00502BC0 operator*(const cS3DVector3_00502BC0 &a, float scale) { return cS3DVector3_00502BC0(a.x * scale, a.y * scale, a.z * scale); }
inline cS3DVector3_00502BC0 Cross_00502BC0(const cS3DVector3_00502BC0 &a, const cS3DVector3_00502BC0 &b)
{
	return cS3DVector3_00502BC0(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
extern const cS3DVector3_00502BC0 kUpVector_00502BC0;      // 0x00B0991C

extern cISTETerrain *gTerrain_00502BC0;           // 0x00B43CF4
extern cISC4EffectsManager *gEffectsManager_00502BC0;   // 0x00B43D1C

class cSC4Airplane_00502BC0
{
public:
	bool AI_GotoDestination(const cS3DVector3_00502BC0 &destination, float dt);
	void AI_TakeOff_00502BC0(float dt);                                            // 0x00502850
	bool AI_TurnToVector_00502BC0(const cS3DVector3_00502BC0 &vector, float dt);            // 0x005004A0
	bool AI_FollowVectorAndTurn_00502BC0(const cS3DVector3_00502BC0 &toPoint, const cS3DVector3_00502BC0 &point, const cS3DVector3_00502BC0 &nextVector, float dt);   // 0x00500D50
	void AI_ApproachAltitude_00502BC0(float altitude, bool land, float dt);        // 0x004FD8A0
	float GetAltitude_00502BC0(const cS3DVector3_00502BC0 &location);                       // 0x004FB0B0
	void ClampToWorld_00502BC0(cS3DVector3_00502BC0 &location);                             // 0x004FB180

	char pad_0x000[0x40];
	cS3DVector3_00502BC0 position;                // +0x40
	char pad_0x04c[0x58 - 0x4c];
	cS3DVector3_00502BC0 direction;               // +0x58
	char pad_0x064[0x1ec - 0x64];
	int state;                           // +0x1ec, 3 and above: flying
	char pad_0x1f0[0x234 - 0x1f0];
	cS3DVector3_00502BC0 velocity;                // +0x234
	char pad_0x240[0x290 - 0x240];
	float climbSlope;                    // +0x290
	char pad_0x294[0x2b0 - 0x294];
	cS3DVector3_00502BC0 startPoint;              // +0x2b0
	char pad_0x2bc[0x2ec - 0x2bc];
	int legCount;                        // +0x2ec
	char pad_0x2f0[0x2fc - 0x2f0];
	int turnMode;                        // +0x2fc
};

#pragma code_seg(".text$00502BC0")
bool cSC4Airplane_00502BC0::AI_GotoDestination(const cS3DVector3_00502BC0 &destination, float dt)
{
	if (state < 3)
	{
		AI_TakeOff_00502BC0(dt);
		return false;
	}
	// The difference is written out by component here and with operator- for heading. The class uses both forms: the
	// matched DetectCollisions (0x00501C30) differs in 29 rows with operator- in place of its written out difference, the
	// matched AI_Taxi (0x00500980) needs operator-. With operator- here two products of Cross_00502BC0() load their factors
	// in the other order (8 rows).
	cS3DVector3_00502BC0 course(destination.x - startPoint.x, destination.y - startPoint.y, destination.z - startPoint.z);
	// the length is stored (fst) and the scale is computed apart from it, so Normalize() does not return it
	float courseLength = course.Length();
	course.Normalize();
	cS3DVector3_00502BC0 heading = destination - position;
	float distance = heading.Length();
	heading.Normalize();
	if (distance < 640.0f && Dot_00502BC0(heading, course) < -0.5f)
	{
		startPoint = position;
		turnMode = 0;
	}
	bool onCourse = false;
	if (courseLength < 640.0f)
	{
		cS3DVector3_00502BC0 side = Cross_00502BC0(course, kUpVector_00502BC0).Normalized();
		cS3DVector3_00502BC0 turnPoint = side * 640.0f + startPoint;
		ClampToWorld_00502BC0(turnPoint);
		if (legCount == 0)
		{
			if (AI_TurnToVector_00502BC0(turnPoint - startPoint, dt))
			{
				++legCount;
				turnMode = 0;
			}
		}
		else
		{
			onCourse = AI_FollowVectorAndTurn_00502BC0(turnPoint - position, turnPoint, destination - turnPoint, dt);
			if (turnMode == 2 && Dot_00502BC0(heading, direction) < -0.5f)
			{
				startPoint = position;
				legCount = 0;
				turnMode = 0;
			}
		}
	}
	else
		onCourse = AI_TurnToVector_00502BC0(destination - position, dt);

	float altitude = destination.y;
	cISTETerrain *terrain = gTerrain_00502BC0;      // read before the other object's call and kept in ebp across it
	float lowest = std::max(terrain->MaxHeight(), gEffectsManager_00502BC0->GetTallestBuildingAltitude());
	if (altitude < lowest)
	{
		altitude += distance * climbSlope;
		if (altitude > lowest)
			altitude = lowest;
	}
	AI_ApproachAltitude_00502BC0(altitude, false, dt);
	float speed = velocity.Length();
	float height = position.y - GetAltitude_00502BC0(destination);
	if (onCourse && (float)sqrt(height) * speed * 0.15f > distance)
		return true;
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
