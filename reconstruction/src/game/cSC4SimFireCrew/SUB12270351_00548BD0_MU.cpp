//@@block 00548BD0
#include <vector>
#include "cS3DMatrix3.h"

inline void Transform(const cS3DMatrix3 &matrix, const cS3DVector3 &v, cS3DVector3 &out)
{
	float x = v.x, y = v.y, z = v.z;
	out.x = matrix.rows[0][0] * x + matrix.rows[0][1] * y + matrix.rows[0][2] * z;
	out.y = matrix.rows[1][0] * x + matrix.rows[1][1] * y + matrix.rows[1][2] * z;
	out.z = matrix.rows[2][0] * x + matrix.rows[2][1] * y + matrix.rows[2][2] * z;
}
enum { kPositionChanged = 1 };
struct cS3DTransform_00548BD0
{
	unsigned char changeCount;     // +0x00
	unsigned char changeFlags;     // +0x01
	cS3DMatrix3 rotation;          // +0x04
	cS3DVector3 position;          // +0x28
	float scale;                   // +0x34
	cS3DTransform_00548BD0()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		changeFlags = 0;
		changeCount = 0;
	}
	void Reset()
	{
		if (changeFlags)
		{
			rotation.SetIdentity();
			scale = 1.0f;
			position.Set(0.0f, 0.0f, 0.0f);
			changeFlags = 0;
			++changeCount;
		}
	}
	// codegen-only: __forceinline, plain form tested (stays a call, 0.251)
	__forceinline void TransformVector(const cS3DVector3 &v, cS3DVector3 &out) const
	{
		Transform(rotation, v, out);
		out *= scale;
	}
	void Translate(const cS3DVector3 &offset)
	{
		position += offset;
		changeFlags |= kPositionChanged;
		++changeCount;
	}
};
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
class cS3DModelInstanceBase_00548BD0
{
public:
	V4 V4 V1
	virtual void GetTransform(cS3DTransform_00548BD0 *transform);   // +0x24
};
class cS3DModelInstance_00548BD0 : public virtual cS3DModelInstanceBase_00548BD0
{
public:
	V4 V4 V1 V1 V1
	virtual int GetAnimationFrame();                       // +0x2c
};
class cSC4Automaton_00548BD0_00548BD0
{
public:
	char pad_0x000[0x110];
	std::vector<cS3DModelInstance_00548BD0 *> mModels;              // +0x110
	char pad_0x11c[0x284 - 0x11c];
	std::vector<cS3DVector3> mFrameOffsets;                // +0x284
	void GetFrameTransform(cS3DTransform_00548BD0 *transform);
};
#pragma code_seg(".text$00548BD0")
void cSC4Automaton_00548BD0_00548BD0::GetFrameTransform(cS3DTransform_00548BD0 *transform)
{
	cS3DModelInstance_00548BD0 *model = mModels[0];
	transform->Reset();
	int frame = model->GetAnimationFrame();
	int count = mFrameOffsets.size();
	if (count == 0)
		return;
	if (frame >= count)
		frame = count - 1;
	cS3DTransform_00548BD0 modelTransform;
	model->GetTransform(&modelTransform);
	transform->Translate(modelTransform.position);
	cS3DVector3 offset;
	modelTransform.TransformVector(mFrameOffsets[frame], offset);
	transform->Translate(offset);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
