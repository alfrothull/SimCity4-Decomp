// cSC4RigidBodySimulator2D: helper of the box against box collision test 0x005BA2F0.
#include "cS3DVector2.h"

struct Rotation2_005BA080
{
	float c, s;
	cS3DVector2 AxisX() const { cS3DVector2 r; r.x = c; r.y = s; return r; }
	cS3DVector2 AxisY() const { cS3DVector2 r; r.x = -s; r.y = c; return r; }
};
struct Body2_005BA080
{
	cS3DVector2 position;          // +0x0
	cS3DVector2 velocity;          // +0x8
	char pad_0x10[0xc];
	float spin;             // +0x1c
	cS3DVector2 halfSize;          // +0x20
	char pad_0x28[0x6c - 0x28];
	Rotation2_005BA080 rotation;     // +0x6c
};
// The corner of other that lies deepest in body along axis.
#pragma code_seg(".text$005BA080")
cS3DVector2 FindDeepestCorner_005BA080(const Body2_005BA080 *body, const cS3DVector2 &axis, const Body2_005BA080 *other)
{
	float distance = (other->position - body->position).Dot(axis);
	float width = other->halfSize.x;
	cS3DVector2 across = other->rotation.AxisX() * width;
	float height = other->halfSize.y;
	cS3DVector2 along = other->rotation.AxisY() * height;
	if (across.Dot(axis) * distance > 0.0f)
		across = -across;
	if (along.Dot(axis) * distance > 0.0f)
		along = -along;
	cS3DVector2 corner = across + other->position + along;
	return corner;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
