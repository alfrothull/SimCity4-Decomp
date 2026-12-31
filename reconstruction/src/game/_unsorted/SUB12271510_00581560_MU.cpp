// World position of the brush: parent * local, only the position part is used. The same types and Apply() give the exact
// bytes of the integrated siblings 0x005819E0 (cSC4CameraEffect) and 0x00580D20 as well.
#include "cS3DVector3.h"

struct cS3DMatrix3_00581560
{
	float m[3][3];
	cS3DMatrix3_00581560(const cS3DMatrix3_00581560 &o)
	{
		m[0][0] = o.m[0][0]; m[0][1] = o.m[0][1]; m[0][2] = o.m[0][2];
		m[1][0] = o.m[1][0]; m[1][1] = o.m[1][1]; m[1][2] = o.m[1][2];
		m[2][0] = o.m[2][0]; m[2][1] = o.m[2][1]; m[2][2] = o.m[2][2];
	}
};
inline cS3DVector3 operator*(const cS3DMatrix3_00581560 &r, const cS3DVector3 &v)
{
	return cS3DVector3(r.m[0][1] * v[1] + (r.m[0][2] * v[2] + r.m[0][0] * v[0]),
	                   r.m[1][1] * v[1] + (r.m[1][2] * v[2] + r.m[1][0] * v[0]),
	                   r.m[2][1] * v[1] + (r.m[2][2] * v[2] + r.m[2][0] * v[0]));
}
struct cS3DTransform_00581560
{
	unsigned char changeCount;   // not copied
	bool valid;                  // +0x01
	cS3DMatrix3_00581560 rotation;        // +0x04
	cS3DVector3 position;        // +0x28
	float scale;                 // +0x34
	// codegen-only: forceinline as in the integrated siblings (plain inline stays a call: 0.86, 0.74)
	__forceinline cS3DTransform_00581560(const cS3DTransform_00581560 &o) : rotation(o.rotation), position(o.position), scale(o.scale) { valid = o.valid; }
	__forceinline cS3DVector3 Apply(const cS3DVector3 &p) const { return position + (rotation * p) * scale; }
};
class cSC4BrushEffect_00581560
{
public:
	virtual void Start();
	virtual void Stop_00581560();
	virtual bool IsStarted_00581560();
	virtual void SetTransforms(const cS3DTransform_00581560 &local, const cS3DTransform_00581560 &parent);

private:
	char pad_0x04[0x10];   // TODO(layout): secondary vptrs at +4 and +8
	float x, z;            // +0x14, ground position
};
#pragma code_seg(".text$00581560")
void cSC4BrushEffect_00581560::SetTransforms(const cS3DTransform_00581560 &local, const cS3DTransform_00581560 &parent)
{
	cS3DTransform_00581560 world_00581560(parent);
	if (local.valid)
	{
		if (world_00581560.valid)
			world_00581560.position = world_00581560.Apply(local.position);
		else
			world_00581560.position = local.position;
	}
	x = world_00581560.position[0];
	z = world_00581560.position[2];
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
