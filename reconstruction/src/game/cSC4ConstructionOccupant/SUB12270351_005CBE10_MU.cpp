// cSC4ConstructionOccupant_005CBE10: turns the second model (+0x104) about the vertical axis
#include <math.h>
#pragma intrinsic(sin, cos, sqrt)

// 0xB0A7F8, only read here; a plain 1.0f would be folded, the binary divides by loading it from .data
static float gUnitLength = 1.0f;

struct cS3DVector3_005CBE10
{
	float x, y, z;
	cS3DVector3_005CBE10() {}
	cS3DVector3_005CBE10(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_005CBE10(const cS3DVector3_005CBE10 &o) : x(o.x), y(o.y), z(o.z) {}
	void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
	float &operator[](int i) { return (&x)[i]; }
	// The binary stores and reads back every component, also the last one: a loop over the components.
	cS3DVector3_005CBE10 &operator*=(float factor)
	{
		for (int i = 0; i < 3; i++)
			(*this)[i] *= factor;
		return *this;
	}
};
// (SetColumn_005CBE10, SetIdentity as in the constructor 0x5997B0)
struct cS3DMatrix3_005CBE10
{
	cS3DVector3_005CBE10 rows[3];
	void SetColumn_005CBE10(int i, const cS3DVector3_005CBE10 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
	void SetIdentity()
	{
		SetColumn_005CBE10(0, cS3DVector3_005CBE10(1.0f, 0.0f, 0.0f));
		SetColumn_005CBE10(1, cS3DVector3_005CBE10(0.0f, 1.0f, 0.0f));
		SetColumn_005CBE10(2, cS3DVector3_005CBE10(0.0f, 0.0f, 1.0f));
	}
	// codegen-only: __forceinline (left as a call by cl without it)
	__forceinline void SetRotation_005CBE10(const cS3DVector3_005CBE10 &q, float w)
	{
		float yy = 2.0f * (q.y * q.y);
		float xx = 2.0f * (q.x * q.x);
		float zz = 2.0f * (q.z * q.z);
		rows[2].z = 1.0f - xx - yy;
		rows[1].y = 1.0f - xx - zz;
		rows[0].x = 1.0f - yy - zz;
		float xz = 2.0f * (q.z * q.x);
		float xy = 2.0f * (q.y * q.x);
		float xw = 2.0f * (q.x * w);
		float yz = 2.0f * (q.z * q.y);
		float yw = 2.0f * (q.y * w);
		float zw = 2.0f * (q.z * w);
		rows[0].y = xy + zw;
		rows[0].z = xz - yw;
		rows[1].x = xy - zw;
		rows[1].z = yz + xw;
		rows[2].x = yw + xz;
		rows[2].y = yz - xw;
	}
	// codegen-only: __forceinline (left as a call by cl without it)
	__forceinline void SetAxisAngle(const cS3DVector3_005CBE10 &axis, float halfAngle)
	{
		cS3DVector3_005CBE10 q(axis);
		float length = (float)sqrt(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);
		q *= gUnitLength / length;
		q *= (float)sin(halfAngle);
		SetRotation_005CBE10(q, (float)cos(halfAngle));
	}
};
struct cS3DTransform_005CBE10
{
	enum { kHasPosition = 1, kHasScale = 2, kHasRotation = 4 };
	unsigned char changeCount;
	unsigned char flags;
	cS3DMatrix3_005CBE10 rotation;    // +0x04
	cS3DVector3_005CBE10 position;    // +0x28
	float scale;             // +0x34
	cS3DTransform_005CBE10() { SetIdentity(); }
	void SetIdentity()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		flags = 0;
		changeCount = 0;
	}
	void SetRotationChanged() { flags |= kHasRotation; ++changeCount; }
};

#define SLOT_005CBE10(n) virtual void vfn_0x##n();   // slots without a known role are named after their vtable offset
#define SLOT4_005CBE10(n) SLOT_005CBE10(n##0) SLOT_005CBE10(n##4) SLOT_005CBE10(n##8) SLOT_005CBE10(n##c)
class cS3DModelInstance_005CBE10
{
public:
	SLOT4_005CBE10(0) SLOT4_005CBE10(1) SLOT_005CBE10(20)
	virtual void GetTransform(cS3DTransform_005CBE10 *transform);        // +0x24
	virtual void SetTransform(const cS3DTransform_005CBE10 *transform);  // +0x28
};
class cSC4ConstructionOccupant_005CBE10
{
public:
	void SetCraneYaw(float yaw);

private:
	char pad_0x000[0x104];
	cS3DModelInstance_005CBE10 *mCraneTop;                               // +0x104
};

#pragma code_seg(".text$005CBE10")
void cSC4ConstructionOccupant_005CBE10::SetCraneYaw(float yaw)
{
	yaw += 3.1415927f;
	while (yaw > 6.2831855f)
		yaw -= 6.2831855f;
	cS3DTransform_005CBE10 transform;
	mCraneTop->GetTransform(&transform);
	transform.rotation.SetAxisAngle(cS3DVector3_005CBE10(0.0f, 1.0f, 0.0f), yaw * -0.5f);
	transform.SetRotationChanged();
	mCraneTop->SetTransform(&transform);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
