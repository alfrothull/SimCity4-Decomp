// cSC4PropOccupantVisualEffect_005EE800::UpdateVisualEffectTransform: hands the prop's position and orientation to its effect.
// The matched RestartEffect (0x005EE9C0) calls it after it has created the effect.
#include <math.h>
#pragma intrinsic(sin, cos)
#include "cS3DVector3.h"
#include "cISC4VisualEffect.h"

// Matrix and transform text as in 0x0064AD90 (SetRotation as in the matched 0x0061E8A0). The vector constructor fills from the start value
// here (load at 0x005EE811); in 0x0064AD90 and 0x0061E8A0 it leaves the fields unset.
extern const float DAT_00b231a0_005EE800;                      // start value of the vectors
// codegen-only: __forceinline on the two constructors and the two SetRotation members, as in the matched 0x0061E8A0; each
// was compiled as a plain member in this file, and the result is then not exact.
struct cS3DMatrix3_005EE800
{
	cS3DVector3 rows[3];
	__forceinline cS3DMatrix3_005EE800() {}
	void SetColumn_005EE800(int i, const cS3DVector3 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
	void SetIdentity()
	{
		SetColumn_005EE800(0, cS3DVector3(1.0f, 0.0f, 0.0f));
		SetColumn_005EE800(1, cS3DVector3(0.0f, 1.0f, 0.0f));
		SetColumn_005EE800(2, cS3DVector3(0.0f, 0.0f, 1.0f));
	}
	__forceinline void SetRotation(float angleX, float angleY, float angleZ)
	{
		float cosX = cosf(angleX);
		float sinX = sinf(angleX);
		float cosY = cosf(angleY);
		float sinY = sinf(angleY);
		float cosZ = cosf(angleZ);
		float sinZ = sinf(angleZ);
		float sinYcosX = sinY * cosX;
		float sinYsinX = sinY * sinX;
		rows[0].Set(cosZ * cosY, -(sinZ * cosY), sinY);
		rows[1].Set(sinYsinX * cosZ + sinZ * cosX, cosZ * cosX - sinYsinX * sinZ, -(cosY * sinX));
		rows[2].Set(sinZ * sinX - sinYcosX * cosZ, sinYcosX * sinZ + cosZ * sinX, cosY * cosX);
	}
};
struct cS3DTransform
{
	uint8_t changeCount;
	uint8_t changeFlags;                                    // +0x01: 1 position, 4 rotation
	cS3DMatrix3_005EE800 rotation;                                   // +0x04
	cS3DVector3 position;                                   // +0x28
	float scale;                                            // +0x34

	__forceinline cS3DTransform()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		changeFlags = 0;
		changeCount = 0;
	}
	__forceinline void SetRotation(float angleX, float angleY, float angleZ)
	{
		rotation.SetRotation(angleX, angleY, angleZ);
		changeFlags |= 4;
		++changeCount;
	}
	void SetPosition(const cS3DVector3 &newPosition)
	{
		position = newPosition;
		changeFlags |= 1;
		++changeCount;
	}
};

class cISC4PropOccupant_005EE800
{
public:
	virtual void vfn_0x00_005EE800(); virtual void vfn_0x04_005EE800(); virtual void vfn_0x08_005EE800(); virtual void vfn_0x0c_005EE800();
	virtual void vfn_0x10_005EE800(); virtual void vfn_0x14_005EE800(); virtual void vfn_0x18_005EE800(); virtual void vfn_0x1c_005EE800();
	virtual void vfn_0x20_005EE800();
	virtual int GetOrientation();                           // +0x24
};
class cISC4Occupant_005EE800
{
public:
	virtual void vfn_0x00_005EE800(); virtual void vfn_0x04_005EE800(); virtual void vfn_0x08_005EE800(); virtual void vfn_0x0c_005EE800();
	virtual void vfn_0x10_005EE800(); virtual void vfn_0x14_005EE800(); virtual void vfn_0x18_005EE800(); virtual void vfn_0x1c_005EE800();
	virtual void GetPosition(cS3DVector3 *position);        // +0x20
};

// TODO(layout): the interfaces are base classes; here they are members at the offsets of the class's vtables
class cSC4PropOccupantVisualEffect_005EE800
{
public:
	void UpdateVisualEffectTransform();

	char pad_0x00[4];
	cISC4PropOccupant_005EE800 propBase;                             // +0x04
	char pad_0x08[4];
	cISC4Occupant_005EE800 occupantBase;                             // +0x0c
	char pad_0x10[0x6c - 0x10];
	cISC4VisualEffect *effect;                              // +0x6c
};

#pragma code_seg(".text$005EE800")
void cSC4PropOccupantVisualEffect_005EE800::UpdateVisualEffectTransform()
{
	if (effect)
	{
		cS3DVector3 position(DAT_00b231a0_005EE800);
		occupantBase.GetPosition(&position);
		cS3DTransform transform;
		transform.SetRotation(0.0f, -propBase.GetOrientation() * 1.5707964f, 0.0f);
		transform.SetPosition(position);
		effect->SetEffectTransform(transform);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
