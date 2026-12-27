//@@block 005B6C40
// cSC4ParticlesEffect_005B6C40::UpdateAttraction (name inferred): direction and strength of the attraction towards the wind source,
// or towards the point the emitter box moves away from. Class as in 0x005B9790.
#include <math.h>
#include <vector>
#pragma intrinsic(sqrt)

typedef unsigned int uint32_t;
extern const float DAT_00b0a664_005B6C40;	// 1.0f, in the data section; the other 1.0f of this function are literals
extern float DAT_00b22d70_005B6C40;	// fill value of an unset vector component

struct cS3DVector3_005B6C40
{
	float x, y, z;
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
	cS3DVector3_005B6C40() : x(DAT_00b22d70_005B6C40), y(DAT_00b22d70_005B6C40), z(DAT_00b22d70_005B6C40) {}
	cS3DVector3_005B6C40(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_005B6C40 &operator=(const cS3DVector3_005B6C40 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_005B6C40 operator+(const cS3DVector3_005B6C40 &o) const { return cS3DVector3_005B6C40(x + o.x, y + o.y, z + o.z); }
	cS3DVector3_005B6C40 operator*(float f) const { return cS3DVector3_005B6C40(x * f, y * f, z * f); }
	cS3DVector3_005B6C40 &operator*=(float f) { x *= f; y *= f; z *= f; return *this; }
};

inline int FloorToInt_005B6C40(float value)
{
	// adding 1.5 * 2^23 leaves the rounded integer in the low bits of the float
	float rounded = value - 0.5f + 12582912.0f;
	int result = *reinterpret_cast<int *>(&rounded) - 0x4b400000;
	int next = result + 1;
	if (value == (float)next)
		result = next;
	return result;
}

// samples at equal distances over 0..1
struct cFloatCurve_005B6C40
{
	// linear interpolation
	// codegen-only: the binary expands it under three nested conditions, where the plain inline member stays a call
	__forceinline float Sample(float position) const
	{
		uint32_t last = values.size() - 1;
		if (last == 0)
			return values[0];
		float exact = (float)last * position;
		uint32_t index = FloorToInt_005B6C40(exact);
		float fraction = exact - (float)index;
		if (fraction > 0.0f)
			return (values[index + 1] - values[index]) * fraction + values[index];
		return values[index];
	}
	std::vector<float> values;
};

struct cS3DTransform_005B6C40
{
	float rotation[3][3];
	cS3DVector3_005B6C40 position;
	float scale;
};
struct cS3DBox_005B6C40
{
	cS3DVector3_005B6C40 low, high;
};
struct cSC4ParticlesDescription_005B6C40
{
	bool HasFlag(int bit) const { return (flags >> bit) & 1; }
	uint32_t flags;
	char pad_0x04[0x1a0];
	cFloatCurve_005B6C40 attractorStrength;	// +0x1a4
	float attractorRange;	// +0x1b0
	int attractorType;	// +0x1b4
};
// looks for the nearest occupant of one type
class cNearestOccupantFilter_005B6C40
{
public:
	cNearestOccupantFilter_005B6C40();	// 0x005B2A40
	~cNearestOccupantFilter_005B6C40();	// 0x005E8C40
	char pad_0x00[0x34];
	cS3DVector3_005B6C40 center;
	int type;
};
class cISC4AutomataControllerManager_005B6C40
{
public:
	virtual void vfn_0x00_005B6C40();
	virtual void vfn_0x04_005B6C40();
	virtual void vfn_0x08_005B6C40();
	virtual void vfn_0x0c_005B6C40();
	virtual void vfn_0x10_005B6C40();
	virtual void vfn_0x14_005B6C40();
	virtual void vfn_0x18_005B6C40();
	virtual void vfn_0x1c_005B6C40();
	virtual void vfn_0x20_005B6C40();
	virtual void vfn_0x24_005B6C40();
	virtual void vfn_0x28_005B6C40();
	virtual void vfn_0x2c_005B6C40();
	virtual void vfn_0x30_005B6C40();
	virtual void vfn_0x34_005B6C40();
	virtual void vfn_0x38_005B6C40();
	virtual void vfn_0x3c_005B6C40();
	virtual void vfn_0x40_005B6C40();
	virtual void vfn_0x44_005B6C40();
	virtual void vfn_0x48_005B6C40();
	virtual void vfn_0x4c_005B6C40();
	virtual void vfn_0x50_005B6C40();
	virtual void vfn_0x54_005B6C40();
	virtual void GetCompositeAttractionEffect(cNearestOccupantFilter_005B6C40 *filter, cS3DVector3_005B6C40 *offset, int *cellX, int *cellZ);	// +0x58
};
class cISC4City_005B6C40
{
public:
	virtual void vfn_0x00_005B6C40();
	virtual void vfn_0x04_005B6C40();
	virtual void vfn_0x08_005B6C40();
	virtual void vfn_0x0c_005B6C40();
	virtual void vfn_0x10_005B6C40();
	virtual void vfn_0x14_005B6C40();
	virtual void vfn_0x18_005B6C40();
	virtual void vfn_0x1c_005B6C40();
	virtual void vfn_0x20_005B6C40();
	virtual void vfn_0x24_005B6C40();
	virtual void vfn_0x28_005B6C40();
	virtual void vfn_0x2c_005B6C40();
	virtual void vfn_0x30_005B6C40();
	virtual void vfn_0x34_005B6C40();
	virtual void vfn_0x38_005B6C40();
	virtual void vfn_0x3c_005B6C40();
	virtual void vfn_0x40_005B6C40();
	virtual void vfn_0x44_005B6C40();
	virtual void vfn_0x48_005B6C40();
	virtual void vfn_0x4c_005B6C40();
	virtual void vfn_0x50_005B6C40();
	virtual void vfn_0x54_005B6C40();
	virtual void vfn_0x58_005B6C40();
	virtual void vfn_0x5c_005B6C40();
	virtual void vfn_0x60_005B6C40();
	virtual void vfn_0x64_005B6C40();
	virtual void vfn_0x68_005B6C40();
	virtual void vfn_0x6c_005B6C40();
	virtual void vfn_0x70_005B6C40();
	virtual void vfn_0x74_005B6C40();
	virtual void vfn_0x78_005B6C40();
	virtual void vfn_0x7c_005B6C40();
	virtual void vfn_0x80_005B6C40();
	virtual void vfn_0x84_005B6C40();
	virtual void vfn_0x88_005B6C40();
	virtual void vfn_0x8c_005B6C40();
	virtual void vfn_0x90_005B6C40();
	virtual void vfn_0x94_005B6C40();
	virtual void vfn_0x98_005B6C40();
	virtual void vfn_0x9c_005B6C40();
	virtual void vfn_0xa0_005B6C40();
	virtual void vfn_0xa4_005B6C40();
	virtual void vfn_0xa8_005B6C40();
	virtual void vfn_0xac_005B6C40();
	virtual void vfn_0xb0_005B6C40();
	virtual void vfn_0xb4_005B6C40();
	virtual void vfn_0xb8_005B6C40();
	virtual cISC4AutomataControllerManager_005B6C40 *GetAutomataControllerManager();	// +0xbc
};
extern cISC4City_005B6C40 *DAT_00b43cec_005B6C40;

class cSC4ParticlesEffect_005B6C40
{
public:
	void UpdateAttraction();
private:
	char pad_0x00[0x24];
	cSC4ParticlesDescription_005B6C40 *mDescription;
	char pad_0x28[0x8c];
	cS3DVector3_005B6C40 mAcceleration;	// +0xb4
	char pad_0xc0[8];
	cS3DTransform_005B6C40 mTransform;	// +0xc8
	char pad_0xfc[0x70];
	cS3DVector3_005B6C40 mDrift;	// +0x16c
	cS3DVector3_005B6C40 mAttractor;	// +0x178
	float mAttraction;	// +0x184
	char pad_0x188[0x18];
	cS3DBox_005B6C40 mBounds;	// +0x1a0
	char pad_0x1b8[0x18];
	float mAttractorStrength;	// +0x1d0
};

#pragma code_seg(".text$005B6C40")
void cSC4ParticlesEffect_005B6C40::UpdateAttraction()
{
	if (mDescription->HasFlag(27))
	{
		mAttractor = mAcceleration;
		return;
	}
	cS3DVector3_005B6C40 direction;
	float distance, strength;
	if (mDescription->attractorType != 0)
	{
		cNearestOccupantFilter_005B6C40 filter;
		filter.center = (mBounds.low + mBounds.high) * 0.5f;
		filter.type = mDescription->attractorType;
		int cellX, cellZ;
		DAT_00b43cec_005B6C40->GetAutomataControllerManager()->GetCompositeAttractionEffect(&filter, &direction, &cellZ, &cellX);
		distance = 0.0f;
		float length = -(float)sqrt(direction[2] * direction[2] + direction[1] * direction[1] + direction[0] * direction[0]);
		float inverse = DAT_00b0a664_005B6C40 / length;
		direction *= inverse;
		strength = length;
	}
	else
	{
		cS3DVector3_005B6C40 center = (mBounds.low + mBounds.high) * 0.5f;
		cS3DVector3_005B6C40 toAttractor_005B6C40(mAttractor.x - center.x, 0.0f, mAttractor.z - center.z);
		direction = toAttractor_005B6C40;
		distance = (float)sqrt(direction[2] * direction[2] + direction[0] * direction[0]);
		if (distance > 0.0f)
		{
			float inverse = DAT_00b0a664_005B6C40 / distance;
			direction[0] = toAttractor_005B6C40.x * inverse;
			direction[1] = toAttractor_005B6C40.y * inverse;
			direction[2] = toAttractor_005B6C40.z * inverse;
		}
		strength = mAttraction;
	}
	if (strength != 0.0f)
	{
		float position = distance / mDescription->attractorRange;
		if (position < 0.0f)
			position = 0.0f;
		else if (position > 1.0f)
			position = 1.0f;
		float force = mDescription->attractorStrength.Sample(position) * strength;
		if (mDescription->HasFlag(26))
		{
			mAttractorStrength = force;
			mDrift = cS3DVector3_005B6C40(0.0f, 0.0f, 0.0f);
			return;
		}
		float localX = direction[2] * mTransform.rotation[2][0] + direction[1] * mTransform.rotation[1][0] + direction[0] * mTransform.rotation[0][0];
		float localY = direction[2] * mTransform.rotation[2][1] + direction[1] * mTransform.rotation[1][1] + direction[0] * mTransform.rotation[0][1];
		float localZ = direction[2] * mTransform.rotation[2][2] + direction[1] * mTransform.rotation[1][2] + direction[0] * mTransform.rotation[0][2];
		direction = cS3DVector3_005B6C40(localX, localY, localZ) * (DAT_00b0a664_005B6C40 / mTransform.scale);
		mDrift = direction * force;
		return;
	}
	mDrift = cS3DVector3_005B6C40(0.0f, 0.0f, 0.0f);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
