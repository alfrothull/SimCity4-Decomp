#include "cS3DMatrix3.h"

template <class T> inline void Swap(T &a, T &b) { T t = a; a = b; b = t; }

inline void Transpose(cS3DMatrix3 &matrix)
{
	Swap(matrix.rows[0][1], matrix.rows[1][0]);
	Swap(matrix.rows[0][2], matrix.rows[2][0]);
	Swap(matrix.rows[1][2], matrix.rows[2][1]);
}
struct cS3DTransform_005CAA20
{
	enum { kHasPosition = 1, kHasScale = 2, kHasRotation = 4 };
	unsigned char changeCount;
	unsigned char flags;
	cS3DMatrix3 rotation; // +0x04
	cS3DVector3 position; // +0x28
	float scale;          // +0x34
	// codegen-only: __forceinline because the plain copy constructor stays a call (plain form tested here), the original expands it here
	__forceinline cS3DTransform_005CAA20(const cS3DTransform_005CAA20 &o)
		: rotation(o.rotation), position(o.position), scale(o.scale)
	{
		flags = o.flags; // the binary copies it after the scale
		changeCount = o.changeCount;
	}
};
struct cS3DBox3_005CAA20 { cS3DVector3 min, max; };
void TransformBox_005CAA20(const cS3DTransform_005CAA20 *transform, cS3DBox3_005CAA20 *box); // 0x7F8170

class cSC4ConstructionOccupantBase_005CAA20
{
public:
	virtual void vfn_0x00_005CAA20();
	char pad_0x04[0x4];      // TODO(layout): the other bases and members
};
class cS3DModelInstanceBase_005CAA20
{
public:
	virtual void GetBoundingBox(cS3DBox3_005CAA20 *box);
};
// The function is entered with `this` at the virtual base (behind its vtordisp field).
class cSC4ConstructionOccupant_005CAA20 : public cSC4ConstructionOccupantBase_005CAA20, public virtual cS3DModelInstanceBase_005CAA20
{
public:
	cSC4ConstructionOccupant_005CAA20();
	virtual void GetBoundingBox(cS3DBox3_005CAA20 *box);

	cS3DTransform_005CAA20 transform; // 0x12c in front of the virtual base
	cS3DBox3_005CAA20 bounds;
	char pad_0x5c[0xd8];
};
#pragma code_seg(".text$005CAA20")
void cSC4ConstructionOccupant_005CAA20::GetBoundingBox(cS3DBox3_005CAA20 *box)
{
	box->max = bounds.max;
	box->min = bounds.min;
	cS3DTransform_005CAA20 toLocal_005CAA20(transform);
	toLocal_005CAA20.position = -toLocal_005CAA20.position;
	if (toLocal_005CAA20.flags & cS3DTransform_005CAA20::kHasRotation)
	{
		Transpose(toLocal_005CAA20.rotation);
		toLocal_005CAA20.position = toLocal_005CAA20.rotation * toLocal_005CAA20.position;
	}
	if (toLocal_005CAA20.flags & cS3DTransform_005CAA20::kHasScale)
	{
		toLocal_005CAA20.scale = 1.0f / toLocal_005CAA20.scale;
		toLocal_005CAA20.position *= toLocal_005CAA20.scale;
	}
	toLocal_005CAA20.changeCount = 1;
	TransformBox_005CAA20(&toLocal_005CAA20, box);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
