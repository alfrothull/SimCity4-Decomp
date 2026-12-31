#include "cS3DMatrix3.h"

// The transform of 005080C0 (integrated): a change counter and flags, rotation, position, scale.
struct cS3DTransform_00801DC0
{
	unsigned char changeCount;   // +0x00
	unsigned char changeFlags;   // +0x01
	cS3DMatrix3 rotation;   // +0x04
	cS3DVector3 position;   // +0x28
	float scale;   // +0x34
	void SetIdentity()
	{
		if (changeFlags != 0)
		{
			rotation.SetIdentity();
			scale = 1.0f;
			position.Set(0.0f, 0.0f, 0.0f);
			changeFlags = 0;
			++changeCount;
		}
	}
};
void __stdcall ResetTransform_00801DC0(cS3DTransform_00801DC0 *transform);

#pragma code_seg(".text$00801DC0")
void __stdcall ResetTransform_00801DC0(cS3DTransform_00801DC0 *transform)
{
	transform->SetIdentity();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
