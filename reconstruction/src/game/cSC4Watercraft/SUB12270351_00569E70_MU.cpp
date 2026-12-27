//@@block 00569E70
// cSC4Watercraft_00569E70: tips the draw transform about the side axis, by an angle that follows the speed (member names inferred).
#include <math.h>
#pragma intrinsic(sin, cos, sqrt)
extern const float DAT_00b0a18c_00569E70;     // numerator of the vector normalisation (1.0f)
extern float DAT_00b22a80_00569E70;           // default fill value of an unset vector component
// codegen-only: every __forceinline in this file; each was compiled alone as a plain inline function: left as a call (0.53 to 0.61)
// or, for the two default constructors, a different frame (0.009 and 0.041).
struct cS3DVector3_00569E70
{
	float x, y, z;
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
	cS3DVector3_00569E70() : x(DAT_00b22a80_00569E70), y(DAT_00b22a80_00569E70), z(DAT_00b22a80_00569E70) {}
	cS3DVector3_00569E70(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_00569E70(const cS3DVector3_00569E70 &other) : x(other.x), y(other.y), z(other.z) {}
	cS3DVector3_00569E70 &operator=(const cS3DVector3_00569E70 &other) { x = other.x; y = other.y; z = other.z; return *this; }
	// the binary keeps the factor on the x87 stack after the third product and pops it, as an unrolled loop does
	cS3DVector3_00569E70 &operator*=(float factor) { for (int i = 0; i < 3; ++i) (&x)[i] *= factor; return *this; }
	static float Length(float x, float y, float z) { return (float)sqrt(x * x + (y * y + z * z)); }
	float Length() const { return Length(x, y, z); }
	void Normalize() { float factor = DAT_00b0a18c_00569E70 / Length(); x = factor * x; y = factor * y; z = factor * z; }
};
inline cS3DVector3_00569E70 operator*(const cS3DVector3_00569E70 &v, float factor) { return cS3DVector3_00569E70(v.x * factor, v.y * factor, v.z * factor); }
inline cS3DVector3_00569E70 Cross_00569E70(const cS3DVector3_00569E70 &a, const cS3DVector3_00569E70 &b)
{
	return cS3DVector3_00569E70(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline float Dot_00569E70(const cS3DVector3_00569E70 &a, const cS3DVector3_00569E70 &b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
struct cS3DMatrix3_00569E70
{
	cS3DVector3_00569E70 rows[3];
	__forceinline cS3DMatrix3_00569E70() {}
	void SetColumn(int i, const cS3DVector3_00569E70 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
	// as in the matched 005682F0
	__forceinline void SetRotation(const cS3DVector3_00569E70 &q, float w)
	{
		float yy = 2.0f * (q.y * q.y);
		float xx = 2.0f * (q.x * q.x);
		float zz = 2.0f * (q.z * q.z);
		rows[2][2] = 1.0f - xx - yy;
		rows[1][1] = 1.0f - xx - zz;
		rows[0][0] = 1.0f - yy - zz;
		float xz = 2.0f * (q.z * q.x);
		float xy = 2.0f * (q.y * q.x);
		float xw = 2.0f * (q.x * w);
		float yz = 2.0f * (q.z * q.y);
		float yw = 2.0f * (q.y * w);
		float zw = 2.0f * (q.z * w);
		rows[0][1] = xy + zw;
		rows[0][2] = xz - yw;
		rows[1][0] = xy - zw;
		rows[1][2] = yz + xw;
		rows[2][0] = yw + xz;
		rows[2][1] = yz - xw;
	}
	// as in the matched 005682F0
	__forceinline void SetAxisAngle(const cS3DVector3_00569E70 &axis, float angle)
	{
		angle *= -0.5f;
		cS3DVector3_00569E70 q(axis);
		float length = axis.Length();   // as in the matched 005CBE10
		q *= DAT_00b0a18c_00569E70 / length;
		q *= (float)sin(angle);
		SetRotation(q, (float)cos(angle));
	}
};
inline cS3DVector3_00569E70 operator*(const cS3DMatrix3_00569E70 &a, const cS3DVector3_00569E70 &v)
{
	cS3DVector3_00569E70 result;
	result[0] = Dot_00569E70(a.rows[0], v);
	result[1] = Dot_00569E70(a.rows[1], v);
	result[2] = Dot_00569E70(a.rows[2], v);
	return result;
}
struct cS3DTransform_00569E70
{
	unsigned char changeCount;
	unsigned char changeFlags;       // 1 moved, 4 rotated
	cS3DMatrix3_00569E70 rotation;            // +0x04
	cS3DVector3_00569E70 position;            // +0x28
	float scale;                     // +0x34
	__forceinline cS3DTransform_00569E70()
	{
		rotation.SetColumn(0, cS3DVector3_00569E70(1.0f, 0.0f, 0.0f));
		rotation.SetColumn(1, cS3DVector3_00569E70(0.0f, 1.0f, 0.0f));
		rotation.SetColumn(2, cS3DVector3_00569E70(0.0f, 0.0f, 1.0f));
		scale = 1.0f;
		position = cS3DVector3_00569E70(0.0f, 0.0f, 0.0f);
		changeFlags = 0;
		changeCount = 0;
	}
	__forceinline void SetRotation(const cS3DVector3_00569E70 &axis, float angle) { rotation.SetAxisAngle(axis, angle); changeFlags |= 4; ++changeCount; }
	void SetPosition(const cS3DVector3_00569E70 &newPosition) { position = newPosition; changeFlags |= 1; ++changeCount; }
	__forceinline void SetDirection(const cS3DVector3_00569E70 &direction, const cS3DVector3_00569E70 &up)
	{
		cS3DVector3_00569E70 forward(direction);
		forward.Normalize();
		cS3DVector3_00569E70 right;
		right = Cross_00569E70(up, forward);
		right.Normalize();
		cS3DVector3_00569E70 newUp_00569E70(Cross_00569E70(forward, right));
		rotation.SetColumn(0, right);
		rotation.SetColumn(1, newUp_00569E70);
		rotation.SetColumn(2, forward);
		changeFlags |= 4;
		++changeCount;
	}
};
// limits a value to a range
inline float Clamp_00569E70(float value, float low, float high)
{
	if (value < low)
		value = low;
	else if (value > high)
		value = high;
	return value;
}
class cSC4Watercraft_00569E70
{
public:
	virtual void vfn_0x00_00569E70();
	void ApplyLean_00569E70(cS3DTransform_00569E70 *transform);         // 0x005682F0
	void ApplyPitch(cS3DTransform_00569E70 *transform);

	char pad_0x004[0x2dc - 0x04];
	float speed;                                      // +0x2dc
	char pad_0x2e0[0x30c - 0x2e0];
	cS3DVector3_00569E70 currentDirection;                     // +0x30c
	char pad_0x318[0x388 - 0x318];
	float pitchPerSpeed;                              // +0x388
	float maxPitch;                                   // +0x38c
};
#pragma code_seg(".text$00569E70")
void cSC4Watercraft_00569E70::ApplyPitch(cS3DTransform_00569E70 *transform)
{
	cS3DVector3_00569E70 side(Cross_00569E70(currentDirection, cS3DVector3_00569E70(0.0f, 1.0f, 0.0f)));
	if (speed != 0.0f)
	{
		ApplyLean_00569E70(transform);
		cS3DVector3_00569E70 up(transform->rotation * cS3DVector3_00569E70(0.0f, 1.0f, 0.0f) * transform->scale);
		up.Normalize();
		cS3DTransform_00569E70 rotation;
		rotation.SetRotation(side, Clamp_00569E70(pitchPerSpeed * speed, 0.0f, maxPitch));
		cS3DVector3_00569E70 heading_00569E70(currentDirection);
		heading_00569E70 = rotation.rotation * heading_00569E70;
		heading_00569E70 *= rotation.scale;
		heading_00569E70.Normalize();
		cS3DVector3_00569E70 position(transform->position);
		if (speed != 0.0f)
			position.y += maxPitch * 0.5f;
		transform->SetDirection(heading_00569E70, up);
		transform->SetPosition(position);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
