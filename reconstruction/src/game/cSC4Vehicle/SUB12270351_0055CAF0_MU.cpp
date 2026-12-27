//@@block 0055CAF0
// cSC4Vehicle_0055CAF0::DoPathTick: moves a vehicle along its path and turns it smoothly into the direction of the path.
#include <math.h>
#include <vector>
#pragma intrinsic(fabs, sqrt)

extern const float DAT_00b0a0e8_0055CAF0;    // 1.0f
extern float DAT_00b22978_0055CAF0;          // fill value of an unset vector component

struct cS3DVector3_0055CAF0
{
	float x, y, z;
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
	cS3DVector3_0055CAF0() : x(DAT_00b22978_0055CAF0), y(DAT_00b22978_0055CAF0), z(DAT_00b22978_0055CAF0) {}
	cS3DVector3_0055CAF0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_0055CAF0(const cS3DVector3_0055CAF0 &o) : x(o[0]), y(o[1]), z(o[2]) {}
	cS3DVector3_0055CAF0 &operator=(const cS3DVector3_0055CAF0 &o) { x = o[0]; y = o[1]; z = o[2]; return *this; }
	cS3DVector3_0055CAF0 operator-(const cS3DVector3_0055CAF0 &o) const { return cS3DVector3_0055CAF0(x - o[0], y - o[1], z - o[2]); }
	cS3DVector3_0055CAF0 operator*(float f) const { return cS3DVector3_0055CAF0(x * f, y * f, z * f); }
	cS3DVector3_0055CAF0 &operator*=(float f) { x *= f; y *= f; z *= f; return *this; }
	cS3DVector3_0055CAF0 operator+(const cS3DVector3_0055CAF0 &o) const { return cS3DVector3_0055CAF0(x + o[0], y + o[1], z + o[2]); }
	cS3DVector3_0055CAF0 operator/(float f) const { return *this * (DAT_00b0a0e8_0055CAF0 / f); }
	// codegen-only: __forceinline on IsNear, taken over from the matched twin 00558510 (plain form tested: worse); the
	// binary expands it four times
	__forceinline bool IsNear(const cS3DVector3_0055CAF0 &o) const
	{
		return (float)fabs(x - o[0]) < 0.0001f && (float)fabs(y - o[1]) < 0.0001f && (float)fabs(z - o[2]) < 0.0001f;
	}
};
extern const cS3DVector3_0055CAF0 DAT_00b09a04_0055CAF0;    // marks a vector that is not valid
typedef std::vector<cS3DVector3_0055CAF0> cPathPoints_0055CAF0;

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

class cISC4TrafficNetwork_0055CAF0;
class cISC4City_0055CAF0
{
public:
	V16 V16 V4 V4
	virtual cISC4TrafficNetwork_0055CAF0 *GetTrafficNetwork();                         // +0xa0
};
extern cISC4City_0055CAF0 *DAT_00b43cec_0055CAF0;
class cISC4PathFollower_0055CAF0
{
public:
	V16 V16 V1 V1
	virtual float GetSpeedAt(float fraction);                                   // +0x88
};

class cSC4Vehicle_0055CAF0
{
public:
	V4 V4 V4 V1
	virtual void Remove(int);                                                   // +0x34
	V1 V1
	virtual void MoveTo(const cS3DVector3_0055CAF0 &position, const cS3DVector3_0055CAF0 &direction);   // +0x40
	virtual float GetRadius_0055CAF0();                                                  // +0x44
	V4 V4 V4
	virtual void SetAutomataFlag_0055CAF0(int flag, int on);                                     // +0x78
	virtual bool CheckAutomataFlag_0055CAF0(int flag);                                             // +0x7c
	V1 V1
	virtual float GetCurrentSpeed_0055CAF0();                                                   // +0x88
	V1
	virtual void SetSpeed_0055CAF0(float speed);                                         // +0x90
	V16 V16 V4 V4 V1 V1
	virtual void HandleReachedRouteDestination_0055CAF0();                                               // +0x13c
	V4 V4
	virtual bool GetSpecialRouteFlag_0055CAF0();                                                 // +0x160
	V4 V4 V4 V1
	virtual void SendCallbackMessage_0055CAF0(int state, int arg);                                  // +0x198
	V16 V4 V1 V1
	virtual float GetSpeedModifier_0055CAF0();                                             // +0x1f4
	V4 V1 V1 V1
	virtual bool InterpolateAlongPath_0055CAF0(float distance, const cS3DVector3_0055CAF0 &from, cS3DVector3_0055CAF0 &to, int &segment,
		cPathPoints_0055CAF0 *path, float &remaining);                                   // +0x214
	V16 V1
	virtual float GetSafeDistance_0055CAF0();                                             // +0x25c
	V4 V4 V1
	virtual void vfn_0x284_0055CAF0();

	bool DoPathTick(float elapsed);

	char pad_0x004[0x40 - 4];
	cS3DVector3_0055CAF0 position;               // +0x40
	cS3DVector3_0055CAF0 center;                 // +0x4c
	char pad_0x058[0x7c - 0x58];
	float length;                       // +0x7c
	char pad_0x080[0x94 - 0x80];
	float speed;                        // +0x94
	char pad_0x098[0xb0 - 0x98];
	cISC4PathFollower_0055CAF0 *follower;        // +0xb0
	char pad_0x0b4[0x1f8 - 0xb4];
	cPathPoints_0055CAF0 *path;                  // +0x1f8
	int segment;                        // +0x1fc
	char pad_0x200[0x22c - 0x200];
	int field_0x22c;
	char pad_0x230[0x23c - 0x230];
	int field_0x23c;
	char pad_0x240[0x260 - 0x240];
	float distance;                     // +0x260
	cS3DVector3_0055CAF0 front;                  // +0x264
	cS3DVector3_0055CAF0 heading;                // +0x270
};

#pragma code_seg(".text$0055CAF0")
bool cSC4Vehicle_0055CAF0::DoPathTick(float elapsed)
{
	bool result = true;
	cS3DVector3_0055CAF0 oldPosition_0055CAF0(position);
	DAT_00b43cec_0055CAF0->GetTrafficNetwork();
	float currentSpeed = GetCurrentSpeed_0055CAF0();
	float step = GetSpeedModifier_0055CAF0() * currentSpeed * elapsed;
	if (GetSpecialRouteFlag_0055CAF0() && field_0x23c == field_0x22c && CheckAutomataFlag_0055CAF0(0x20))
	{
		HandleReachedRouteDestination_0055CAF0();
		return result;
	}
	vfn_0x284_0055CAF0();
	float maximumStep = GetSafeDistance_0055CAF0();
	if (follower && maximumStep < 16.0f)
		SetSpeed_0055CAF0(follower->GetSpeedAt(0.5f));
	if (!(step < maximumStep))
		step = maximumStep;
	if (step > 0.0f)
	{
		if (front.IsNear(DAT_00b09a04_0055CAF0))
			front = position;
		cS3DVector3_0055CAF0 newFront;
		if (!InterpolateAlongPath_0055CAF0(step, front, newFront, segment, path, distance))
		{
			SetAutomataFlag_0055CAF0(4, 1);
			SendCallbackMessage_0055CAF0(4, 0);
		}
		else
		{
			cS3DVector3_0055CAF0 direction;
			cS3DVector3_0055CAF0 delta = (*path)[segment + 1] - (*path)[segment];
			// the binary squares x, z and y in this order here and at the end
			float size = (float)sqrt(delta[1] * delta[1] + delta[2] * delta[2] + delta[0] * delta[0]);
			if (size > 1e-05f)
			{
				direction = delta;
				direction *= DAT_00b0a0e8_0055CAF0 / size;
				if (!heading.IsNear(DAT_00b09a04_0055CAF0))
					direction = (direction * 2.0f + heading) / 3.0f;
			}
			else if (!heading.IsNear(DAT_00b09a04_0055CAF0))
				direction = heading;
			else
				direction = cS3DVector3_0055CAF0(0.0f, 0.0f, 1.0f);
			center = newFront - direction * length * 0.5f;
			MoveTo(center, direction);
			heading = direction;
			front = newFront;
			SetAutomataFlag_0055CAF0(0x20, 0);
		}
	}
	else
	{
		SetAutomataFlag_0055CAF0(0x20, 1);
		if (step < -GetRadius_0055CAF0() && !CheckAutomataFlag_0055CAF0(0x40))
		{
			Remove(0);
			result = false;
		}
	}
	cS3DVector3_0055CAF0 moved = position - oldPosition_0055CAF0;
	speed = (float)sqrt(moved[1] * moved[1] + moved[2] * moved[2] + moved[0] * moved[0]) / elapsed;
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
