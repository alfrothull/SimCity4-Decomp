#include <math.h>
#pragma intrinsic(sqrt, fabs)
extern const float DAT_00b098c4_004F8650;    // 1.0f
template <class T> inline const T &Min_004F8650(const T &a, const T &b) { return b < a ? b : a; }
struct cS3DVector3_004F8650
{
	float x, y, z;
	cS3DVector3_004F8650() {}
	cS3DVector3_004F8650(float a, float b, float c) : x(a), y(b), z(c) {}
	float Length() const { return (float)sqrt(x * x + y * y + z * z); }
	void Normalize()
	{
		float inverse = DAT_00b098c4_004F8650 / Length();
		x *= inverse; y *= inverse; z *= inverse;
	}
	cS3DVector3_004F8650 &operator*=(float factor) { x *= factor; y *= factor; z *= factor; return *this; }
	cS3DVector3_004F8650 &operator+=(const cS3DVector3_004F8650 &o) { x += o.x; y += o.y; z += o.z; return *this; }
};
inline cS3DVector3_004F8650 operator-(const cS3DVector3_004F8650 &a, const cS3DVector3_004F8650 &b) { return cS3DVector3_004F8650(a.x - b.x, a.y - b.y, a.z - b.z); }
inline cS3DVector3_004F8650 operator*(const cS3DVector3_004F8650 &v, float factor) { return cS3DVector3_004F8650(v.x * factor, v.y * factor, v.z * factor); }
class cSoundEaser_004F8650
{
public:
	void Update(float seconds);
private:
	cS3DVector3_004F8650 mTargetPosition;    // +0x00
	cS3DVector3_004F8650 mPosition;          // +0x0c
	int mTargetVolume;              // +0x18
	int mVolume;                    // +0x1c
	float mSpeed;                   // +0x20
	float mVolumeRate;              // +0x24
	char pad_0x28[0x10];
	bool mChanged;                  // +0x38
};
#pragma code_seg(".text$004F8650")
void cSoundEaser_004F8650::Update(float seconds)
{
	cS3DVector3_004F8650 direction = mTargetPosition - mPosition;
	float distance = direction.Length();
	if (distance != 0.0f)
	{
		direction.Normalize();
		mPosition += direction * Min_004F8650(seconds * mSpeed, distance);
	}
	int volume = mVolume;
	float difference = (float)(mTargetVolume - volume);
	float size = (float)fabs(difference);
	if (size != 0.0f)
	{
		float sign = difference / size;
		mVolume = volume + (int)(sign * Min_004F8650(seconds * mVolumeRate, size));
	}
	mChanged = true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
