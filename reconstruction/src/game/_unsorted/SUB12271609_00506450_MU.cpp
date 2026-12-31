// flags: /O2 /G6 /GX /GR /MT
// Oriented box against oriented box, by separating axes; the result says whether the boxes overlap.
#include <math.h>
#pragma intrinsic(fabs)
#include "cS3DVector2.h"

// a running sum, y before x: the original adds the products in this order (0x00506568, 0x005065AC)
inline float Dot(const cS3DVector2 &v, const cS3DVector2 &o) { float sum = v.y * o.y; sum += v.x * o.x; return sum; }

struct Rotation2_00506450
{
	float c, s;
	Rotation2_00506450() {}
	Rotation2_00506450(float c_, float s_) : c(c_), s(s_) {}

	Rotation2_00506450 Inverse() const { Rotation2_00506450 r(c, -s); return r; }
	Rotation2_00506450 operator*(const Rotation2_00506450 &o) const;   // 0x00505240 (integrated)
	cS3DVector2 AxisX() const { return cS3DVector2(c, s); }
	cS3DVector2 AxisY() const { return cS3DVector2(-s, c); }
};
inline cS3DVector2 operator*(const Rotation2_00506450 &r, const cS3DVector2 &v) { return cS3DVector2(r.c * v.x - r.s * v.y, r.s * v.x + r.c * v.y); }
struct OrientedBox2_00506450
{
	bool valid;
	cS3DVector2 center;
	cS3DVector2 extent;
	char pad_0x14[8];
	Rotation2_00506450 rotation;
	bool Intersects(const OrientedBox2_00506450 *other) const;
};
#pragma code_seg(".text$00506450")
bool OrientedBox2_00506450::Intersects(const OrientedBox2_00506450 *other) const
{
	if (!valid || !other->valid)
		return false;
	cS3DVector2 offset = rotation.Inverse() * (other->center - center);
	Rotation2_00506450 turn = rotation.Inverse() * other->rotation;
	if (fabsf(offset.x) - (extent.x + fabsf(turn.c * other->extent.x) + fabsf(turn.AxisY().x * other->extent.y)) > 0.0f)
		return false;
	if (fabsf(offset.y) - (extent.y + fabsf(turn.s * other->extent.x) + fabsf(turn.c * other->extent.y)) > 0.0f)
		return false;
	if (fabsf(Dot(turn.AxisX(), offset)) - (other->extent.x + fabsf(turn.c) * extent.x + fabsf(turn.s) * extent.y) > 0.0f)
		return false;
	if (fabsf(Dot(turn.AxisY(), offset)) - (other->extent.y + fabsf(turn.AxisY().x) * extent.x + fabsf(turn.c) * extent.y) > 0.0f)
		return false;
	return true;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
