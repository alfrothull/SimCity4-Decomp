// cSC4Helicopter_00535560::SetOrientation: turns the helicopter and stores the angle, in degrees * 10, of the rotation from its model direction to the new one.
#include <math.h>
#pragma intrinsic(sqrt, fabs, acos)

extern const float DAT_00b09b34_00535560;    // 1.0f

struct cS3DVector3_00535560
{
	float x, y, z;
	cS3DVector3_00535560() {}
	cS3DVector3_00535560(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_00535560(const cS3DVector3_00535560 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_00535560 &operator=(const cS3DVector3_00535560 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	void Set(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
	cS3DVector3_00535560 operator*(float f) const { cS3DVector3_00535560 product_00535560(*this); product_00535560 *= f; return product_00535560; }
	// a loop over the components: the binary keeps the factor on the x87 stack after the last product_00535560 (0x00535656, 0x005356B9, 0x005356D3)
	cS3DVector3_00535560 &operator*=(float f) { for (int i = 0; i < 3; ++i) (*this)[i] *= f; return *this; }
	float &operator[](int i) { return (&x)[i]; }
	float Dot(const cS3DVector3_00535560 &o) const { return x * o.x + (y * o.y + z * o.z); }
	cS3DVector3_00535560 Cross(const cS3DVector3_00535560 &o) const { return cS3DVector3_00535560(y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x); }
	float LengthSquared_00535560() const { return x * x + (y * y + z * z); }
	float Length() const { return (float)sqrt(LengthSquared_00535560()); }
	void Normalize() { *this *= DAT_00b09b34_00535560 / Length(); }
};
extern const cS3DVector3_00535560 DAT_00b09b40_00535560;    // (0, 0, 1), the direction of the model

struct cS3DQuaternion_00535560
{
	cS3DVector3_00535560 axis;
	float w;
	// Shortest rotation that turns one direction into the other; the same code is expanded in 004FD420.
	// codegen-only: __forceinline, the plain member stays a call (tested in 004FD420, not here), the binary expands it.
	__forceinline void SetRotationBetween(const cS3DVector3_00535560 &from, const cS3DVector3_00535560 &to)
	{
		float cosine = from.Dot(to);
		if (cosine >= 0.9999f)
		{
			axis.Set(0.0f, 0.0f, 0.0f);
			w = 1.0f;
		}
		else if (cosine <= -0.9999f)
		{
			// opposite directions: any axis will do; (0, x, -y) is what the binary computes, although it is not at a right angle
			w = 0.0f;
			axis.Set(0.0f, from.x, -from.y);
			// the binary squares from.x read from the source vector and the negated from.y
			if (from.x * from.x + axis.z * axis.z < 0.0001f * 0.0001f)
				axis.Set(-from.z, 0.0f, from.x);
			axis.Normalize();
		}
		else
		{
			cS3DVector3_00535560 normal = from.Cross(to);
			normal.Normalize();
			axis = normal * (float)sqrt((1.0f - cosine) * 0.5f);
			w = (float)sqrt((1.0f + cosine) * 0.5f);
		}
	}
};

class cSC4Automaton_00535560
{
public:
	void SetOrientation(const cS3DVector3_00535560 &newDirection);     // 0x0050AF10

	char pad_0x000[0x58];
	cS3DVector3_00535560 direction;              // +0x58
	char pad_0x064[0x254 - 0x64];
};
struct tRotorState_00535560_00535560
{
	char pad_0x00[0xfc];
	float angle;                        // +0xfc
};
class cSC4Helicopter_00535560 : public cSC4Automaton_00535560
{
public:
	void SetOrientation(const cS3DVector3_00535560 &newDirection);

	tRotorState_00535560_00535560 *rotor;        // +0x254
};

#pragma code_seg(".text$00535560")
void cSC4Helicopter_00535560::SetOrientation(const cS3DVector3_00535560 &newDirection)
{
	cSC4Automaton_00535560::SetOrientation(newDirection);
	tRotorState_00535560_00535560 *state = rotor;
	if (state)
	{
		cS3DQuaternion_00535560 rotation;
		rotation.SetRotationBetween(DAT_00b09b40_00535560, direction);
		float sine = (float)sqrt(1.0f - rotation.w * rotation.w);
		float angle = (float)acos(rotation.w) * 2.0f;
		cS3DVector3_00535560 axis = rotation.axis * (fabs(sine) < 0.0001f ? 1.0f : 1.0f / sine);
		if (axis.y < 0.0f)
			angle = -angle;
		state->angle = angle * 572.957795f;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
